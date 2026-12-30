"""Send synthetic canvas events through an actual Chrome Worker."""
import argparse
import json
from pathlib import Path

from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, require


def check(chrome):
    page = (b'<!doctype html><canvas width=320 height=240 style="width:160px;height:120px"></canvas>'
            b'<button>Outside</button><script type=module src="/tests/host/canvas.mjs"></script>')
    routes = {'/': ('text/html', lambda: page)}
    for path in ('tests/host/canvas.mjs', 'tests/host/input-worker.mjs',
                 'web/input.mjs', 'web/host/input_events.mjs'):
        routes['/'+path] = ('text/javascript', (ROOT/path).read_bytes)
    # Exercise the same turn boundary as the player, without loading the game.
    player = (ROOT/'web/play-worker.mjs').read_text()
    turn = player[player.index('const frameTask='):player.index('async function run(')]
    routes['/turn.mjs'] = ('text/javascript', (turn+'export {yieldTask};').encode)
    body, _ = check_browser(None, chrome, routes=routes, expected=None)
    expected = dict(point=[80, 40], records=[
        ['focus', 0, 0], ['focus', 0, 1], ['keyboard', 17, 128],
        ['mouse', 0, 5], ['mouse', 4, -3], ['mouse', 13, 128],
        ['mouse', 13, 0], ['mouse', 8, -120], ['focus', 0, 0]
    ])
    data = json.loads(body)
    require(data.pop('duringLoop', False), 'input starved by player turns '+body)
    require(data == expected, 'input mismatch '+body)
    print('Chrome canvas focus, physical key, scaled pointer, wheel, release and detach verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome', type=Path, required=True)
    check(parser.parse_args().chrome)
