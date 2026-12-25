"""C++20 单文件练习。用法见 README。只对自己信任的代码执行本地测试。"""
import argparse
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor

BOOK = Path(__file__).resolve().parent
ROOT = BOOK.parent
FENCE = "```"
HEADING = re.compile(r"###\s+(输入|输出)\s+([1-9]\d*)")


def read_examples(file):
    """逐个核对题面中的三级标题和代码块，防止跳过损坏的样例。"""
    lines = file.read_text(encoding="utf-8-sig").split("\n")
    blocks = []
    i = 0
    while i < len(lines):
        line = lines[i].strip()
        i += 1
        if line.startswith(FENCE):
            raise ValueError(f"{file} 第 {i} 行的代码块缺少样例标题")
        if not line.startswith("### "):
            continue
        tag = "输入" if len(blocks) % 2 == 0 else "输出"
        number = str(len(blocks) // 2 + 1)
        match = HEADING.fullmatch(line)
        if not match or match.groups() != (tag, number):
            raise ValueError(f"{file} 第 {i} 行应为 ### {tag} {number}")
        while i < len(lines) and not lines[i].strip():
            i += 1
        if i == len(lines) or lines[i].strip() != FENCE + "text":
            raise ValueError(f"{file} {line} 缺少 text 代码块")
        i += 1
        start = i
        while i < len(lines) and not lines[i].strip().startswith(FENCE):
            if HEADING.fullmatch(lines[i].strip()):
                raise ValueError(f"{file} {line} 在下一个样例前未闭合")
            i += 1
        if i == len(lines) or lines[i].strip() != FENCE:
            raise ValueError(f"{file} {line} 的代码块未闭合")
        blocks.append("\n".join(lines[start:i]))  # 保留输入与输出原有空白
        i += 1
    if len(blocks) < 4 or len(blocks) % 2:
        raise ValueError(f"{file} 需要至少两组完整样例")
    return list(zip(blocks[::2], blocks[1::2]))


# 每题增加一组或多组针对常见错法的输入，与题面样例分开。
EXTRA = {
    "C01": [("()](", "NO"), ("(", "NO"), ("]", "NO"), ("[]{}()", "YES")],
    "C02": [
        ("1\n-9", "-9"),
        ("3\n10000 10000 10000", "30000"),
    ],
    "C03": [("2\n0 0\n0 1", "1\n0 1"), ("2\n1 1\n2 2", "2\n1 1\n2 2"), ("3\n1 9\n2 3\n8 12", "1\n1 12")],
    "C04": [
        ("1\n3", "0"),
        ("5\n100000 0 0 0 100000", "300000"),
    ],
    "C05": [
        ("AAaBC\nAaB", "AaB"),
        ("aAa\nAA", "\"\""),
        ("aa\nA", "\"\""),
        ("bbaac\naab", "baa"),
        ("b\nb", "b"),
    ],
    "C06": [
        ("a\nbb", "2"),
        ("a\n", "1"),
        ("abcd\nad", "2"),
        ("abc\nabc", "0"),
        ("\n", "0"),
    ],
    "C07": [("1 1\n1", "1"), ("3 4\n1111\n1001\n1111", "1"), ("3 4\n1010\n0101\n1010", "6")],
    "C08": [("1 2\n2 1", "1"), ("1 4\n2 1 1 1", "3"), ("1 1\n1", "-1"), ("1 3\n2 1 2", "1")],
    "C09": [
        ("3 0", "YES"),
        ("3 3\n0 1\n1 2\n2 0", "NO"),
        ("4 3\n0 1\n1 2\n2 3", "YES"),
    ],
    "C10": [
        ("4 3 2\n1 3 2\n3 4 3\n4 2 4\n1 2\n2 1", "9\n9"),
        ("2 3 3\n1 1 7\n1 2 3\n1 2 9\n1 1\n1 2\n2 1", "0\n3\n3"),
    ],
    "C11": [
        ("2 2 2 0\n0 1 0\n1 1 -1\n0\n1\n0 0 0 0", "0\n-Infinity"),
        ("2 2 2 0\n0 1 1\n0 1 2\n0\n1\n0 0 0 0", "0\n1"),
        ("4 4 4 0\n0 1 0\n1 1 -1\n1 2 1\n2 3 1\n0\n1\n2\n3\n0 0 0 0", "0\n-Infinity\n-Infinity\n-Infinity"),
        ("3 2 3 0\n1 1 -1\n1 2 -2\n0\n1\n2\n0 0 0 0", "0\nImpossible\nImpossible"),
        ("1 0 1 0\n0\n0 0 0 0", "0"),
    ],
    "C12": [("2\n1 2", "1"), ("5\n3 1\n2 3\n1 4\n5 4", "4"), ("6\n1 2\n1 3\n2 4\n2 5\n3 6", "4")],
    "C13": [
        ("1\n", "\"\""),
        ("3\nx\ny\nx", "\"x\" \"x\"\n\"y\""),
        ("3\naz\nza\nza", "\"az\" \"za\" \"za\""),
    ],
    "C14": [
        ("1 4\nput 1 0\nget 1\nput 2 2\nget 1", "0\n-1"),
        ("2 6\nput 1 5\nput 2 6\nput 1 7\nput 3 8\nget 1\nget 2", "7\n-1"),
    ],
    "C15": [
        ("200\n" + " ".join(["100"] * 200), "YES"),
        ("2\n1 3", "NO"),
        ("6\n1 1 1 1 1 1", "YES"),
    ],
    "C16": [("z", "z"), ("cba", "abc\nacb\nbac\nbca\ncab\ncba"), ("aabb", "aabb\nabab\nabba\nbaab\nbaba\nbbaa")],
    "C17": [
        ("q", "q"),
        ("abacdc", "aba"),
        ("aaaa", "aaaa"),
    ],
    "C18": [
        ("az\naz", "YES"),
        ("xyz\nyz", "NO"),
        ("abc\nacb", "NO"),
    ],
    "C19": [
        ("9?9", "YES"),
        ("0P", "NO"),
        ("A--a", "YES"),
    ],
    "C20": [
        ("BA", "NO"),
        ("Ab1", "YES"),
        ("a$b", "NO"),
        ("b52", "NO"),
        ("Aei", "NO"),
    ],
    "C21": [
        ("a\naa", "NO"),
        ("zz\nzz", "YES"),
    ],
    "C22": [
        ("a\naa", "-1"),
        ("zzzz\nzz", "0 1 2"),
        ("aba\na", "0 2"),
    ],
    "C23": [
        ("4 2\n1 -1 1 2", "3"),
        ("3 0\n0 0 0", "3"),
        ("3 300\n100 100 100", "3"),
        ("4 -2\n1 -1 -2 4", "3"),
    ],
    "C24": [
        ("ab cd\nab ca", "NO"),
        ("aa\nab", "NO"),
        ("Aa\nxX", "YES"),
    ],
    "C25": [
        ("3\n1\nX 0\nA 0\nA 0", "X 0\nA 0\nA 0"),
        ("2\n0\nB 100\nA 100", "B 100\nA 100"),
    ],
    "C26": [
        ("1 1\n2 1 2", "NO"),
        ("3 2\n1 0 3\n1 0 3\n2 3 6", "YES"),
    ],
    "C27": [
        ("1 1\n0\n0", "0"),
        ("3 3\n0 0 1\n1 0 0", "0 1"),
    ],
    "C28": [
        ("1\n-1000000000", "1"),
        ("5\n2 1 2 3 4", "4"),
        ("4\n8 2 4 6", "1"),
        ("0", "0"),
    ],
    "C29": [
        ("1 2\n5\n5 5", "5\n-1"),
        ("3 3\n2 4 9\n1 3 8", "-1\n2\n4"),
    ],
    "C30": [
        ("3 2 0\n1 2 1", "YES"),
        ("2 1 1000000000\n-1000000000 1000000000", "NO"),
        ("2 1 0\n0 1", "NO"),
    ],
    "C31": [
        ("1 100", "1"),
        ("5 8", "3 2 5 4 1"),
        ("4 100", "4 1 3 2"),
    ],
    "C32": [
        ("1 2\n0 0", "0 0"),
        ("4 1\n1\n0\n1\n1", "1\n0\n1\n2"),
        ("2 3\n0 1 1\n1 1 0", "0 1 1\n1 1 0"),
    ],
    "C33": [
        ("3 5\n1 2\n1 2\n2 3\n2 3\n2 2", "1\n2\n4"),
        ("1 1\n1 1", "1"),
        ("4 4\n1 2\n1 3\n2 4\n3 4", "1\n1\n1\n2"),
        ("4 3\n3 4\n2 4\n2 3", "1\n0\n0\n0"),
    ],
    "C34": [
        ("1 3\ninsertFront 1\ninsertFront 2\ngetRear", "1\n0\n1"),
        ("2 5\nisEmpty\ndeleteLast\ninsertLast 4\ndeleteFront\nisEmpty", "1\n0\n1\n1\n1"),
    ],
    "C35": [
        ("3 2 3\n0 -1 0", "-1"),
        ("1 1 1\n-2", "-2"),
        ("5 2 2\n1 2 3 -8 9", "5"),
        ("4 3 4\n1000000000 1000000000 1000000000 -1", "3000000000"),
    ],
    "C36": [
        ("3\n1 2 3", "9"),
        ("3\n1 9 1", "13"),
        ("8\n20000 20000 20000 20000 20000 20000 20000 20000", "480000"),
    ],
    "C37": [
        ("3 2 3\n-2 -2\n-3 -2 0", "-3\n-2\n-2"),
        ("2 1 1\n5\n5", "5"),
        ("1 0 3\n-4 -10 -2", "-4\n-4\n-2"),
        ("3 3 2\n8 9 5\n4 0", "5\n5"),
    ],
    "C38": [
        ("2\n2 1 3\n1 2", "1 2 3"),
        ("4\n0\n0\n1 -8\n0", "-8"),
        ("2\n3 -4 -4 4\n2 -4 0", "-4 -4 -4 0 4"),
    ],
    "C39": [
        ("3\n2 5 -", "-3"),
        ("3\n7 -3 /", "-2"),
        ("5\n200 200 * 4 -", "39996"),
    ],
    "C40": [
        ("1\n3", "3"),
        ("4\n0 0 0 0", "0"),
        ("5\n4 2 0 3 4", "6"),
        ("3\n10000 10000 10000", "30000"),
    ],
    "C41": [
        ("3\n1 2\n2 1\n1 2", "3"),
        ("2\n9 9\n9 9", "1"),
    ],
    "C42": [
        ("2\n1 2\n2 3", "1"),
        ("4\n-9 -8\n-7 -6\n0 1\n-6 1", "3"),
        ("2\n-2147483648 -2147483647\n2147483646 2147483647", "2"),
    ],
    "C43": [
        ("3 51\n4 1 4", "3 4 1 4"),
        ("3 2\n2 7 2", "1 7"),
        ("1 0\n0", "0"),
        ("5 3\n1 2 1 2 1", "5 1 2 1 2 1"),
    ],
    "C44": [
        ("3 1\n2 3", "0\n1 3\n1 2"),
        ("3 2\n2 3\n1 3", "1 3\n1 3\n2 1 2"),
    ],
    "C45": [
        ("1", "1"),
        ("2", "2"),
        ("10", "89"),
    ],
    "C46": [
        ("2 2\n5 1\n4 3", "9"),
        ("3 1\n200\n200\n200", "600"),
    ],
    "C47": [
        ("3\n0\n0 1\n1 0 1", "0"),
        ("2\n-2\n-8 -3", "-10"),
        ("3\n10000\n10000 0\n10000 0 0", "10000"),
    ],
    "C48": [
        ("1\n-9", "0"),
        ("4\n2 -3 1 8", "3"),
        ("5\n1000 1000 4 1000 1000", "2"),
    ],
    "C49": [
        ("2\n0 0", "true"),
        ("6\n3 3 3 5 5 5", "true"),
        ("7\n3 3 3 5 5 5 5", "false"),
    ],
    "C50": [
        ("5\n1 2 3\n3 2 1\n0 0 0\n0 0 0\n0 0 0", "2 6\n1 6\n3 0\n4 0\n5 0"),
        ("6\n100 100 100\n1 1 1\n2 2 2\n3 3 3\n4 4 4\n5 5 5", "1 300\n6 15\n5 12\n4 9\n3 6"),
    ],
    "C51": [
        ("1\n1 1", "1\n1"),
        ("4\n1 4\n1 3\n1 2\n4 6", "3\n1 2 3 2"),
        ("3\n2 3\n1 1\n4 5", "1\n1 1 1"),
    ],
    "C52": [
        ("4\n4\n4\n4\n4", "4"),
        ("1\n1", "1"),
        ("5\n500\n1\n250\n1\n1", "1\n250\n500"),
    ],
    "C53": [
        ("2 2\n1 3", "-1 -1"),
        ("1 3\n3", "0 0"),
        ("2 7\n4 6", "-1 -1"),
    ],
    "C54": [
        ("1\n5", "0"),
        ("3\n0 10000 0", "10000"),
    ],
    "C55": [
        ("101", "110"),
        ("9", "-1"),
        ("2147483647", "-1"),
        ("2147483476", "2147483647"),
    ],
    "C56": [
        ("2 14\n0 7\n7 0", "1"),
        ("3 3\n0 1 1\n1 0 1\n1 1 0", "2"),
        ("2 200000000\n0 100000000\n100000000 0", "1"),
    ],
    "C57": [
        ("x[a[b[c", "cbax"),
        ("a[b]c", "bac"),
    ],
    "C58": [
        ("1\n7\n1\n1 7 3", "7 3"),
        ("2\n1 4\n2\n2 1\n1 4 1", "4 1"),
    ],
    "C59": [
        ("1\n2 1000 1", "2 1 1000"),
        ("2\n2 5 9\n1 9", "1 9"),
    ],
    "C60": [
        ("2 1 2\n0 1\n0 1\n1 0", "YES\nNO"),
        ("4 3 2\n3 2\n2 1\n1 0\n3 0\n0 3", "YES\nNO"),
    ],
    "C61": [
        ("1 1000", "1001"),
        ("2 2\n6 7", "4\n13"),
    ],
    "C62": [
        ("9223372036854775807 1 -1\n-9223372036854775808 -1\n-111 100 +11", "9223372036854775807\n-9223372036854775809\n0"),
        ("7", "7"),
        ("4 4 4\n1 1", "12\n2"),
    ],
    "C63": [
        ("2 1 1\n1 1", "1"),
        ("2 1 -10000\n-9999 0", "-9999"),
        ("5 4 7\n1 3 3 5 9", "3 3 5 9"),
    ],
    "C64": [
        ("1 3\n3", "1"),
        ("4 10\n5 5 5 5", "2"),
    ],
    "A01": [
        ("A.a.b,b,B\n0", "b"),
        ("Cat,Dog dog!\n1\ndog", "cat"),
        ("Wind\n0", "wind"),
    ],
    "A02": [
        ("3\nx 1\nxa 90\nx 5", "3\n1\n2"),
        ("2\nz 100\na 0", "2\n1"),
    ],
    "A03": [
        ("3\n11111111 100000\n0 100000\n11111111 3", "0 100000\n11111111 100003"),
        ("1\n0 2", "0 2"),
    ],
    "A04": [
        ("3 0\n-1 0 1", "0 2"),
        ("4 4\n2 1 8 3", "1 3"),
    ],
    "A05": [
        ("2 2\n7 8\n1 2\n2 2", "15\n8"),
    ],
    "A06": [
        ("1 2\n1 1 10000\n1 1 10000", "20000"),
        ("3 1\n2 2 5", "0 5 0"),
    ],
    "A07": [
        ("1 0\n0", "1"),
        ("5 0\n1 -1 0 1 -1", "7"),
        ("3 0\n1 -1 0", "3"),
        ("20000 0\n" + " ".join(["0"] * 20000), "200010000"),
    ],
    "A08": [
        ("ABCDEF1 1", "8"),
        ("aab", "2"),
        ("dvdf", "3"),
        ("AaA", "2"),
    ],
    "A09": [
        ("3 2\n2 2 2\n-1 1\n3 5", "0\n0"),
        ("2 2\n1000000000 -1000000000\n-1000000000 1000000000\n5 1", "2\n0"),
    ],
    "A10": [
        ("4 4\n8 1 2 7", "8"),
        ("2 2\n1 1", "1"),
        ("2 2\n5 1", "5"),
        ("4 2\n500 500 500 500", "1000"),
    ],
    "A11": [
        ("4\n32 32 33 33", "2 1 0 0"),
    ],
    "A12": [
        ("3 2\n5 5 4", "5 5"),
        ("5 2\n9 9 1 0 0", "9 9 1 0"),
        ("3 3\n-8 -9 -7", "-7"),
        ("3 3\n-5 -2 -2", "-2"),
    ],
    "A13": [("4\n1 2\n1 2\n2 3\n3 4", "3")],
    "A14": [
        ("1\n1", "-1"),
        ("3\n0 1 1\n1 1 1\n0 0 0", "-1"),
        ("2\n0 0\n0 1", "-1"),
    ],
    "A15": [
        ("2 3\n1 1 2\n1 2 1\n2 2 1", "Y"),
        ("2 1\n2 1 2", "N"),
    ],
    "A16": [
        ("2 3 1\n1 2 9\n1 2 3\n2 2 0", "0 3"),
        ("3 2 1\n1 2 0\n2 3 0", "0 0 0"),
    ],
    "A17": [("1 6\n2 9", "9"), ("3 3\n1 1000000000\n1 1000000000\n1 1000000000", "3000000000")],
    "A18": [
        ("1 3\n2", "-1"),
        ("2 8\n4 5", "2"),
        ("2 6\n2147483647 3", "2"),
    ],
    "A19": [("3\n3 1 2", "2"), ("5\n3 1 2 2 3", "3")],
    "A20": [
        ("2 1", "1\n2"),
        ("3 1", "1\n2\n3"),
        ("1 1", "1"),
    ],
    "A21": [
        ("4 3\n3 1\n3 1\n1 2", "3 1 2 4"),
        ("3 2\n1 2\n2 1", "-1"),
    ],
    "A22": [
        ("2 1\n1 2 7", "7"),
        ("3 4\n1 1 1\n1 2 5\n1 2 2\n3 2 7", "9"),
    ],
    "A23": [
        ("2 2\n0 0\n1 2 5\n2 2 2", "5"),
        ("2 4\n2 -1\n1 2 5\n2 2 2\n1 1 -2\n2 1 2", "4\n4"),
        ("1 3\n1000000000\n1 1 1000000000\n1 1 -2000000000\n2 1 1", "0"),
    ],
    "A24": [
        ("3 4\n9 7 5\n1 1 3 2\n1 2 2 1\n2 1 2\n2 3 3", "21\n7"),
        ("2 3\n1 2\n1 1 2 3000000000\n2 1 1\n2 1 2", "3000000001\n6000000003"),
    ],
    "A25": [
        ("3 3 3\n1 2\n2 3\n1 2\n3 1\n2 2", "2\n3\n2"),
        ("7 1 1\n1 2\n2 3\n3 4\n1 5\n5 6\n6 7\n4 7", "1"),
    ],
    "A26": [
        ("aba\nabababa", "3"),
        ("abc\nab", "0"),
        ("a\naa", "2"),
    ],
    "A27": [
        ("1\n3 4\na\naa\na\na\naa\naaa\nb", "3\n1\n0\n0"),
        ("1\n3 3\n3Z\n3a\n3z\n3Z\n3\n33", "1\n3\n0"),
    ],
    "A28": [
        ("3 4\n1 1\n2 2\n4 4", "0\n1\n0"),
        ("2 1000000\n1 1000000\n-3 1000000000", "78498\nCrossing the line"),
    ],
    "A29": [("3\n1000000000 1000000000 1000000000", "5000000000")],
    "A30": [
        ("4 3\n1 3\n3 2\n2 4", "1"),
        ("2 2\n1 2\n1 2", "2"),
        ("3 2\n1 3\n2 3", "0"),
        ("20 19\n1 2\n2 3\n3 4\n4 5\n5 6\n6 7\n7 8\n8 9\n9 10\n10 11\n11 12\n12 13\n13 14\n14 15\n15 16\n16 17\n17 18\n18 19\n19 20", "1"),
    ],
    "A31": [
        ("(12+4)/(0-3)+2*7", "9"),
        ("9/2/2", "2"),
        ("1", "1"),
        ("-(3+4)*2", "-14"),
    ],
    "A32": [
        ("5\n-2 -2 1 1 3", "1\n-2 1 1"),
        ("3\n0 0 0", "1\n0 0 0"),
        ("4\n-3 1 1 1", "0"),
    ],
    "A33": [
        ("4\n3 3 1 1", "4"),
        ("3\n3 2 1", "3"),
    ],
    "A34": [("abca\nbaca", "3")],
    "A35": [
        ("4\n10\n4\n4\n4\n2 1\n3 1\n4 1", "12"),
    ],
    "A36": [
        ("1 4\n0 1 0 0", "1"),
        ("2 1\n0\n0", "0"),
        ("3 3\n0 1 0\n1 0 0\n0 1 0", "1"),
    ],
    "M01": [
        ("aab", "a"),
        ("abcacb", "a"),
    ],
    "M02": [
        ("2\n7 9\n7 9", "2"),
        ("2\n1 3\n3 5", "2"),
        ("2\n1 1\n2 2", "1"),
    ],
    "M03": [
        ("5 2\n1 1 2 2 1", "2 3"),
        ("4 3\n1 2 2 3", "1 4"),
        ("1 1\n1", "1 1"),
    ],
    "M04": [
        ("1 4 1\n0 1 1 0", "-1"),
        ("1 1 1\n0", "0"),
        ("1 2 1\n0 0", "1"),
    ],
    "M05": [
        ("4\n1 3 2 4", "2"),
        ("2\n5 5", "1"),
        ("3\n2 2 2", "1"),
        ("2\n1 2", "2"),
    ],
    "M06": [
        ("3 2\n3 1 2\n2 6", "1 3"),
        ("1 2\n2\n1 2", "0 1"),
    ],
    "M07": [
        ("3 3\n1 1 1\n1 2 1\n2 1 1", "-1"),
        ("2 2\n1 2 9\n1 2 1", "1"),
        ("3 2\n1 2 5\n2 3 1", "5"),
    ],
    "M08": [
        ("3\n1 2 10000\n2 3 10000\n3 4 10000", "30000"),
        ("2\n1 2 2\n1 3 1", "2"),
    ],
    "M09": [
        ("2 2 2\n-9 4\n5 -3\n1 1 1 1\n1 0 1 1", "-3\n2"),
        ("2 3 1\n1 2 3\n4 5 6\n1 2 1 2", "6"),
    ],
    "M10": [
        ("5 2\n2 1 1 3 -2", "1.5 1 2 0.5"),
        ("3 1\n3 2 2", "3 2 2"),
        ("2 2\n-2147483648 2147483647", "-0.5"),
        ("2 2\n2147483647 2147483647", "2147483647"),
    ],
    "M11": [
        ("3 3\n2 -2 3", "1"),
        ("4 6\n2 -4 3 3", "2"),
        ("2 9\n4 5", "2"),
        ("3 5\n1 1 5", "1"),
        ("2 2\n1 2", "1"),
        ("3 3\n1 3 -1", "1"),
        ("3 1000000000\n100000 100000 100000", "-1"),
    ],
    "M12": [
        ("3 3\n1 2 10\n1 2 1\n2 3 12", "7"),
        ("3 2\n1 2 5\n2 3 1", "3"),
        ("4 3\n1 2 1000000000\n2 3 1000000000\n3 4 1000000000", "2500000000"),
        ("2 1\n1 2 1", "0"),
    ],
}


OUTPUT_CAP = 1024 * 1024


def stop_tree(proc):
    """只终止本次启动的程序及其子进程。g++ 可能另启 cc1plus、汇编器和链接器。"""
    if os.name == "nt":
        if proc.poll() is not None:
            return
        taskkill = Path(os.environ["SystemRoot"]) / "System32" / "taskkill.exe"
        try:
            subprocess.run([str(taskkill), "/T", "/F", "/PID", str(proc.pid)],
                           stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                           stderr=subprocess.DEVNULL, timeout=5)
        except (OSError, subprocess.TimeoutExpired):
            pass
        if proc.poll() is None:
            proc.kill()
    else:
        try:
            os.killpg(proc.pid, signal.SIGKILL)  # 对应下方新建的独立进程组
        except ProcessLookupError:
            pass
    proc.wait()


def run_limited(cmd, data, directory, env, seconds):
    """分别读取两个管道，共用一个字节上限。输入使用临时文件，避免写入大样例时阻塞计时。"""
    total = 0
    lock = threading.Lock()
    overflow = threading.Event()
    with tempfile.TemporaryFile(dir=directory) as stdin:
        stdin.write(data)
        stdin.seek(0)
        with subprocess.Popen(cmd, cwd=directory, env=env, stdin=stdin,
                              start_new_session=(os.name != "nt"),
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE) as proc:
            deadline = time.monotonic() + seconds

            def drain(stream):
                nonlocal total
                result = bytearray()
                while chunk := stream.read1(16384):
                    with lock:
                        total += len(chunk)
                        if total > OUTPUT_CAP:
                            overflow.set()
                            continue  # 继续排空管道，丢弃超量数据，避免编译器子进程阻塞
                    result.extend(chunk)
                return result.decode("utf-8", errors="replace")

            with ThreadPoolExecutor(max_workers=2) as pool:
                stdout = pool.submit(drain, proc.stdout)
                stderr = pool.submit(drain, proc.stderr)
                try:
                    while not overflow.is_set():
                        left = deadline - time.monotonic()
                        if left <= 0:
                            raise subprocess.TimeoutExpired(cmd, seconds)
                        try:
                            proc.wait(timeout=min(0.02, left))
                            break
                        except subprocess.TimeoutExpired:
                            continue
                    else:
                        stop_tree(proc)
                except BaseException:
                    stop_tree(proc)
                    raise
            out, err = stdout.result(), stderr.result()
            if total > OUTPUT_CAP:
                raise ValueError("标准输出与标准错误合计超过 1 MiB，已停止运行")
            return proc.returncode, out, err


def preview(data):
    if len(data) <= 1000:
        return data
    return data[:1000] + f"…（仅显示前 1000 字符，共 {len(data)} 字符）"


def locate_exercises():
    """题号来自题型目录名，支持单一接口和一个头文件下的多个接口。"""
    exercises = {}
    for pattern in ("P[0-9][0-9]_*/*_*/题目.md", "P[0-9][0-9]_*/*/*_*/题目.md"):
        for page in ROOT.glob(pattern):
            key = page.parent.name.partition("_")[0]
            if key not in EXTRA:
                continue
            if key in exercises:
                raise ValueError(f"{key} 题号重复，检查 {page.parent} 和 {exercises[key]}")
            exercises[key] = page.parent
    return exercises


def check(key, folder, source, compiler, cache):
    cases = read_examples(folder / "题目.md")
    samples = len(cases)
    cases += EXTRA[key]
    return run_cases(key, source.read_bytes(), cases, samples, compiler, cache)


def run_cases(key, code, cases, samples, compiler, cache):
    with tempfile.TemporaryDirectory(prefix="cpp20-" + key + "-", dir=cache) as dest:
        env = dict(os.environ, TEMP=dest, TMP=dest, TMPDIR=dest)
        exe = Path(dest) / ("answer.exe" if os.name == "nt" else "answer")
        cmd = [compiler, "-std=c++20", "-O2", "-Wall", "-Wextra", "-pedantic",
               "-x", "c++", "-", "-o", exe.name]
        try:
            # Windows 上 MinGW 从重定向的文件读取 CRLF 时可能误报源文件变短。
            # 只统一送给编译器的换行，保留原文件和真实编译警告。
            code = code.replace(b"\r\n", b"\n")
            status, _, warnings = run_limited(cmd, code, dest, env, 60)
        except subprocess.TimeoutExpired:
            return False, f"{key} 编译超时"
        except ValueError as err:
            return False, f"{key} 编译时输出超限，{err}"
        if status:
            return False, f"{key} 编译失败，<stdin> 指你的源文件\n{preview(warnings)}"
        for i, (data, expected) in enumerate(cases):
            name = f"样例 {i+1}" if i < samples else f"补充 {i-samples+1}"
            try:
                status, out, err = run_limited([str(exe)], (data + "\n").encode(), dest, env, 3)
            except subprocess.TimeoutExpired:
                return False, f"{key} {name} 运行超过 3 秒\n输入\n{preview(data)}"
            except ValueError as exc:
                return False, f"{key} {name} 输出超限，{exc}\n输入\n{preview(data)}"
            actual = out.replace("\r\n", "\n").removesuffix("\n")
            if status or actual != expected:
                detail = ""
                if not status and actual.split() == expected.split():
                    detail = "内容一致，空白格式不同。当前按严格格式检查。\n"
                return False, (f"{key} {name} 未通过，退出码 {status}\n{detail}输入\n{preview(data)}\n"
                               f"期望输出\n{preview(expected)}\n实际输出（转义显示）\n{preview(out)!r}\n"
                               + preview(err))
    notes = preview(warnings).rstrip() + "\n" if warnings else ""
    return True, notes + f"{key} 通过 {samples} 组样例和 {len(cases)-samples} 组补充测试"


def main():
    for stream in (sys.stdout, sys.stderr):
        if not stream.isatty():
            stream.reconfigure(encoding="utf-8", errors="backslashreplace")
    parser = argparse.ArgumentParser(description="编译并自测单个 C++20 源文件，需 Python 3.9+ 和 g++")
    parser.add_argument("id", type=str.upper, help="单题如 C01、A07、M01，C、A、M 批量验证，CHECK 检查教材和起步程序，ALL 运行全部")
    parser.add_argument("file", nargs="?", type=Path, help="自己的 .cpp 路径，省略则测试参考程序")
    args = parser.parse_args()
    compiler = shutil.which("g++")
    if not compiler:
        parser.error("未找到 g++，请确认它在 PATH 中")
    compiler = os.path.abspath(compiler)  # 编译时会切换到独立目录
    batch = args.id in ("C", "A", "M", "ALL", "CHECK")
    if batch and args.file:
        parser.error("批量模式只用于参考程序。测试自己的文件时请指定题号")
    if not batch and args.id not in EXTRA:
        parser.error("未收录该题号，请查阅目录")
    if args.file and not args.file.is_file():
        parser.error("未找到要测试的源文件")
    if batch:
        keys = [key for key in EXTRA if args.id == "ALL" or key.startswith(args.id)]
    else:
        keys = [args.id]
    try:
        exercises = locate_exercises()
    except (OSError, ValueError) as err:
        parser.error(str(err))
    missing = [key for key in keys if key not in exercises]
    if missing:
        parser.error("请保留仓库根目录下的接口目录。缺少题目 " + "、".join(missing))
    cache = ROOT / ".cache"
    cache.mkdir(exist_ok=True)

    if args.id in ("CHECK", "ALL"):
        sys.dont_write_bytecode = True
        from 内容检查 import check_material
        try:
            examples = check_material(ROOT, EXTRA, read_examples)
        except (OSError, ValueError) as err:
            parser.error(str(err))

        def test_intro(example):
            page, code, data, output = example
            ok, detail = run_cases("intro", code.encode(), [(data, output)], 1, compiler, cache)
            return None if ok else f"{page.relative_to(ROOT)}\n{detail}"

        with ThreadPoolExecutor(max_workers=4) as pool:
            errors = [e for e in pool.map(test_intro, examples) if e]
        print(f"起步程序通过 {len(examples) - len(errors)}/{len(examples)}")
        if errors:
            print("\n".join(errors))
            return 1
        if args.id == "CHECK":
            return 0

    def test(key):
        folder = exercises[key]
        source = args.file or folder / (key + ".cpp")
        try:
            return check(key, folder, source, compiler, cache)
        except (OSError, ValueError) as err:
            return False, f"{key} 自测未完成，检查文件、样例格式和编译环境\n{err}"

    with ThreadPoolExecutor(max_workers=4) as pool:
        results = list(pool.map(test, keys))
    for _, report in results:
        print(report)
    passed = sum(ok for ok, _ in results)
    if len(keys) > 1:
        print(f"共通过 {passed}/{len(keys)} 题")
    return int(passed != len(keys))


if __name__ == "__main__":
    raise SystemExit(main())
