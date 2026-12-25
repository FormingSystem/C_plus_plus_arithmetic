"""核对随书题库与接口课。由自测.py 的 CHECK 和 ALL 模式调用。"""
import re
import xml.etree.ElementTree as ET
from collections import Counter
from urllib.parse import unquote, urlsplit


def read(path):
    return path.read_text(encoding="utf-8-sig")


def require(ok, path, reason):
    if not ok:
        raise ValueError(f"{path}　{reason}")


def prose_lines(text):
    """保持原行号，跳过围栏里的标题示例和代码。"""
    fence = None
    for number, line in enumerate(text.splitlines(), 1):
        if fence:
            if fence.fullmatch(line):
                fence = None
            continue
        opening = re.match(r"^ {0,3}(`{3,}|~{3,})", line)
        if opening:
            marker = opening[1]
            fence = re.compile(rf" {{0,3}}{marker[0]}{{{len(marker)},}}[ \t]*")
            continue
        yield number, line


def check_outline(path, text):
    """检查教材使用的井号标题及带点编号的深度。"""
    previous = 0
    section = None
    offset = None
    for number, line in prose_lines(text):
        match = re.match(r"^ {0,3}(#{1,6})[ \t]+(.+)", line)
        if not match:
            continue
        level, title = len(match[1]), match[2].strip()
        require(level != 1 or not previous, path, f"第 {number} 行重复一级标题")
        require(level <= previous + 1, path, f"第 {number} 行标题跳级 H{previous} → H{level}")
        previous = level
        if level == 2:
            section = title
        if path.name == "题目.md" and level == 3:
            require(section == "样例", path, f"第 {number} 行的输入输出应归入二级标题“样例”")
        # 单章正文的 1.1 通常为 H2，包含多章的大纲中可为 H3。
        parts = re.match(r"^(\d+(?:\.\d+)+)\s", title)
        if parts:
            depth = parts[1].count(".")
            if offset is None:
                offset = level - depth
            require(level == offset + depth, path,
                    f"第 {number} 行编号 {parts[1]} 应为 H{offset + depth}")
    require(previous, path, "缺少一级标题")


def check_chapters(guide, indexes, lessons):
    """用七章目录的章名和表格第一列，核对各章正文及两份题目索引。"""
    def entries(page, table):
        result = []
        for _, line in prose_lines(read(page)):
            match = re.match(r"^(##|###|\|) \[([^\]]+)\]\(([^)]+)\)", line)
            if not match:
                continue
            marks, name, url = match.groups()
            if marks == "|":
                if not table or not url.endswith("/README.md"):
                    continue
                level = 3
            else:
                level = len(marks)
            result.append((level, name, (page.parent / unquote(url)).resolve()))
        return result

    outline = entries(guide, table=True)
    chapters = [e for e in outline if e[0] == 2]
    require(len(chapters) == 7, guide, "七章目录应包含 7 个二级章标题")
    expected = []
    courses = []
    for i, (_, name, page) in enumerate(chapters, 1):
        require(page.parent == guide.parent and name.startswith(f"{i:02} ") and page.is_file()
                and read(page).splitlines()[:1] == ["# " + name],
                guide, f"第 {i} 章的编号、章名或正文一级标题不一致")
        expected.append((2, name, page))
        chapter_rows = [e for e in entries(page, table=True) if e[0] == 3]
        require(chapter_rows, page, "缺少接口课")
        courses.extend(p.parent for _, _, p in chapter_rows)
        expected.extend(chapter_rows)
    require(outline == expected and Counter(courses) == Counter(lessons.keys()),
            guide, "章节表与接口课的顺序或归属不一致")
    for index in indexes:
        require(entries(index, table=False) == expected, index,
                "目录层级不一致，应按二级章名、三级接口课排列")


def check_links(root, pages):
    count = 0
    for path in pages:
        body = re.sub(r"^```.*?^```[ \t]*$", "", read(path), flags=re.M | re.S)
        body = re.sub(r"`[^`\n]*`", "", body)
        for raw in re.findall(r"\]\(([^)\n]+)\)", body):
            if raw.startswith(("http://", "https://", "#", "mailto:")):
                continue
            target = (path.parent / unquote(raw.split("#")[0])).resolve()
            require(target.is_relative_to(root) and target.exists(), path, f"失效的本地链接 {raw}")
            count += 1
    return count


