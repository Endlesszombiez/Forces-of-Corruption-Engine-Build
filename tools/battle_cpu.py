"""Low frequency Windows CPU/memory samples for a private fixture process."""
import ctypes as c
from ctypes import wintypes as w
import time


class Memory(c.Structure):
    _fields_ = [('size', w.DWORD), ('faults', w.DWORD)] + [(field, c.c_size_t) for field in (
        'peak_rss', 'rss', 'peak_paged', 'paged', 'peak_nonpaged', 'nonpaged',
        'pagefile', 'peak_pagefile', 'private')]


kernel = c.WinDLL('kernel32', use_last_error=True)
kernel.OpenThread.argtypes = [w.DWORD, w.BOOL, w.DWORD]
kernel.OpenThread.restype = w.HANDLE
kernel.GetProcessIdOfThread.argtypes = [w.HANDLE]
kernel.GetProcessIdOfThread.restype = w.DWORD
kernel.CloseHandle.argtypes = [w.HANDLE]
kernel.K32GetProcessMemoryInfo.argtypes = [w.HANDLE, c.POINTER(Memory), w.DWORD]
for function in (kernel.GetProcessTimes, kernel.GetThreadTimes):
    function.argtypes = [w.HANDLE] + [c.POINTER(c.c_uint64)] * 4


def check(status):
    if not status:
        raise c.WinError(c.get_last_error())
    return status


def cpu(handle, query):
    fields = [c.c_uint64() for _ in range(4)]
    check(query(handle, *(c.byref(field) for field in fields)))
    return (fields[2].value + fields[3].value) / 1e7


def sample(process, tid, frame):
    """The fixture creates the HWND on its ACT thread. Never suspend it."""
    handle = check(kernel.OpenThread(0x800, False, tid))
    try:
        if kernel.GetProcessIdOfThread(handle) != process.pid:
            raise RuntimeError('Window thread is no longer owned by the fixture')
        memory = Memory(size=c.sizeof(Memory))
        check(kernel.K32GetProcessMemoryInfo(int(process._handle), c.byref(memory), memory.size))
        return dict(frame=frame, tid=tid, time=time.perf_counter(),
                    main=cpu(handle, kernel.GetThreadTimes),
                    process=cpu(int(process._handle), kernel.GetProcessTimes),
                    private=memory.private, rss=memory.rss, faults=memory.faults)
    finally:
        kernel.CloseHandle(handle)


def summarize(samples, start, stop):
    # Sample boundaries are approximate, never silently substitute the exact
    # frame timing interval. The game can run ahead of the log reader.
    covered = [row for row in samples if start <= row['frame'] <= stop]
    if len(covered) < 2 or covered[0]['frame'] == covered[-1]['frame']:
        return None
    a, b = covered[0], covered[-1]
    elapsed = b['time'] - a['time']
    if elapsed <= 0 or any(row['tid'] != a['tid'] for row in covered):
        return None
    return dict(first_mode_frame=a['frame'], last_mode_frame=b['frame'], samples=len(covered),
                seconds=elapsed, window_tid=a['tid'], main_cpu_s_per_s=(b['main']-a['main'])/elapsed,
                process_cpu_s_per_s=(b['process']-a['process'])/elapsed,
                peak_private_mib=max(row['private'] for row in covered)/2**20,
                peak_rss_mib=max(row['rss'] for row in covered)/2**20,
                faults=(b['faults']-a['faults']) % 2**32)
