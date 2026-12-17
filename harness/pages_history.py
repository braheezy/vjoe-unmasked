"""Public progress samples from the first-parent history of GVJE08."""
import json
import re
import subprocess

SYMBOL = re.compile(r'^(\S+) = \.(?:init|text):0x[\da-fA-F]+;.*\btype:function\b.*\bsize:(0x[\da-fA-F]+)', re.M)
PLACEHOLDER = re.compile(r'(?:fn|func)_[0-9a-fA-F]{8}')


def history(root):
    def git(*args):
        return subprocess.check_output(['git', *args], cwd=root, text=True)

    # Several stacks were rebased. Keep the last revision for each author day.
    days = {}
    for line in git('log', '--first-parent', '--reverse', '--format=%as %H').splitlines():
        date, commit = line.split()
        days[date] = commit
    points = []
    for date, commit in sorted(days.items()):
        prefix = commit + ':config/GVJE08/'
        files = git('ls-tree', '--name-only', prefix).splitlines()
        symbols = dict(SYMBOL.findall(git('show', prefix + 'symbols.txt')))
        manifest = json.loads(git('show', prefix + 'functions.json')) if 'functions.json' in files else {}
        names = [name for group in manifest.values() for name in group['functions']]
        points.append(dict(date=date, commit=commit, compiled=len(names),
                           registered_bytes=sum(int(symbols[name], 16) for name in names),
                           named=sum(not PLACEHOLDER.fullmatch(name) for name in symbols)))
    return points