def check_entries(page, body, key, directory, *, with_source=True):
    """题号、题解、C++ 各有唯一目标。互换链接也必须失败。"""
    expected = {key: "题目.md", "题解": "题解.md"}
    if with_source:
        expected["C++"] = key + ".cpp"
    entries = []
    for label, path in re.findall(r"\[([^\[\]\n]+)\]\(([^)\n]+)\)", body):
        if label.startswith(key + " "):
            label = key
        if label in expected or path.endswith(("/题目.md", "/题解.md", ".cpp")):
            entries.append((label, (page.parent / unquote(path)).resolve()))
    required = [(label, directory / name) for label, name in expected.items()]
    require(Counter(entries) == Counter(required), page, f"{key} 的链接文字与文件错配")


def check_return_links(item, other, source):
    text = read(item)
    require(text.startswith("# " + source.stem + " "), item, "标题题号不一致")
    labels = {
        "题解.md": r"查看题解",
        "题目.md": r"题面|返回题目",
        source.name: r"完整 C\+\+20 程序|参考程序",
        "../README.md": r"[^\[\]\n]*(?:接口与题型|用法与题型|接口课)",
    }
    for dest in (other.name, source.name, "../README.md"):
        pattern = rf"\[(?:{labels[dest]})\]\({re.escape(dest)}\)"
        require(re.search(pattern, text), item, f"缺少到 {dest} 的对应链接")
    return text


# 仅接受原题页。离线检查只验证页面类型和书内一致性，题意与判题条件仍须对照原站。
PROBLEM_PAGES = {
    "力扣": r"leetcode\.cn/problems/[a-z0-9-]+/",
    "牛客": r"(?:www\.nowcoder\.com/practice/[0-9a-f]{32}|ac\.nowcoder\.com/acm/contest/\d+/[A-Za-z0-9]+)",
    "洛谷": r"www\.luogu\.com\.cn/problem/P\d+",
    "CSES": r"cses\.fi/problemset/task/\d+/",
    "AtCoder": r"atcoder\.jp/contests/[\w-]+/tasks/[\w-]+",
    "Kattis": r"open\.kattis\.com/problems/[a-z0-9]+",
    "UVa": r"onlinejudge\.org/external/\d+/\d+\.pdf",
}


def check_origin(key, question, prompt, seen):
    matches = re.findall(r"^\*\*原题\*\*　\[([^ \n]+) (.+?) · (.+?)\]\((https://[^\s)]+)\)$",
                         prompt, re.M)
    require(len(matches) == 1 and prompt.count("**原题**") == 1, question, "应有一个原题编号与链接")
    platform, number, title, url = matches[0]
    require(prompt.startswith(f"# {key} · {title}\n"), question, "标题与原题名不一致")
    require(re.search(r"^\*\*平台要求\*\*　\S", prompt, re.M), question, "缺少平台要求")
    parsed = urlsplit(url)
    target = parsed.netloc + parsed.path
    require(platform in PROBLEM_PAGES and re.fullmatch(PROBLEM_PAGES[platform], target),
            question, "链接必须指向对应平台的原题页")
    # 力扣和牛客练习页的 URL 没有可直接比较的数字编号，其余按原站的路径核对。
    slug = parsed.path.rstrip("/").split("/")[-1]
    if platform in {"CSES", "洛谷", "Kattis", "UVa", "AtCoder"}:
        expected = slug.removesuffix(".pdf")
        if platform == "AtCoder":
            expected = expected.replace("_", " ").upper()
        require(number == expected, question, "平台编号与题目网址不符")
    elif platform == "牛客" and parsed.netloc == "ac.nowcoder.com":
        require(number == parsed.path.removeprefix("/acm/contest/"),
                question, "牛客比赛编号或题号与网址不符")
    require(target not in seen, question, f"原题与 {seen.get(target)} 重复")
    seen[target] = key
    return title, f"[{platform} {number}]({url})", url


