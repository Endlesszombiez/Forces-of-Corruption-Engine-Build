"""Optional PDH sampling for one private battle. Never change system counter settings."""
import ctypes as c
from ctypes import wintypes as w
import math
import re
import time

pdh = c.WinDLL('pdh')
for name, args in {
    'PdhOpenQueryW': [w.LPCWSTR, c.c_size_t, c.POINTER(w.HANDLE)],
    'PdhCloseQuery': [w.HANDLE],
    'PdhAddEnglishCounterW': [w.HANDLE, w.LPCWSTR, c.c_size_t, c.POINTER(w.HANDLE)],
    'PdhCollectQueryData': [w.HANDLE],
    'PdhGetFormattedCounterArrayW': [w.HANDLE, w.DWORD, c.POINTER(w.DWORD), c.POINTER(w.DWORD), w.LPVOID],
}.items():
    method = getattr(pdh, name)
    method.argtypes = args
    method.restype = w.DWORD


class Value(c.Structure):
    _fields_ = [('status', w.DWORD), ('number', c.c_double)]


class Item(c.Structure):
    _fields_ = [('name', w.LPWSTR), ('value', Value)]


def values(handle):
    size, count = w.DWORD(), w.DWORD()
    buf = None
    for _ in range(3):
        status = pdh.PdhGetFormattedCounterArrayW(handle, 0x200, c.byref(size), c.byref(count), buf)
        if status == 0x800007d2 and 0 < size.value <= 16*1024*1024:
            buf = c.create_string_buffer(size.value)
            continue
        if status or buf is None or count.value*c.sizeof(Item) > len(buf):
            return {}
        return {item.name: item.value.number for item in (Item*count.value).from_buffer(buf)
                if item.value.status in (0, 1) and math.isfinite(item.value.number)}
    return {}


class Sampler:
    """One query, one fixture PID. Keep no identifiers for other processes."""
    def __init__(self, pid, image='StarWarsG'):
        self.pid = pid
        self.query = w.HANDLE()
        self.counters = {}
        self.rows = []
        self.last = None
        status = pdh.PdhOpenQueryW(None, 0, c.byref(self.query))
        if status:
            raise OSError(f'Cannot open PDH query {status:#x}')
        try:
            for name, path in {
                'host': r'\Processor Information(*)\% Processor Time',
                'gpu': r'\GPU Engine(*)\Utilization Percentage',
                'pid': fr'\Thread({image}*)\ID Process',
                'tid': fr'\Thread({image}*)\ID Thread',
                'cpu': fr'\Thread({image}*)\% Processor Time',
            }.items():
                handle = w.HANDLE()
                if not pdh.PdhAddEnglishCounterW(self.query, path, 0, c.byref(handle)):
                    self.counters[name] = handle
        except BaseException:
            self.close()
            raise

    def close(self):
        if self.query:
            pdh.PdhCloseQuery(self.query)
            self.query = None

    def observe(self, frame):
        start = time.perf_counter()
        if self.last and start-self.last[0] < .8:
            return
        if pdh.PdhCollectQueryData(self.query):
            self.last = None
            return
        previous, self.last = self.last, (start, frame)
        if previous is None:
            return
        data = {k: values(v) for k, v in self.counters.items()}
        # Thread instance numbers are volatile. Join all counters from the same collection.
        threads = {int(data['tid'][name]): pct for name, pct in data.get('cpu', {}).items()
                   if data.get('pid', {}).get(name) == self.pid and name in data.get('tid', {})}
        host = {k: v for k, v in data.get('host', {}).items() if re.fullmatch(r'\d+,\d+', k)}
        prefix = f'pid_{self.pid}_'
        gpu = {k[len(prefix):]: v for k, v in data.get('gpu', {}).items() if k.startswith(prefix)}
        self.rows.append(dict(start=previous[1], end=frame, seconds=start-previous[0],
                              cost_ms=(time.perf_counter()-start)*1000, host=host, gpu=gpu, threads=threads))


def summarize(rows, start, stop):
    valid = [r for r in rows if start <= r['start'] <= r['end'] <= stop and r['seconds'] > 0]
    if not valid:
        return {}
    def averages(field):
        totals = {}
        for row in valid:
            for key, value in row[field].items():
                cost, duration = totals.get(key, (0, 0))
                totals[key] = (cost+value*row['seconds'], duration+row['seconds'])
        return {key: dict(mean_pct=cost/duration, seconds=duration) for key, (cost, duration) in totals.items()}
    return dict(samples=len(valid), first=valid[0]['start'], last=valid[-1]['end'],
                max_sample_cost_ms=max(r['cost_ms'] for r in valid),
                host_logical_cpu=averages('host'), fixture_threads=averages('threads'),
                fixture_gpu_engines=averages('gpu'))
