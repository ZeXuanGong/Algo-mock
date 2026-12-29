# -*- coding: utf-8 -*-
"""对拍程序。在本文件夹里打开命令行运行（Windows、Linux 都行，要装好 g++ 和 Python 3）：
    python stress.py data my.cpp   用 data/ 里的全部数据测你自己的 my.cpp，像 OJ 一样报 AC、WA、TLE、RE 和用时
    python stress.py my.cpp        把 my.cpp 和 brute 对拍 300 组小数据，不一样就停下来，打印那组数据
    python stress.py my.cpp 2000   同上，对拍 2000 组
    python stress.py               std 和 brute 对拍，再看 wrong 会不会被抓住（出题人自查用）
    python stress.py data          用 data/ 里的数据测 std 和 wrong
    python stress.py make          重新生成 data/ 和 data.zip
"""
import os, subprocess, sys, time, zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = '.exe' if os.name == 'nt' else ''
BUILD = os.path.join(HERE, 'build')          # 编译出来的程序放这里，可以整个删掉
CHECKER = os.path.join(HERE, 'checker.cpp')  # 只有 B 题（选择题）有
CASES = 10                                   # data/ 里一共几组
COUNT = 300                                  # 默认对拍几组


def short(p):
    """换成相对路径，文件夹名字里有中文时 g++ 也找得到"""
    try:
        return os.path.relpath(p, HERE)
    except ValueError:                       # 在另一个盘
        return p


def compile_cpp(src, name=None):
    """和学校 OJ 一样的命令：g++ -O2 -std=c++11"""
    if not os.path.exists(src):
        sys.exit('找不到文件：' + src)
    os.makedirs(BUILD, exist_ok=True)
    exe = os.path.join(BUILD, (name or os.path.splitext(os.path.basename(src))[0]) + EXE)
    if name or not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        try:
            r = subprocess.run(['g++', '-O2', '-std=c++11', '-o', short(exe), short(src)], cwd=HERE)
        except FileNotFoundError:
            sys.exit('找不到 g++。先装好它，再把它的 bin 文件夹加进环境变量 PATH')
        if r.returncode:
            sys.exit('编译不过：' + src)
    return exe


def own(name):
    return compile_cpp(os.path.join(HERE, name + '.cpp'))


def run(exe, data, *args, limit=None):
    """返回 (输出, 用时, 出了什么事)"""
    t = time.time()
    try:
        r = subprocess.run([exe] + [str(a) for a in args], input=data, stdout=subprocess.PIPE, timeout=limit)
    except subprocess.TimeoutExpired:
        return None, time.time() - t, 'TLE'
    return r.stdout, time.time() - t, 'RE' if r.returncode else ''


def right(data, got, want):
    """对不对，返回 (对不对, 评测的话)。有 checker.cpp 就用它，没有就逐行比，和 OJ 一样不计较行末空格"""
    if os.path.exists(CHECKER):
        exe, files = compile_cpp(CHECKER), ['tmp.in', 'tmp.you', 'tmp.ans']
        for name, s in zip(files, (data, got, want)):
            with open(os.path.join(BUILD, name), 'wb') as f:
                f.write(s)
        r = subprocess.run([exe] + files, stdout=subprocess.PIPE, cwd=BUILD)
        return r.returncode == 0, r.stdout.decode('utf-8', 'replace')
    f = lambda s: [x.rstrip() for x in s.decode('utf-8', 'replace').rstrip().split('\n')]
    return f(got) == f(want), ''


def check(exe, data, name):
    r = subprocess.run([exe], input=data, stderr=subprocess.PIPE)
    if r.returncode:
        sys.exit('这组输入不合法（%s）：%s' % (name, r.stderr.decode('utf-8', 'replace').strip()))


def stress(count, mine=None):
    gen, val, brute = own('gen'), own('validator'), own('brute')
    who = compile_cpp(mine, 'mine') if mine else own('std')
    wrong = None if mine else own('wrong')
    caught = 0
    for seed in range(1, count + 1):
        data = run(gen, b'', 'small', seed)[0]
        check(val, data, 'gen small %d' % seed)
        want = run(brute, data)[0]
        got, _, bad = run(who, data, limit=10)
        if bad or not right(data, got, want)[0]:
            print('第 %d 组不一样！输入：' % seed)
            print(data.decode())
            print('应该是：\n' + want.decode())
            print('你的是：\n' + (bad if bad else got.decode('utf-8', 'replace')))
            return 1
        if wrong:
            got, _, bad = run(wrong, data, limit=10)
            caught += bool(bad) or not right(data, got, want)[0]
    print('%d 组全部一样。' % count + ('wrong.cpp 在其中 %d 组上出错。' % caught if wrong else ''))
    return 0


def test_data(mine=None):
    progs = [('你的', compile_cpp(mine, 'mine'))] if mine else [(k, own(k)) for k in ('std', 'wrong')]
    passed = 0
    for i in range(1, CASES + 1):
        data, want = (open(os.path.join(HERE, 'data', '%d.%s' % (i, e)), 'rb').read() for e in ('in', 'out'))
        line, talk = '%2d' % i, ''
        for name, exe in progs:
            got, t, bad = run(exe, data, limit=5)
            if not bad and t > 1:
                bad = 'TLE'
            if not bad:
                ok, talk = right(data, got, want)
                bad = 'AC' if ok else 'WA'
            passed += bad == 'AC' and mine is not None
            line += '   %s %-3s %.3f 秒' % (name, bad, t)
        print(line, flush=True)
        if mine and talk:
            print(talk.rstrip())
    if mine:
        print('过了 %d 组，一共 %d 组。' % (passed, CASES))


def make_data():
    std, gen, val = own('std'), own('gen'), own('validator')
    os.makedirs(os.path.join(HERE, 'data'), exist_ok=True)
    with zipfile.ZipFile(os.path.join(HERE, 'data.zip'), 'w', zipfile.ZIP_DEFLATED) as z:
        for i in range(1, CASES + 1):
            data = run(gen, b'', 'data', i)[0].replace(b'\r\n', b'\n')
            check(val, data, 'gen data %d' % i)
            out = run(std, data)[0].replace(b'\r\n', b'\n')
            for e, s in (('in', data), ('out', out)):
                p = os.path.join(HERE, 'data', '%d.%s' % (i, e))
                with open(p, 'wb') as f:
                    f.write(s)
                z.write(p, '%d.%s' % (i, e))      # 直接放在压缩包最外层，不套文件夹
    print('data/ 和 data.zip 做好了，一共 %d 组。' % CASES)


if __name__ == '__main__':
    a = sys.argv[1:] or [str(COUNT)]
    if a[0] == 'data':
        test_data(os.path.abspath(a[1]) if len(a) > 1 else None)
    elif a[0] == 'make':
        make_data()
    elif a[0].endswith('.cpp'):
        sys.exit(stress(int(a[1]) if len(a) > 1 else COUNT, os.path.abspath(a[0])))
    else:
        sys.exit(stress(int(a[0])))
