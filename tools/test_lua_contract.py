"""Check script-visible names, table order and native metadata against recovered FoC."""
import hashlib
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
BASE = 'b170f819d59a738a22049900e2383c866cbade13'


def require(value, detail):
    if not value:
        raise ValueError(detail)


def inventory(revision=None):
    def read(name):
        path = 'src/game/' + name
        if revision:
            return subprocess.check_output(['git', 'show', revision + ':' + path], cwd=ROOT).decode()
        return (ROOT / path).read_text(encoding='utf-8')

    def table(source, name):
        value = re.search(r'\b' + name + r'(?:\[\])?\s*=?\s*\{([^{}]+)\}', source)
        require(value, 'Missing table ' + name)
        return [part.strip().strip('"') for part in value[1].split(',')]

    def kinds(header, name):
        values = table(read('lua/script/' + header + '.hpp'), name)
        require(values.pop() == 'Count' and len(set(values)) == len(values), name)
        return values

    game = read('leaf/leaf_xc/leaf_xc.cpp')
    builtins = read('leaf/leaf_xb/leaf_xb.cpp')
    startup = read('lua/script/startup_builtins.cpp')
    tiny = read('statics/tiny_families.cpp')
    commands = kinds('game_commands', 'Game_Command')
    names = table(game, 'game_names')
    tokens = table(game, 'game_type_tokens')
    registrations = re.findall(r'Publish_Game_Command\(self,engine::lua::Game_Command::(\w+)\)', game)
    slots = re.findall(r't\[(\d+)\]\.Descriptor=Game_Descriptor<GKind::(\w+)>;'
                       r'\s*t\[(\d+)\]\.Invoke=Game_Invoke<GKind::(\w+)>;', game)
    require(slots == [(str(i), k, str(i), k) for i, k in enumerate(commands)], 'Command slot mismatch')
    require(sorted(registrations) == sorted(commands), 'Command registration mismatch')
    descriptors = {kind: address for address, kind in re.findall(
        r'REIMPL_REPLACE\((0x\w+),[^\n]*Game_Command_Type\(engine::lua::Game_Command::(\w+)\)', tiny)}
    for helper, kind in re.findall(r'const void\* (\w+)\(\)\{return engine::lua::Game_Command_Type\('
                                   r'engine::lua::Game_Command::(\w+)\);', tiny):
        descriptors[kind] = re.search(r'REIMPL_REPLACE\((0x\w+),\s*' + helper + r'\);', tiny)[1]
    require(set(descriptors) == set(commands), 'Command descriptor mismatch')
    result = {'game': [(kind, name, identity, descriptors[kind]) for kind, name, identity in
                       zip(commands, names, tokens, strict=True)], 'publish_order': registrations}
    extra = re.findall(r'Publish_Find_Command\(self,engine::lua::Find_Command::(\w+),"([^"]+)"\)', game)
    result['find'] = extra
    basic = kinds('startup_builtins', 'Startup_Builtin')
    identities = table(startup, 'identities')
    require(re.findall(r'Table<Kind::(\w+)>\(\)', startup) == basic, 'Builtin slot mismatch')
    aliases = dict(re.findall(r'New_Startup_Builtin\(engine::lua::Startup_Builtin::(\w+)\),"([^"]+)"', builtins))
    if 'New_Startup_Builtin(engine::lua::Startup_Builtin::GlobalValue)' in builtins:
        aliases['GlobalValue'] = re.search(r'add\(global,"([^"]+)"\)', builtins)[1]
    require(set(aliases) == set(basic), 'Builtin publication mismatch')
    result['startup'] = [(kind, aliases[kind], identity) for kind, identity in zip(basic, identities, strict=True)]
    for wrapper in ('game_object', 'type', 'player'):
        source = read('lua/script/' + wrapper + '_wrapper.cpp')
        methods = source.split('const Method methods[]={', 1)[1].split('};', 1)[0]
        rows = re.findall(r'\{"([^"]+)",([^}]+)\}', methods)
        require(rows and len(rows) == methods.count('{"'), 'Incomplete ' + wrapper)
        result[wrapper] = [(name, ''.join(callback.split())) for name, callback in rows]
    return result


def main():
    baseline, current = inventory(BASE), inventory()
    for key in baseline:
        require(baseline[key] == current[key], f'{key} differs from {BASE}')
    encoded = (json.dumps(current, indent=2) + '\n').replace('\n', '\r\n').encode()
    folder = ROOT / 'build'
    folder.mkdir(exist_ok=True)
    (folder / 'lua-contract.json').write_bytes(encoded)
    print({key: len(value) for key, value in current.items()}, hashlib.sha256(encoded).hexdigest())


if __name__ == '__main__':
    main()
