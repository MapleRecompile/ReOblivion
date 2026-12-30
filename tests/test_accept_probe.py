from http.client import HTTPResponse
from io import BytesIO
import unittest
from unittest.mock import Mock, patch

from tools import accept_probe


class ProbeOrigin(unittest.TestCase):
    def test_isolation_is_opt_in_on_a_reused_origin(self):
        routes = {'/': ('text/html', lambda: b'page'),
                  '/music-worker.js': ('text/javascript', lambda: b'worker')}
        server = Mock(server_port=12345)

        def request(message):
            # Run the actual handler on an in-memory HTTP exchange without binding a port.
            sock = Mock()
            sock.makefile.return_value = BytesIO(message)
            output = BytesIO()
            sock.sendall.side_effect = output.write
            server.RequestHandlerClass(sock, ('127.0.0.1', 12346), server)
            output.seek(0)
            sock.makefile.return_value = output
            response = HTTPResponse(sock)
            response.begin()
            return response

        def visit(launch, pid):
            for path, (mime, body) in routes.items():
                message = f'GET {path} HTTP/1.0\r\nHost: 127.0.0.1:12345\r\n\r\n'
                with request(message.encode()) as response:
                    self.assertEqual(response.status, 200)
                    self.assertEqual(response.read(), body())
                    self.assertEqual(response.getheader('Content-Type'), mime)
                    self.assertEqual(response.getheader('Cross-Origin-Resource-Policy'), 'same-origin')
                    self.assertEqual(response.getheader('Cross-Origin-Opener-Policy'),
                                     'same-origin' if isolated else None)
                    self.assertEqual(response.getheader('Cross-Origin-Embedder-Policy'),
                                     'require-corp' if isolated else None)
            with request(b'POST /result HTTP/1.0\r\nHost: 127.0.0.1:12345\r\n'
                         b'Origin: http://127.0.0.1:12345\r\nContent-Length: 2\r\n\r\nok') as response:
                self.assertEqual(response.status, 204)

        with patch.object(accept_probe.subprocess, 'Popen'):
            for isolated in (True, False):
                with self.subTest(isolated=isolated):
                    options = {'isolated': True} if isolated else {}
                    result = accept_probe.check_browser(None, 'mock-chrome', site=('work', server),
                                                       routes=routes, on_launch=visit, expected='ok',
                                                       timeout=3, **options)
                    self.assertEqual(result, ('ok', []))
