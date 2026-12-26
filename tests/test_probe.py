from pathlib import Path
import tempfile
import unittest

from tools.export.probe import check_closed, dispatch, rows


class Preflight(unittest.TestCase):
    def test_closed(self):
        body = {1:([[1,3]],'call',[4,6]),4:([[4,2]],'return',[]),6:([[6,1]],'return',[])}
        check_closed(body)
        self.assertEqual(dispatch(body).count('return true;'),3)
        with self.assertRaisesRegex(ValueError,'unclosed'):
            check_closed({1:body[1]})
        for invalid in (([[6,1]],'trap',[]),([[6,1]],'iat-call',[7]),([[7,1]],'return',[])):
            with self.assertRaises(ValueError):
                check_closed({**body,6:invalid})

    def test_cfg_reader(self):
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'data'
            path.write_text('{"blocks":[\n[1],\n[2]],\n"other":[]}\n')
            self.assertEqual(list(rows(path)),[[1],[2]])
            path.write_text('{"blocks":[\n[1],\n')
            with self.assertRaisesRegex(ValueError,'truncated'):
                list(rows(path))