def check_figure(key, directory, card, answer):
    """校验读者在接口课与题解中看到的是否为同一幅本题原图。"""
    figure = directory.parent / "assets" / (key + ".svg")
    require(figure.is_file(), figure, f"{key} 缺少样例图")
    for page, text, prefix in ((directory.parent / "README.md", card, ""),
                               (directory / "题解.md", answer, "../")):
        images = re.findall(r"!\[[^\n]+?\]\(([^)\n]+\.svg)\)", text)
        links = re.findall(r"\[放大原图\]\(([^)\n]+)\)", text)
        expected = [f"{prefix}assets/{key}.svg"]
        require(images == links == expected, page, f"{key} 内嵌图或放大原图与题号不一致")
    try:
        svg = ET.fromstring(read(figure))
    except ET.ParseError as error:
        raise ValueError(f"{figure}　SVG 解析失败 {error}") from error
    ns = "{http://www.w3.org/2000/svg}"
    title = svg.findtext(ns + "title", "")
    require(svg.tag == ns + "svg" and title.startswith(key + " · ") and
            svg.findtext(ns + "desc", "").strip(), figure, "SVG 题号、标题或读图说明有误")
    w, h = svg.get("width", ""), svg.get("height", "")
    require(w.isdecimal() and h.isdecimal() and int(w) > 0 and int(h) > 0 and
            svg.get("viewBox") == f"0 0 {w} {h}", figure, "SVG 尺寸与画布不一致")


def check_practice_tables(book, paths, references):
    """各练习入口均应指向相同的本地题面和平台题目。"""
    figures = [p for unit in book.parent.glob("P[0-9][0-9]_*")
               for p in unit.rglob("assets/[ACM][0-9][0-9].svg")]
    illustrated = {p.stem for p in figures}
    for p in figures:
        require(p.stem in paths and p.parent.parent == paths[p.stem].parent,
                p, "推演图应位于对应接口课的 assets 目录")
    for name, group in (("02_专项/README.md", "A"), ("03_模拟/README.md", "M"),
                        ("03_模拟/复盘对照.md", "M"), ("图论.md", None), ("样例推演.md", None)):
        page = book / name
        found = set()
        for line in read(page).splitlines():
            if not line.startswith("|") or "/题目.md)" not in line:
                continue
            entry = re.search(r"\[([ACM]\d+) ([^\]]+)\]\(([^)]+/题目\.md)\)", line)
            require(entry and entry[1] in references, page, "题目行缺少正确的题号和链接")
            key, label, link = entry.groups()
            title, origin = references[key]
            require(key not in found, page, f"{key} 重复收录")
            found.add(key)
            require(label == title and origin in line and
                    (page.parent / unquote(link)).resolve() == paths[key] / "题目.md",
                    page, f"{key} 与原题或本地题面不一致")
            if name == "样例推演.md":
                check_entries(page, line, key, paths[key], with_source=False)
                folder = paths[key].parent
                targets = [(book / unquote(raw)).resolve()
                           for raw in re.findall(r"\]\(([^)]+(?:README\.md|\.svg))\)", line)]
                require(targets == [folder / "README.md", folder / "assets" / (key + ".svg")],
                        page, f"{key} 的接口或原图入口不一致")
        if group:
            require(found == {key for key in paths if key.startswith(group)}, page, "题号范围有误")
        elif name == "样例推演.md":
            require(found == illustrated == set(paths), page, "样例推演目录必须逐题覆盖全部推演图")
        else:
            require(len(found) == 23, page, "图论与树应收录 23 道原题")
    return len(illustrated)


def check_calls(key, row, card, source, indices, level):
    """归纳表、例题、题库和源码应展示同一组表达式。"""
    parts = re.split(r"(?<!\\)\|", row)
    require(len(parts) == 6, key, "归纳表应有四列，单元格内部的竖线要转义")
    expression = re.search(r"`([^`]+)`", parts[3])
    require(expression, key, "缺少核心调用")
    calls = expression[1].replace(r"\|", "|")
    # 适用于书中普通 C++ 表达式。忽略注释与空白，保留标识符边界。
    def tokens(text):
        return " " + " ".join(re.findall(r"\w+|::|->|\+\+|--|[<>!=+\-*/|&]=|<<|>>|\S", text)) + " "

    code = tokens(re.sub(r"//[^\n]*|/\*.*?\*/", " ", read(source), flags=re.S))
    for call in calls.split("、"):
        require(call.strip() and tokens(call) in code, key, f"源码中未找到归纳表所列的 {call}")
    require(f"**调用**　`{calls}`" in card, key, "卡片与归纳表的调用不一致")
    for index, entries in indices.items():
        if key in entries:
            line = entries[key]
            require(line.startswith("| " + level + " · ") and line.endswith(f"`{expression[1]}` |"),
                    index, f"{key} 的难度或关键调用与归纳表不一致")


