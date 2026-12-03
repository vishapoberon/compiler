"""Check installed console-game modules and terminal restoration on Unix."""

import argparse
import fcntl
import os
from pathlib import Path
import pty
import select
import struct
import subprocess
import termios
import time


PENDIN = getattr(termios, "PENDIN", 0)


def without_pending(attributes):
    attributes = list(attributes)
    attributes[3] &= ~PENDIN
    return attributes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--voc", type=Path, required=True)
    parser.add_argument("--vocroot", type=Path, required=True)
    parser.add_argument("--work", type=Path, required=True)
    parser.add_argument("--model", choices=("2", "C"), required=True)
    args = parser.parse_args()
    work = args.work.resolve()
    work.mkdir(parents=True, exist_ok=True)
    image = args.vocroot.resolve()
    env = dict(os.environ, VOCROOT=str(image), VOCLIBDIR=str(image / "lib"),
               OBERON=str(image / args.model / "sym"))
    source = Path(__file__).with_name("TestCRT.Mod")
    subprocess.run([str(args.voc.resolve()), "-O" + args.model, "-sm", str(source)],
                   cwd=work, env=env, check=True)
    executable = work / "TestCRT"
    output = subprocess.check_output([str(executable), "output"], cwd=work, env=env)
    expected = (b"\x1b[12345A\x1b[12345;23456H\x1b[12L\x1b[34M"
                b"\x1b[1;3;4;38;2;255;128;64m"
                b"\x1b[34;12H\x1b[2J\x1b[1;1H\x1b[1M\x1b[1L"
                b"\x1b[22m\x1b[5m\x1b[92m\x1b[25m\x1b[97m\x1b[102m\x1b[0m\n")
    assert output == expected, (output, expected)
    output = subprocess.check_output([str(executable), "clear"], cwd=work, env=env)
    assert output == b"\x1b[2J\x1b[1;1H", output
    result = subprocess.run([str(executable), "pipe"], cwd=work, env=env,
                            input=b"", capture_output=True, timeout=10)
    assert result.returncode == 0 and result.stdout == b"pipe checks passed\n", result

    def terminal(mode, chunks=(), keys=()):
        master, slave = pty.openpty()
        fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", 45, 123, 0, 0))
        original = termios.tcgetattr(slave)
        process = subprocess.Popen([str(executable), mode, str(len(keys))],
                                   cwd=work, env=env, stdin=slave, stdout=slave,
                                   stderr=subprocess.PIPE)
        received = bytearray()
        try:
            deadline = time.monotonic() + 10
            while b"ready\r\n" not in received:
                remaining = deadline - time.monotonic()
                assert remaining > 0, (mode, received)
                readable, _, _ = select.select([master], [], [], remaining)
                assert readable, (mode, received)
                received.extend(os.read(master, 4096))
            if mode in ("keys", "poll"):
                current = termios.tcgetattr(slave)
                assert not current[3] & (termios.ECHO | termios.ICANON | termios.ISIG), current
            for chunk in chunks:
                os.write(master, chunk)
                if len(chunks) > 1:
                    time.sleep(0.02)
            status = process.wait(timeout=10)
            while select.select([master], [], [], 0)[0]:
                received.extend(os.read(master, 4096))
            error = process.stderr.read()
            assert status == (100 if mode == "halt" else 0), (mode, status, received, error)
            assert (without_pending(termios.tcgetattr(slave)) ==
                    without_pending(original)), (mode, "terminal settings not restored")
            actual = [int(line[4:]) for line in bytes(received).splitlines() if line.startswith(b"key:")]
            assert actual == list(keys), (chunks, actual, keys, received, error)
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()
            process.stderr.close()
            termios.tcsetattr(slave, termios.TCSANOW, original)
            os.close(master)
            os.close(slave)

    terminal("poll", (b"x",))
    terminal("keys", (b"a\x1b[A\x1b[B\x1b[C\x1b[D\x1b[H\x1b[F",),
             (97, 256, 257, 259, 258, 260, 261))
    terminal("keys", (b"\x1bOP\x1bOQ\x1bOR\x1bOS\x1b[15~\x1b[17~\x1b[18~"
                      b"\x1b[19~\x1b[20~\x1b[21~\x1b[23~\x1b[24~",), range(266, 278))
    terminal("keys", (b"\x1b[1~\x1b[2~\x1b[3~\x1b[4~\x1b[5~\x1b[6~",),
             (260, 264, 265, 261, 262, 263))
    terminal("keys", (b"\x1b", b"[", b"A"), (256,))
    terminal("keys", (b"\x1b",), (27,))
    terminal("keys", (b"\x1bz\x1b[Z",), (27, 122, 27, 91, 90))
    terminal("keys", (b"\x1b[",), (27, 91))
    terminal("keys", (b"\x1b[9999~",), (27, 91, 57, 57, 57, 57, 126))
    terminal("keys", (b"\x1b[1;5A",), (256,))
    terminal("keys", (b"\x1bOx",), (27, 79, 120))
    terminal("keys", (b"\x00\r\x03\x7f",), (0, 13, 3, 127))
    terminal("keys", (b"\x1b[" + b"0" * 40 + b"A",), (27, 91, *([48] * 40), 65))
    terminal("reopen")
    terminal("cleanup")
    terminal("halt")
    print("crt: screen output, key decoding, polling and terminal restoration passed in model " + args.model)


if __name__ == "__main__":
    main()
