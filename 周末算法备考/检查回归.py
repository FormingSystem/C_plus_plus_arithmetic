"""用内存中的错误版本验证教材检查器，不改动教材文件。"""
import sys
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
import 内容检查
from 自测 import EXTRA, ROOT, locate_exercises, read_examples


class MaterialTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.folders = locate_exercises()
        cls.page = cls.folders["C23"].parent / "README.md"

    def reject(self, page, original, change, reason):
        read = 内容检查.read
        text = read(page)
        self.assertIn(original, text)
        broken = text.replace(original, change, 1)
        with patch.object(内容检查, "read", lambda p: broken if p == page else read(p)):
            with self.assertRaisesRegex(ValueError, reason):
                内容检查.check_material(ROOT, EXTRA, read_examples)

    def test_card_outside_level(self):
        self.reject(self.page, "### C23　", "## 补充\n\n### C23　", "未在所属难度下检查.*C23")

    def test_swapped_links(self):
        folder = self.folders["C23"].name
        self.reject(self.page,
                    f"[题解]({folder}/题解.md) · [C++]({folder}/C23.cpp)",
                    f"[题解]({folder}/C23.cpp) · [C++]({folder}/题解.md)",
                    "C23 的链接文字与文件错配")
        self.reject(self.folders["C23"] / "题目.md",
                    "[查看题解](题解.md) · [完整 C++17 程序](C23.cpp)",
                    "[查看题解](C23.cpp) · [完整 C++17 程序](题解.md)",
                    "缺少到 题解.md 的对应链接")

    def test_code_mentioned_only_in_comment(self):
        source = self.folders["A03"] / "A03.cpp"
        self.reject(source, "++count[x];", "count[x] += 1; // ++count[x];", "源码中未找到")

    def test_stale_catalogue(self):
        self.reject(ROOT / "周末算法备考/题库.md", "first.emplace(sum, i)",
                    "first[sum] = i", "C23 的难度或关键调用")

    def test_non_prefix_answer(self):
        # 错解只考虑从首元素开始的区间。至少一组补测必须让它失败。
        for data, expected in EXTRA["C23"]:
            n, k, *values = map(int, data.split())
            self.assertEqual(n, len(values))
            prefix = longest = 0
            for i, x in enumerate(values, 1):
                prefix += x
                if prefix == k:
                    longest = i
            if longest != int(expected):
                return
        self.fail("C23 的补测未排除只看前缀的错解")

    def test_ignore_generated_google_docs_only(self):
        book = ROOT / "周末算法备考"
        lab = book / "00_环境" / "algo-lab"
        generated = lab / "build/gcc-debug/_deps/googletest-src/README.md"
        authored = [lab.parent / "README.md", book / "build/README.md"]
        with patch.object(type(book), "rglob", return_value=[generated, *authored]):
            self.assertEqual(list(内容检查.book_pages(book)), authored)


if __name__ == "__main__":
    unittest.main()
