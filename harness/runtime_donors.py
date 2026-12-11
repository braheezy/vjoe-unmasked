"""Read runtime recipes from donor configuration as data; never execute it."""
import ast
import shlex
import re
from functools import lru_cache
from pathlib import Path

RUNTIME_ROOTS = {'mkdd':'libs/PowerPC_EABI_Support/src', 'tww':'src/PowerPC_EABI_Support'}


def runtime_sources(path, donor):
    return sorted(p for p in (path/RUNTIME_ROOTS[donor]).rglob('*.c') if p.stat().st_size)


def _literal(node, values):
    if isinstance(node, ast.Constant) and isinstance(node.value,str):return node.value
    if isinstance(node, ast.Name):return values[node.id]
    if isinstance(node, ast.List):
        out=[]
        for item in node.elts:
            if isinstance(item,ast.JoinedStr):continue  # version-dependent include/defines are supplied below
            if isinstance(item,ast.Starred):out.extend(_literal(item.value,values))
            else:out.append(_literal(item,values))
        return out
    if isinstance(node,ast.BinOp) and isinstance(node.op,ast.Add):return _literal(node.left,values)+_literal(node.right,values)
    raise ValueError('Unsupported donor flag expression')


@lru_cache(maxsize=8)
def runtime_recipes(configuration):
    # TWW's later asset-converter function uses Python 3.10 match syntax. It
    # contains no compiler recipes; exclude that action tail on Python 3.9 hosts.
    tree=ast.parse(configuration.split('\ndef emit_build_rule(',1)[0]);values={}
    for node in tree.body:
        if isinstance(node,ast.Assign) and len(node.targets)==1 and isinstance(node.targets[0],ast.Name):
            name=node.targets[0].id
            if name.startswith('cflags_'):
                try:values[name]=_literal(node.value,values)
                except (ValueError,KeyError):pass
    if 'cflags_runtime' not in values:raise ValueError('Donor has no literal runtime compiler recipe')
    extras={}
    for node in ast.walk(tree):
        objects=None;flags=[]
        if isinstance(node,ast.Call) and isinstance(node.func,ast.Name) and node.func.id=='mslLib':
            flags=_literal(node.args[1],values);objects=node.args[2]
        elif isinstance(node,ast.Dict):
            fields={k.value:v for k,v in zip(node.keys,node.values) if isinstance(k,ast.Constant)}
            if isinstance(fields.get('cflags'),ast.Name) and fields['cflags'].id=='cflags_runtime':objects=fields.get('objects')
        if objects is None:continue
        for obj in ast.walk(objects):
            if not isinstance(obj,ast.Call) or not isinstance(obj.func,ast.Name) or obj.func.id!='Object':continue
            if len(obj.args)<2 or not isinstance(obj.args[1],ast.Constant):continue
            extra=next((kw.value for kw in obj.keywords if kw.arg=='extra_cflags'),None)
            extras[obj.args[1].value]=flags+(_literal(extra,values) if extra is not None else [])
    return values['cflags_runtime'],extras


def runtime_flags(donor,path,source):
    base,extras=runtime_recipes((path/'configure.py').read_text())
    relative=source.relative_to(path/('libs/PowerPC_EABI_Support/src' if donor=='mkdd' else 'src')).as_posix()
    flags=['-c']
    for flag in [*base,*extras.get(relative,[])]:flags.extend(shlex.split(re.sub(r',\s+',',',flag)))
    # Resolve all literal donor include roots inside the immutable snapshot.
    for index,flag in enumerate(flags[:-1]):
        if flag=='-i':flags[index+1]=str(path/flags[index+1])
    from harness.donor_sources import DONORS
    for include in DONORS[donor]['includes']:flags+=['-i',str(path/include)]
    flags+=['-DBUILD_VERSION=1','-DVERSION_Release_eu','-DMATCHING=1','-DVIDEO_PAL=1','-DREGION_EU=1'] if donor=='mkdd' else ['-DVERSION=2','-DNDEBUG=1']
    return flags
