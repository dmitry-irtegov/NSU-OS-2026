import argparse
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("binary", help="путь к бинарнику")
parser.add_argument("--bufsiz", type=int, default=8192, help="буфер программы (по умолчанию 8192)")
args = parser.parse_args()
if args.bufsiz < 2:
    parser.error("буфер не меньше 2")


def check(name, data, expected):
    result = subprocess.run(
        [args.binary], input=data, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        timeout=5,
    )
    if result.returncode != 0 or result.stdout != expected or result.stderr:
        raise SystemExit(
            "FAIL: {}; код={}, ожидалось {} байт, получено {}; stderr={}".format(
                name, result.returncode, len(expected), len(result.stdout), result.stderr
            )
        )


check("пустой ввод", b"", b"")
check("точка в начале строки", b"one\n.stop\nignored\n", b"one\n")
check("точка внутри строки", b"a.b\n .\n.\nignored\n", b"a.b\n .\n")
check("порядок и пустые строки", b"one\n\ntwo\n.\n", b"one\n\ntwo\n")
check("EOF без переноса", b"one\ntwo", b"one\ntwo")

for boundary in (args.bufsiz - 1, args.bufsiz, 2 * (args.bufsiz - 1)):
    for offset in range(max(1, boundary - 2), boundary + 3):
        line = b"a" * offset + b".tail"
        check("точка на позиции {}, EOF".format(offset), line, line)
        check("точка на позиции {}, перенос".format(offset),
              line + b"\n.\nignored\n", line + b"\n")
        line = b"a" * offset + b"\n"
        check("стоп после строки длины {}".format(offset), line + b".\nignored\n", line)

print("OK")