def book_pages(book):
    # 在原目录按教程生成工程后，build/_deps 内会出现 GoogleTest 自带的文档。
    build = book / "00_环境" / "algo-lab" / "build"
    return (p for p in book.rglob("*.md") if build not in p.parents)


def check_material(root, bank, read_examples):
    """返回每个接口的独立示例，供自测脚本使用相同的编译器、超时和输出限制。"""
    book = root / "周末算法备考"
    catalogue = book / "题库.md"
    classics = book / "04_经典/README.md"
    guide = book / "01_标准库/README.md"
    page_sets = [root / "README.md", *book_pages(book), *(root / "Dynamic_Programming").glob("*.md")]
    lessons = {}
    paths = {}
    for unit in root.glob("P[0-9][0-9]_*"):
        if not unit.is_dir():
            continue
        for page in unit.rglob("*.md"):
            page_sets.append(page)
            if page.name == "README.md" and "## 接口起步" in read(page):
                lessons[page.parent] = read(page)
        for folder in unit.rglob("*_*"):
            if not folder.is_dir() or not re.match(r"^[ACM]\d+_", folder.name):
                continue
            key = folder.name.partition("_")[0]
            require(key not in paths, folder, f"{key} 题号重复")
            paths[key] = folder

    expected = {f"{c}{i:02d}" for c, last in (("C", 64), ("A", 36), ("M", 12))
                for i in range(1, last + 1)}
    for source, keys in (("题目目录", set(paths)), ("补测表", set(bank))):
        require(keys == expected, source, f"题号与目录约定不符 {sorted(keys ^ expected)}")
    require(len(lessons) == 23 and set(lessons) == {p.parent for p in paths.values()},
            guide, "23 节接口课与题目归属不一致")
    for page in page_sets:
        check_outline(page, read(page))
    check_chapters(guide, (catalogue, classics), lessons)
    lab_index = book / "接口实验.md"
    lab_rows = [line for line in read(lab_index).splitlines() if line.startswith("| [")]
    require(len(lab_rows) == len(lessons), lab_index, "接口实验目录应逐节列出实验")
    indices = {}
    for index, keys in ((catalogue, expected), (classics, {k for k in expected if k[0] == "C"})):
        content = read(index)
        rows = [line for line in content.splitlines() if line.startswith("|") and "/题目.md)" in line]
        require(len(rows) == len(keys), index, "题库行数与已收录题数不一致")
        indices[index] = {}
        for key in sorted(keys):
            hits = [line for line in rows if f"[{key} " in line]
            require(len(hits) == 1, index, f"{key} 入口缺漏或重复")
            check_entries(index, hits[0], key, paths[key])
            indices[index][key] = hits[0]

    examples = []
    origins = {}
    references = {}
    for folder, doc in sorted(lessons.items()):
        page = folder / "README.md"
        require((folder / "接口实验.cpp").is_file() and "[实验源码](接口实验.cpp)" in doc,
                page, "缺少对应接口实验或源码链接")
        lab = (folder / "接口实验.cpp").relative_to(root).as_posix()
        rows = [line for line in lab_rows if f"](../{lab})" in line]
        require(len(rows) == 1 and f"](../{page.relative_to(root).as_posix()})" in rows[0],
                lab_index, f"{folder.name} 的接口与实验源码不匹配")
        for index in (guide, root / "README.md"):
            require(page.relative_to(root).as_posix() in read(index), index, f"未关联 {folder.name}")
        heads = re.findall(r"^## (接口起步|题型归纳|基础例题|进阶例题|综合例题)\b", doc, re.M)
        require(heads == ["接口起步", "题型归纳", "基础例题", "进阶例题", "综合例题"],
                page, "缺少起步、归纳、基础、进阶或综合例题，或顺序错误")
        sample = re.search(r"## 接口起步\n(.*?)```cpp\n(.*?)\n```\s+\*\*程序输出\*\*　`([^`]+)`",
                           doc, re.S)
        require(sample, page, "起步程序缺少完整代码或预期输出")
        data = re.search(r"输入 `([^`]+)`", sample[1])
        examples.append((page, sample[2] + "\n", data[1] if data else "", sample[3]))
        summary = doc.split("## 题型归纳", 1)[1].split("## 基础例题", 1)[0]
        rows = [line for line in summary.splitlines() if re.match(r"^\| (基础|进阶|综合) \|", line)]
        by_id = {k: p for k, p in paths.items() if p.parent == folder}
        require(len(rows) == len(by_id), page, "归纳表必须逐题覆盖本节例题")
        listed = re.findall(r"^### ([ACM]\d+)　", doc, re.M)
        require(Counter(listed) == Counter(by_id.keys()), page, "例题与本目录题号不一致")
        checked = set()
        for level in ("基础", "进阶", "综合"):
            block = doc.split(f"## {level}例题", 1)[1].split("\n## ", 1)[0]
            cards = re.findall(r"^### ([ACM]\d+)　", block, re.M)
            require(cards, page, f"{level}缺少例题")
            for key in cards:
                directory = by_id[key]
                question, solution = directory / "题目.md", directory / "题解.md"
                source = directory / (key + ".cpp")
                for item in (question, solution, source):
                    require(item.is_file(), item, "所需文件不存在")
                prompt = check_return_links(question, solution, source).split("### 输入 1", 1)[0]
                require("## 输入" in prompt and "输出" in prompt, question, "缺少输入输出说明")
                title, origin, url = check_origin(key, question, prompt, origins)
                references[key] = (title, origin)
                require(re.findall(r"^## (.+)$", prompt, re.M) == ["题意", "输入", "输出", "样例"],
                        question, "请按题意、输入、输出、样例组织题面")
                for index, rows_by_id in indices.items():
                    if key in rows_by_id:
                        indexed = rows_by_id[key]
                        require(origin in indexed and f"[{key} {title}]" in indexed,
                                index, f"{key} 的原题编号、题名或链接未同步")
                answer = check_return_links(solution, question, source)
                original = next(line for line in prompt.splitlines() if line.startswith("**原题**"))
                require(original in answer.splitlines() and title in answer.splitlines()[0],
                        solution, "题解标题或出处与原题不一致")
                require("O(" in answer, solution, "请说明复杂度")
                require(re.search(r"反例|复验|变式|自测|易错|如果|换成|条件|错误|若", answer),
                        solution, "请补充边界、反例或变式")
                require(re.search(r"样例|手推|过程|示例|例如|[0-9] .* [0-9]", answer),
                        solution, "请给出具体的推演")
                require(len(bank[key]) >= 1, key, "缺少补测")
                prefix = directory.name + "/"
                row = [line for line in rows
                       if line.startswith("| " + level + " |") and f"]({prefix}题目.md)" in line]
                require(len(row) == 1 and f"]({prefix}题解.md)" in row[0] and "`" in row[0],
                        page, f"{key} 的难度、关键调用或答案入口不一致")
                check_entries(page, row[0], key, directory, with_source=False)
                card = block.split("### " + key + "　", 1)[1].split("\n### ", 1)[0]
                check_entries(page, card, key, directory)
                require(card.startswith(title + "\n") and f"]({url})" in card, page,
                        f"{key} 的例题标题或原题链接与题面不一致")
                check_calls(key, row[0], card, source, indices, level)
                check_figure(key, directory, card, answer)
                samples = re.findall(r"```text\n(.*?)\n```", card, re.S)
                require(samples == list(read_examples(question)[0]), page, f"{key} 首组样例与题面不符")
                checked.add(key)
        require(checked == set(by_id), page, f"例题未在所属难度下检查 {sorted(set(by_id) - checked)}")
    figure_count = check_practice_tables(book, paths, references)
    links = check_links(root, page_sets)
    print(f"教材检查通过　{len(lessons)} 节接口课，{len(paths)} 道题，{len(origins)} 个独立原题入口，"
          f"{figure_count} 幅样例图，{links} 处本地链接")
    return examples
