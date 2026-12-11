"""Research-established assembly contracts that must not enter ordinary C work."""
import re


def assembly_only_reason(unit, function):
    if unit == 'dolphin/processor_os_startup' and function == 'func_801BD648':
        return 'Hardware decrementer write (mtdec); assembly adapter required.'
    if unit != 'runtime/debug_monitor_support':
        return None
    match=re.search(r'_([0-9A-Fa-f]{8})$',function)
    if not match:
        return None
    address=int(match[1],16)
    if 0x801B26A0 <= address < 0x801B2700:
        return ('Runtime-patched monitor trap/return slot; preserve its exact assembly '
                'layout. Ordinary C ABI is not established (runtime region report).')
    if 0x801B3124 <= address < 0x801B3284:
        return ('Compiler ABI-support island with assembly entry conventions; '
                'requires a runtime adapter, not ordinary C matching.')
    return None
