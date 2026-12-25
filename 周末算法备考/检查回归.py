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

    def test_figure_in_wrong_card(self):
        # A04 和 A07 共用目录。互换图后路径仍有效，但推演跟错了题。
        directory = self.folders["A04"]
        self.reject(directory.parent / "README.md", "[放大原图](assets/A04.svg)",
                    "[放大原图](assets/A07.svg)", "A04 内嵌图或放大原图")
        self.reject(directory / "题解.md", "![查补数的四步](../assets/A04.svg)",
                    "![查补数的四步](../assets/A07.svg)", "A04 内嵌图或放大原图")

    def test_figure_catalogue(self):
        page = ROOT / "周末算法备考" / "样例推演.md"
        self.reject(page, "assets/A04.svg", "assets/A07.svg", "A04 的接口或原图")

    def test_all_figures_listed(self):
        page = ROOT / "周末算法备考" / "样例推演.md"
        row = next(line for line in 内容检查.read(page).splitlines() if "assets/C59.svg" in line)
        self.reject(page, row, "", "样例推演目录必须逐题覆盖")

    def test_new_figure_in_wrong_answer(self):
        self.reject(self.folders["C59"] / "题解.md", "(../assets/C59.svg)",
                    "(../assets/C60.svg)", "C59 内嵌图或放大原图")

    def test_experiment_source(self):
        self.reject(self.folders["A03"].parent / "README.md", "[实验源码](接口实验.cpp)",
                    "[实验源码](实验.cpp)", "缺少对应接口实验")

    def test_experiment_index(self):
        page = ROOT / "周末算法备考" / "接口实验.md"
        self.reject(page, "(../P01_string/README.md)", "(../P02_cctype/README.md)",
                    "string 的接口与实验源码不匹配")

    def test_figure_metadata(self):
        page = self.folders["A04"].parent / "assets" / "A04.svg"
        self.reject(page, "A04 · ", "A07 · ", "SVG 题号")
        self.reject(page, 'viewBox="0 0 ', 'viewBox="1 0 ', "SVG 尺寸")
        self.reject(page, "</svg>", "</g>", "SVG 解析失败")

    def test_swapped_links(self):
        folder = self.folders["C23"].name
        self.reject(self.page,
                    f"[题解]({folder}/题解.md) · [C++]({folder}/C23.cpp)",
                    f"[题解]({folder}/C23.cpp) · [C++]({folder}/题解.md)",
                    "C23 的链接文字与文件错配")
        self.reject(self.folders["C23"] / "题目.md",
                    "[查看题解](题解.md) · [参考程序](C23.cpp)",
                    "[查看题解](C23.cpp) · [参考程序](题解.md)",
                    "缺少到 题解.md 的对应链接")

    def test_code_mentioned_only_in_comment(self):
        source = self.folders["A03"] / "A03.cpp"
        self.reject(source, "total[x] += y;", "total[x] = total[x] + y; // total[x] += y;", "源码中未找到")

    def test_problem_origin(self):
        page = self.folders["A04"] / "题目.md"
        self.reject(page, "**原题**", "**参考**", "应有一个原题编号")
        self.reject(page, "**平台要求**", "**提示**", "缺少平台要求")
        self.reject(page, "# A04 · 两数之和", "# A04 · 搭档", "标题与原题名不一致")
        self.reject(page, "leetcode.cn/problems/two-sum/", "leetcode.cn/problemset/",
                    "对应平台的原题页")
        self.reject(page, "力扣 1 · 两数之和", "力扣 2 · 两数之和", "原题编号、题名或链接未同步")

    def test_duplicate_problem(self):
        page = self.folders["A04"] / "题目.md"
        text = 内容检查.read(page)
        seen = {}
        内容检查.check_origin("A04", page, text, seen)
        with self.assertRaisesRegex(ValueError, "原题与 A04 重复"):
            内容检查.check_origin("A04", page, text.replace("two-sum/", "two-sum/?lang=zh"), seen)

    def test_origin_in_answer_and_exam(self):
        self.reject(self.folders["A04"] / "题解.md", "力扣 1 ·", "力扣 2 ·", "题解标题或出处")
        self.reject(ROOT / "周末算法备考/03_模拟/README.md",
                    "力扣 2351", "力扣 2352", "M01 与原题或本地题面不一致")

    def test_platform_number_matches_url(self):
        self.reject(self.folders["A30"] / "题目.md", "CSES 1690", "CSES 1691", "平台编号")
        self.reject(self.folders["C62"] / "题目.md", "5657/G ·", "5657/A ·", "牛客比赛编号")

    def test_question_layout(self):
        self.reject(self.folders["A04"] / "题目.md", "## 题意", "## 练习", "按题意、输入")

    def test_stale_catalogue(self):
        self.reject(ROOT / "周末算法备考/题库.md", "first.emplace(sum, i)",
                    "first[sum] = i", "C23 的难度或关键调用")

    def test_page_hierarchy(self):
        for bad, reason in (("# 讲义\n# 第一章", "重复一级标题"),
                            ("# 讲义\n### 小节", "标题跳级"),
                            ("# 第 1 章\n## 1.5 修改\n### 1.5.9 swap\n### 1.5.9.1 示例",
                             "1.5.9.1 应为 H4")):
            with self.subTest(reason=reason), self.assertRaisesRegex(ValueError, reason):
                内容检查.check_outline(self.page, bad)

    def test_ignore_example_headings(self):
        内容检查.check_outline(self.page, "# 页面\n````md\n# 示例\n```\n#### 示例\n````\n"
                              "~~~cpp\n# include <iostream>\n~~~\n## 正文")

    def test_samples_in_own_section(self):
        self.reject(self.folders["C23"] / "题目.md", "## 样例\n", "", "应归入二级标题“样例”")

    def test_lesson_promoted_to_chapter(self):
        for index in ("题库.md", "04_经典/README.md"):
            with self.subTest(index=index):
                self.reject(ROOT / "周末算法备考" / index, "### [map](", "## [map](", "目录层级不一致")

    def test_chapter_name_mismatch(self):
        self.reject(ROOT / "周末算法备考/01_标准库/04_映射与集合.md", "# 04 映射与集合",
                    "# 03 映射与集合", "第 4 章的编号、章名或正文一级标题不一致")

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

    def test_platform_input_ranges(self):
        # 样例和补测都必须是平台允许的输入，即便越界输入能算出相同的结果。
        for key in ("A33", "C23"):
            cases = read_examples(self.folders[key] / "题目.md") + EXTRA[key]
            for i, (data, _) in enumerate(cases, 1):
                with self.subTest(problem=key, case=i):
                    header, row = data.splitlines()
                    values = list(map(int, row.split()))
                    if key == "A33":
                        n = int(header)
                        self.assertTrue(1 <= n <= 500_000)
                        self.assertTrue(all(1 <= x <= 10**9 for x in values))
                    else:
                        n, target = map(int, header.split())
                        self.assertTrue(1 <= n <= 100_000)
                        self.assertLessEqual(abs(target), 10**9)
                        self.assertTrue(all(abs(x) <= 100 for x in values))
                    self.assertEqual(len(values), n)

    def test_ignore_generated_google_docs_only(self):
        book = ROOT / "周末算法备考"
        lab = book / "00_环境" / "algo-lab"
        generated = lab / "build/gcc-debug/_deps/googletest-src/README.md"
        authored = [lab.parent / "README.md", book / "build/README.md"]
        with patch.object(type(book), "rglob", return_value=[generated, *authored]):
            self.assertEqual(list(内容检查.book_pages(book)), authored)


if __name__ == "__main__":
    unittest.main()
