#!/usr/bin/env python3
"""Тестовый клиент: LOGIN||SALT16||SHA1(SALT16||PASSWORD) -> OK/ERR -> двоичный обмен."""
import argparse, hashlib, random, socket, struct, sys

def p32(x): return struct.pack('<I', x)

def rd(s, n):
    b = b''
    while len(b) < n:
        c = s.recv(n - len(b))
        if not c: raise EOFError('сервер закрыл соединение')
        b += c
    return b

ap = argparse.ArgumentParser()
ap.add_argument('-p', '--port', type=int, default=33333)
ap.add_argument('-u', '--user', default='student')
ap.add_argument('-w', '--password', default='P@ssw0rd')
ap.add_argument('-c', '--case', default='ok')
ap.add_argument('-v', '--vectors', default='1,2,3;0,0;5')
ap.add_argument('-n', '--number', type=int, default=1000000)
o = ap.parse_args()

login, pwd = o.user, o.password
salt = '%016X' % random.getrandbits(64)      # 64 бита, 16 hex-цифр, дополнение нулями слева
if o.case == 'badlogin': login = 'ghost'
if o.case == 'badpass':  pwd = 'wrong_password'
if o.case == 'badsalt':  salt = 'ZZZZZZZZZZZZZZZZ'
h = hashlib.sha1((salt + pwd).encode()).hexdigest().upper()

s = socket.create_connection(('127.0.0.1', o.port), timeout=60)
try:
    if o.case == 'close':
        s.close(); print('Соединение закрыто без передачи данных'); sys.exit(0)
    s.sendall((login + salt + h).encode())
    ans = rd(s, 2)
    if ans != b'OK': ans += rd(s, 1)
    print('Ответ сервера:', ans.decode())
    if ans != b'OK': sys.exit(1)

    if o.case == 'novectors':
        s.sendall(p32(0)); print('Передано 0 векторов'); sys.exit(0)
    if o.case == 'oversize':
        s.sendall(p32(1) + p32(16777217))
        print('Передан размер вектора 16777217, ответ:', s.recv(4)); sys.exit(0)
    if o.case == 'big':
        n = o.number
        s.sendall(p32(1) + p32(n))
        blk = struct.pack('<1000I', *([3] * 1000))
        for _ in range(n // 1000): s.sendall(blk)
        if n % 1000: s.sendall(struct.pack('<%dI' % (n % 1000), *([3] * (n % 1000))))
        r = struct.unpack('<I', rd(s, 4))[0]
        print('Результат:', r, '| ожидалось:', 9 * n)
        sys.exit(0 if r == 9 * n else 3)

    vs = [[int(x) for x in t.split(',')] if t else [] for t in o.vectors.split(';')]
    s.sendall(p32(len(vs)))
    res = []
    for v in vs:
        s.sendall(p32(len(v)) + b''.join(p32(x) for x in v))
        r = struct.unpack('<I', rd(s, 4))[0]
        res.append(r); print('Вектор', v, '->', r)
    print('Результаты:', res)
except (EOFError, OSError) as e:
    print('Сетевая ошибка:', e); sys.exit(2)
finally:
    try: s.close()
    except OSError: pass
