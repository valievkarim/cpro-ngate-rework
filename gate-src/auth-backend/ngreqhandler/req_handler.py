import cgi
import json
import os
import posixpath
import shutil
import typing as tp
import urllib.parse
from http.server import BaseHTTPRequestHandler

TypedIO = tp.TypeVar('TypedIO', tp.BinaryIO, tp.TextIO)


class NGReqHandler(BaseHTTPRequestHandler):

    def getJSONReply(self, reply: tp.Any) -> str:
        return json.dumps(reply, indent=2, sort_keys=True)

    def deal_post_data(self, encoding: tp.Optional[str] = "utf-8") -> tp.Tuple[bool, str, tp.Any]:
        """
        :return: success flag, error_message if error, file bytes or string if encoding is given
        """

        try:
            content_type, pdict = cgi.parse_header(self.headers["Content-Type"])
            if content_type == 'multipart/form-data':
                pdict['boundary'] = bytes(pdict['boundary'], 'utf-8')  # type: ignore
                # @TODO: Remove next line
                pdict['CONTENT-LENGTH'] = int(self.headers['content-length'])  # type: ignore
                fields = cgi.parse_multipart(self.rfile, pdict)  # type: ignore
                files = fields.get('file')
                if not files:
                    flag = False
                    status = "No file in content"
                    content = b''
                elif len(files) > 2:
                    flag = False
                    status = "Too many files in content"
                    content = b''
                else:
                    flag = True
                    status = "Success"
                    content = files[0]
            else:
                flag = False
                status = "No multipart content"
                content = b''
        except Exception as e:
            flag = False
            status = str(e)
            content = b''

        if encoding:
            return flag, status, content.decode(encoding=encoding)

        return flag, status, content

    def translate_path(self, path: str) -> str:
        """Translate a /-separated PATH to the local filename syntax.
        Components that mean special things to the local file system
        (e.g. drive or directory names) are ignored.  (XXX They should
        probably be diagnosed.)
        """
        # abandon query parameters
        path = path.split('?', 1)[0]
        path = path.split('#', 1)[0]
        path = posixpath.normpath(urllib.parse.unquote(path))
        words = filter(None, path.split('/'))
        path = os.getcwd()
        for word in words:
            drive, word = os.path.splitdrive(word)
            head, word = os.path.split(word)
            if word in (os.curdir, os.pardir):
                continue
            path = os.path.join(path, word)
        return path

    def copyfile(self, source: TypedIO, outputfile: TypedIO) -> None:
        """Copy all data between two file objects.
        The SOURCE argument is a file object open for reading
        (or anything with a read() method) and the DESTINATION
        argument is a file object open for writing (or
        anything with a write() method).
        The only reason for overriding this would be to change
        the block size or perhaps to replace newlines by CRLF
        -- note however that this the default server uses this
        to copy binary data as well.
        """
        shutil.copyfileobj(source, outputfile)
