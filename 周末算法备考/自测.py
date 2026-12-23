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
    "C02": [("1\n-9", "-9"), ("3\n1000000000 1000000000 1000000000", "3000000000")],
    "C03": [("2\n0 0\n0 1", "1\n0 1"), ("2\n1 1\n2 2", "2\n1 1\n2 2"), ("3\n1 9\n2 3\n8 12", "1\n1 12")],
    "C04": [("1\n3", "0"), ("5\n1000000000 0 0 0 1000000000", "3000000000")],
    "C05": [("aa\nA", "-1"), ("bbaac\naab", "baa"), ("b\nb", "b")],
    "C06": [("a\nbb", "2"), ("A\na", "1"), ("abcd\nad", "2"), ("abc\nabc", "0")],
    "C07": [("1 1\n1", "1"), ("3 4\n1111\n1001\n1111", "1"), ("3 4\n1010\n0101\n1010", "6")],
    "C08": [("1 2\n2 1", "1"), ("1 4\n2 1 1 1", "3"), ("1 1\n1", "-1"), ("1 3\n2 1 2", "1")],
    "C09": [("2 2\n1 2\n1 2", "YES"), ("3 0", "YES"), ("3 3\n1 2\n2 3\n3 1", "NO")],
    "C10": [
        ("4 3 2\n1 3 2\n3 4 3\n4 2 4\n1 2\n2 1", "9\n-1"),
        ("2 3 3\n1 1 7\n1 2 0\n1 2 9\n1 1\n1 2\n2 1", "0\n0\n-1"),
    ],
    "C11": [
        ("2 2 1\n1 2 1\n1 2 2", "0 1"),
        ("4 4 1\n1 2 0\n2 2 -1\n2 3 1\n3 4 1", "0 -INF -INF -INF"),
        ("3 2 1\n2 2 -1\n2 3 -2", "0 INF INF"),
        ("4 3 1\n3 4 -1000000000\n2 3 -1000000000\n1 2 -1000000000", "0 -1000000000 -2000000000 -3000000000"),
    ],
    "C12": [("2\n1 2", "1"), ("5\n3 1\n2 3\n1 4\n5 4", "4"), ("6\n1 2\n1 3\n2 4\n2 5\n3 6", "4")],
    "C13": [("1 1\n2 9\n1", "0"), ("1 2\n1 5\n1\n1", "1 5\n1 5"), ("3 1\n2 9\n2 1\n2 1\n2", "3 9 1 1")],
    "C14": [("3 0\n1 1 1", "0"), ("5 2\n1 2 1 3 1", "2")],
    "C15": [("2\n10000 10000", "YES"), ("1\n20000", "NO"), ("6\n1 1 1 1 1 1", "YES")],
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
        ("_", "YES"),
        ("if", "YES"),
        ("a-b", "NO"),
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
        ("3 3000000000\n1000000000 1000000000 1000000000", "3"),
        ("4 -2\n1 -1 -2 4", "3"),
    ],
    "C24": [
        ("abc\nab", "NO"),
        ("aa\nab", "NO"),
        ("Aa\nxX", "YES"),
    ],
    "C25": [
        ("2 2\n9 0\n3 100\n0 0\n0 100", "9\n3 9"),
        ("3 1\n8 60\n1 60\n5 60\n60 60", "8 1 5"),
    ],
    "C26": [
        ("3\nRUN 0\nADD 0 9\nRUN 0", "-1\n9"),
        ("4\nADD 2 6\nADD 1 4\nRUN 1\nRUN 2", "4\n6"),
    ],
    "C27": [
        ("1 1\n-1\n-1", "-1"),
        ("3 3\n0 0 1\n1 0 0", "0 1"),
    ],
    "C28": [
        ("1\n-1000000000", "1"),
        ("5\n2 1 2 3 4", "4"),
        ("4\n8 2 4 6", "1"),
    ],
    "C29": [
        ("1 2\n5\n5 5", "5\n-1"),
        ("3 3\n2 4 9\n1 3 8", "-1\n2\n4"),
    ],
    "C30": [
        ("3\n+ -2000000000\n+ 1999999999\n? 2000000000", "1999999999"),
        ("4\n+ 0\n? -3\n- 0\n? 1", "0\nEMPTY"),
    ],
    "C31": [
        ("1 1000000000000000000", "1"),
        ("5 8", "3 2 5 4 1"),
        ("4 1000000000000000000", "4 1 3 2"),
    ],
    "C32": [
        ("1 2\n11", "0 0"),
        ("4 1\n0\n1\n0\n0", "1\n0\n1\n2"),
        ("2 3\n100\n001", "0 1 1\n1 1 0"),
    ],
    "C33": [
        ("1 0 1", "1"),
        ("4 4 1\n1 2\n1 3\n2 4\n3 4", "1 1 1 2"),
        ("4 3 4\n3 4\n2 4\n2 3", "0 1 1 1"),
    ],
    "C34": [
        ("4\nL 1\nR 2\nREV\nPL", "2"),
        ("7\nR 4\nL 4\nREV\nREV\nPL\nPL\nPR", "4\n4\nEMPTY"),
        ("5\nREV\nL 0\nR 2\nPR\nPL", "2\n0"),
    ],
    "C35": [
        ("1 1 1\n-2", "-2"),
        ("5 2 2\n1 2 3 -8 9", "5"),
        ("4 3 4\n1000000000 1000000000 1000000000 -1", "3000000000"),
    ],
    "C36": [
        ("3\n1 2 3", "9"),
        ("3\n1 9 1", "13"),
        ("8\n100000000 100000000 100000000 100000000 100000000 100000000 100000000 100000000", "2400000000"),
    ],
    "C37": [
        ("3 2\nADD 5\nADD 5\nASK", "5"),
        ("5 1\nADD -4\nASK\nADD -10\nADD -2\nASK", "-4\n-2"),
        ("2 99\nASK\nASK", "NA\nNA"),
    ],
    "C38": [
        ("2\n2 1 3\n1 2", "1 2 3"),
        ("4\n0\n0\n1 -8\n0", "-8"),
        ("2\n3 -4 -4 4\n2 -4 0", "-4 -4 -4 0 4"),
    ],
    "C39": [
        ("3\n2 5 -", "-3"),
        ("3\n7 -3 /", "-2"),
        ("5\n1000000000 1000000000 * 4 -", "999999999999999996"),
    ],
    "C40": [
        ("1\n3", "3"),
        ("4\n0 0 0 0", "0"),
        ("5\n4 2 0 3 4", "6"),
        ("3\n1000000000 1000000000 1000000000", "3000000000"),
    ],
    "C41": [
        ("1\n-1 0", "1\n-1 0"),
        ("4\n0 1\n0 -1\n1 0\n0 1", "3\n0 -1\n0 1\n1 0"),
    ],
    "C42": [
        ("2\n1 2\n2 3", "1"),
        ("4\n-9 -8\n-7 -6\n0 0\n-6 1", "3"),
    ],
    "C43": [
        ("3 2\n2 7 2", "1 7"),  # 删除数 2，剩余数 1
        ("1 0\n0", "0"),
        ("5 -3\n1 2 1 2 1", "5 1 2 1 2 1"),
    ],
    "C44": [
        ("1 2\n1 1\n1 1", "2 1 1"),
        ("3 2\n3 2\n3 1", "0\n0\n2 2 1"),
    ],
    "C45": [
        ("1", "1"),
        ("2", "2"),
        ("10", "89"),
    ],
    "C46": [
        ("2 2\n5 1\n4 3", "9"),
        ("3 1\n-1000000000\n-1000000000\n-1000000000", "-3000000000"),
    ],
    "C47": [
        ("2\n-2\n-8 -3", "-5"),
        ("3\n1000000000\n1000000000 0\n1000000000 0 0", "3000000000"),
    ],
    "C48": [
        ("1\n-9", "1"),
        ("4\n2 -3 1 8", "4"),
        ("5\n1000000000 1000000000 4 1000000000 1000000000", "3"),
    ],
    "C49": [
        ("2\n-12 -18", "6"),
        ("4\n10 0 -15 7", "1"),
        ("2\n-2147483648 0", "2147483648"),
    ],
    "C50": [
        ("2\n1 1 2 3\n2 3 2 1", "2 6\n1 6"),
        ("2\n5 0 0 0\n3 0 0 0", "3 0\n5 0"),
    ],
    "C51": [
        ("1\n0 1", "1\n1"),
        ("4\n0 4\n0 3\n0 2\n4 6", "3\n1 2 3 1"),
        ("4\n1 2\n0 1\n1 3\n0 1", "2\n1 1 2 2"),
    ],
    "C52": [
        ("4\n4 4 4 4", "4"),
        ("1\n0", "0"),
        ("5\n1000000000 1 -1000000000 1 1", "-1000000000 1 1000000000"),
    ],
    "C53": [
        ("2 2\n1 3", "-1 -1"),  # 空匹配段可能在数组中间
        ("1 3\n3", "1 1"),
        ("2 7\n4 6", "-1 -1"),
    ],
    "C54": [
        ("1\n5", "0"),
        ("3\n0 1000000000 0", "1000000000"),
    ],
    "C55": [
        ("101", "110"),
        ("9", "-1"),
    ],
    "C56": [
        ("3\n0 9 1\n1 0 9\n9 1 0", "3"),
        ("3\n0 1000000000 1000000000\n1000000000 0 1000000000\n1000000000 1000000000 0", "3000000000"),
    ],
    "C57": [
        ("x[a[b[c", "cbax"),
        ("a[b]c", "bac"),
    ],
    "C58": [
        ("1 0", "1"),
        ("4 2\n4 1\n1 4", "1 4 2 3"),
    ],
    "C59": [
        ("1 1\n9999\n9999", "1"),
        ("3 2\n0 0 0\n0 0", "1"),
    ],
    "C60": [
        ("1 0 1\n1 1", "YES"),
        ("3 3 2\n3 2\n2 1\n1 2\n3 1\n1 3", "YES\nNO"),
    ],
    "C61": [
        ("0\n0\n-1", "0"),
        ("2 -2 6 7", "0\n13"),
    ],
    "C62": [
        ("2\n\n7", "0\n7"),
        ("2\n-3 3\n", "0\n0"),
    ],
    "C63": [
        ("2 1\n-2000000000 2000000000\n0", "-2000000000"),
        ("2 2\n-2000000000 2000000000\n1900000000 -1999999999", "2000000000\n-2000000000"),
    ],
    "C64": [
        ("1 3\n3", "1"),
        ("4 10\n5 5 5 5", "2"),
    ],
    "A01": [("A-a", "a a"), ("", "EMPTY"), ("   ##3@a_8   ", "3 a 8")],
    "A02": [("3\n7 9 1\n6 9 1\n3 9 1", "3 6 7")],
    "A03": [("3\n1000000000 0 -1000000000", "3\n-1000000000 1\n0 1\n1000000000 1")],
    "A04": [("3 0\n-1 -1 1", "1 3")],
    "A05": [("2 2\n-7 7\n1 2\n2 2", "0\n7")],
    "A06": [("1 2\n1000000000\n1 1 1000000000\n1 1 1000000000", "3000000000")],
    "A07": [
        ("1 0\n0", "1"),
        ("5 0\n1 -1 0 1 -1", "7"),
        ("3 0\n1 -1 0", "3"),
    ],
    "A08": [("a", "1"), ("dvdf", "3"), ("abcabcbb", "3")],
    "A09": [
        ("3 2\n2 2 2\n-1 1\n3 5", "0\n0"),
        ("1 1\n-2147483648\n-2147483648 2147483647", "1"),
    ],
    "A10": [
        ("4 4\n8 1 2 7", "8"),
        ("2 2\n1 1", "1"),
        ("2 2\n5 1", "5"),  # [5,6] 取左中点才会在可行时收缩
        ("3 1\n1000000000 1000000000 1000000000", "3000000000"),
    ],
    "A11": [("4\n2 2 3 3", "2 1 0 0")],
    "A12": [
        ("5 2\n9 9 1 0 0", "9 9 1 0"),
        ("3 3\n-8 -9 -7", "-7"),
        ("3 3\n-5 -2 -2", "-2"),
    ],
    "A13": [("4\n1 2\n1 2\n2 3\n3 4", "3")],
    "A14": [("1 1\n#", "-1"), ("1 3\n...", "2")],
    "A15": [("2 3\n1 1 2\n1 2 1\n2 2 1", "Yes")],
    "A16": [
        ("4 4 2\n2 1 10\n2 1 0\n1 4 1\n3 2 0", "0 0 -1 1"),
        ("2 0 2", "-1 0"),
        ("2 3 1\n1 2 9\n1 2 3\n2 2 0", "0 3"),
    ],
    "A17": [("1 6\n2 9", "9"), ("3 3\n1 1000000000\n1 1000000000\n1 1000000000", "3000000000")],
    "A18": [
        ("1 3\n2", "-1"),
        ("2 8\n4 4", "2"),
        ("2 6\n3 3", "2"),
    ],
    "A19": [("3\n3 1 2", "2"), ("5\n3 1 2 2 3", "3")],
    "A20": [
        ("3 3", "1 2 3"),
        ("2 1", "1\n2"),
    ],
    "A21": [("4 3\n3 1\n3 1\n1 2", "3 1 2 4"), ("1 1\n1 1", "-1")],
    "A22": [("2 1\n1 2 7", "7"), ("3 4\n1 1 0\n1 2 5\n1 2 0\n3 2 7", "7")],
    "A23": [
        ("2 2\n0 0\n1 2 5\n2 2 2", "5"),
        ("2 4\n2 -1\n1 2 5\n2 2 2\n1 1 -2\n2 1 2", "4\n4"),
        ("1 3\n1000000000\n1 1 1000000000\n1 1 1000000000\n2 1 1", "3000000000"),
    ],
    "A24": [
        ("3 4\n-9 -7 -5\n1 1 3 -2\n1 2 2 1\n2 1 2\n2 3 3", "-8\n-7"),
        ("2 5\n0 0\n1 1 2 2\n1 1 2 3\n2 1 1\n1 1 1 -6\n2 1 2", "5\n5"),
    ],
    "A25": [
        ("3 3 3\n1 2\n2 3\n1 2\n3 1\n2 2", "2\n3\n2"),
        ("7 1 1\n1 2\n2 3\n3 4\n1 5\n5 6\n6 7\n4 7", "1"),
    ],
    "A26": [
        ("abababa\naba", "3"),
        ("ab\nabc", "0"),
        ("aa\na", "2"),
    ],
    "A27": [("3 4\na\naa\na\na\naa\naaa\nb", "3\n1\n0\n0")],
    "A28": [
        ("4 3\n0 1\n2 2\n4 4", "0\n1\n0"),
        ("10000000 1\n0 10000000", "664579"),
    ],
    "A29": [("3\n1000000000 1000000000 1000000000", "5000000000")],
    "A30": [
        ("4\n0 -1 2 -1\n-1 0 -1 3\n-1 1 0 -1\n-1 -1 -1 0", "6"),  # 第一候选无边，仍要转到 3 号站
        ("2\n0 1\n-1 0", "1"),
        ("3\n0 -1 1\n1 0 1\n1 1 0", "-1"),
        ("18\n" + "\n".join(" ".join("0" if i == j else "1000000000"
                                     for j in range(18)) for i in range(18)), "17000000000"),
    ],
    "A31": [
        (" ( 12 + 4 ) / (0-3) + 2*07 ", "9"),
        ("9/2/2", "2"),
        ("1\r", "1"),
    ],
    "A32": [
        ("5\n-2 -2 1 1 3", "1"),
        ("2\n0 0", "0"),
        ("4\n-3 1 1 1", "0"),
    ],
    "A33": [
        ("4\n3 3 1 1", "4"),
        ("3\n3 2 1", "3"),
    ],
    "A34": [("abca\nbaca", "3")],
    "A35": [("4\n10 4 4 4\n2 1\n1 3\n4 1", "12")],
    "A36": [
        ("3 3\n2 1\n2 1\n3 2", "2"),
        ("1 0", "0"),
        ("2 2\n2 1\n1 2", "0"),
    ],
    "M01": [
        ("3\nA-a\naa\na-A", "2 3"),
        ("4\nA-a\nA-a\na-A\n1", "2 2"),
        ("4\naa\nBB\nbb\nAA", "2 3"),
    ],
    "M02": [
        ("3\n0 1\n1 3\n2 3", "2 2"),
        ("2\n7 9\n7 9", "2 7"),
        ("2\n0 3\n3 6", "1 0"),
    ],
    "M03": [
        ("5 2\n1 1 2 2 1", "2 3"),
        ("4 3\n1 2 2 3", "1 4"),
    ],
    "M04": [
        ("1 4\n.##.", "-1"),
        ("1 1\n.", "0"),
        ("1 2\n..", "1"),
    ],
    "M05": [
        ("4\n1 3 2 4", "2 1"), ("2\n5 5", "1 1"),
        ("3\n2 2 2", "1 1"),
        ("2\n1 2", "2 1"),
    ],
    "M06": [
        ("3 2\n0 0 8\n0\n8", "2 0\n3 8"),
        ("1 2\n1\n1\n0", "1 1\n0 0"),
    ],
    "M07": [("3 3\n1 1 0\n1 2 1\n2 1 1", "-1"),
            ("2 2\n1 2 9\n1 2 0", "0"), ("3 2\n1 2 5\n2 3 1", "5")],
    "M08": [
        ("3\n0 1 1000000000\n1 2 1000000000\n2 3 1000000000", "3000000000"),
        ("2\n0 1 2\n0 2 1", "2"),
    ],
    "M09": [
        ("2 2 2\n-9 4\n5 -3\n2 2 2 2\n2 1 2 2", "-3\n2"),
        ("2 3 1\n1 2 3\n4 5 6\n2 3 2 3", "6"),
    ],
    "M10": [
        ("5 2\n2 1 1 3 -2", "1 1 1 -2"),
        ("3 1\n3 2 2", "3 2 2"),
        ("1 1\n9", "9"),
    ],
    "M11": [
        ("4 6\n2 -4 3 3", "2"),
        ("2 9\n4 5", "2"),
        ("3 5\n1 1 5", "1"),
        ("2 2\n1 2", "1"),
        ("3 3\n1 3 -1", "1"),
        ("3 3000000000\n1000000000 1000000000 1000000000", "3"),
        ("3 3000000001\n1000000000 1000000000 1000000000", "-1"),
        ("200000 1\n" + "0 " * 199999 + "0", "-1"),
    ],
    "M12": [
        ("1 0", "0"),
        ("3 3\n1 2 10\n1 2 1\n2 3 12", "7"),
        ("3 2\n1 2 5\n2 3 1", "3"),
        ("3 2\n1 2 0\n2 3 4", "2"),
        ("4 3\n1 2 1000000000\n2 3 1000000000\n3 4 1000000000", "2500000000"),
        ("2 2\n1 1 0\n1 2 1", "0"),
        ("4 3\n1 2 0\n2 3 1\n3 4 0", "0"),
        ("4 3\n1 2 0\n2 3 2\n3 4 0", "1"),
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
