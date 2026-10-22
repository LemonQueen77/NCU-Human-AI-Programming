<div align="center">

<img src="assets/ncu-logo.svg" alt="南昌大学 Nanchang University" width="118" height="118">

# 南昌大学 · 个人课程作品集主仓库

### Human–Machine Collaboration Experiment · Main Portfolio Repository

<br>

<img src="https://img.shields.io/badge/%E5%AD%A6%E6%A0%A1-%E5%8D%97%E6%98%8C%E5%A4%A7%E5%AD%A6-B5121B?style=for-the-badge" alt="Nanchang University">
<img src="https://img.shields.io/badge/%E8%AF%BE%E7%A8%8B-%E4%BA%BA%E6%9C%BA%E5%8D%8F%E5%90%8C%E5%AE%9E%E9%AA%8C-4A90D9?style=for-the-badge" alt="Course">
<img src="https://img.shields.io/badge/%E5%AD%A6%E5%8F%B7-6108126026-8C1515?style=for-the-badge" alt="Student ID">
<img src="https://img.shields.io/badge/%E5%A7%93%E5%90%8D-%E5%BE%90%E4%BB%A3%E7%A5%BA-2F6F3E?style=for-the-badge" alt="Name">
<img src="https://img.shields.io/badge/%E4%B8%93%E4%B8%9A-%E8%87%AA%E5%8A%A8%E5%8C%96-00599C?style=for-the-badge" alt="Major">
<img src="https://img.shields.io/badge/%E5%AD%A6%E6%9C%9F-16%20%E5%91%A8-6A5ACD?style=for-the-badge" alt="16 Weeks">

<br>

**格物致新 · 厚德泽人**

</div>

---

## 👤 学生信息

| 项目 | 内容 | 项目 | 内容 |
| :--- | :--- | :--- | :--- |
| **学校** | 南昌大学（Nanchang University） | **专业** | 自动化 |
| **学号** | 6108126026 | **姓名** | 徐代祺 |
| **课程** | 人机协同实验 | **学期** | 全学期 16 周 |
| **仓库定位** | 个人课程作品集主仓库 | **可见性** | Public（公开） |

---

## 🎯 这个仓库是干什么的？

一句话：**这是我的"学期作品总档案馆"**。

每上完一次课，我就把这次课的代码、截图、实验报告按"第几周"存进对应的文件夹里；
期末不用再翻 U 盘找文件，老师或者面试官打开这个网页，一眼就能看到我整个学期的学习轨迹。

- 📦 **主仓库（Main Repository）**：只放目录、说明文档和索引，具体内容按周拆分存放
- 🗂️ **按周归档**：`Week01` ~ `Week16` 对应第 1 讲 ~ 第 16 讲
- 🔄 **持续更新**：每周完成实验后提交一次（commit），留下清晰的成长时间线

---

## 🗂️ 全学期 16 周实验目录树

```text
人机协同实验/                                  ← 本仓库根目录
│
├── README.md                                  ← 仓库说明书（你正在看的这份）
├── .gitignore                                 ← 忽略清单：告诉 Git 哪些文件不要上传
├── LICENSE                                    ← 开源许可协议（MIT）
├── assets/                                    ← 图片、图标等素材
│   └── ncu-logo.svg                           ← 南昌大学校徽标识
│
├── tools/                                     ← 一键推送工具（自己写的脚本）
│   ├── 推送到GitHub.bat                       ← 双击它：自动建公开仓库并推送
│   └── push-portfolio.ps1                     ← 背后的干活的脚本
│
├── Week01/                                    ← 第 1 讲 · 个人简介网页制作（HTML）
│   ├── README.md
│   ├── self-introduction.html
│   └── 徐代祺个人自我介绍.html
│
├── Week02/                                    ← 第 2 讲 · 网页互动小作品（HTML 单页应用）
│   ├── README.md
│   └── hellokitty-adventure.html              ← Hello Kitty 森林大冒险
│
├── Week03/                                    ← 第 3 讲
│   └── README.md
├── Week04/                                    ← 第 4 讲
│   └── README.md
│
├── Week05/                                    ← 第 5 讲 · 数据与逻辑分离 · 地点与地图
│   ├── README.md
│   ├── 第五讲.cpp                             ← 数据只存内容，逻辑只做处理
│   ├── 第五讲任务二.cpp                       ← 结构体 struct + map 字典的世界地图
│   ├── world_map.cpp
│   ├── data_logic_separation.cpp
│   ├── location_demo.cpp
│   ├── daim.c
│   └── five.cpp
│
├── Week06/                                    ← 第 6 讲 · 布尔表达式与条件判断
│   ├── README.md
│   ├── 第六讲.cpp
│   ├── 第六讲1.cpp
│   └── 第六讲2.cpp
│
├── Week07/                                    ← 第 7 讲
│   └── README.md
├── Week08/                                    ← 第 8 讲
│   └── README.md
├── Week09/                                    ← 第 9 讲
│   └── README.md
├── Week10/                                    ← 第 10 讲
│   └── README.md
├── Week11/                                    ← 第 11 讲
│   └── README.md
├── Week12/                                    ← 第 12 讲
│   └── README.md
├── Week13/                                    ← 第 13 讲
│   └── README.md
├── Week14/                                    ← 第 14 讲
│   └── README.md
├── Week15/                                    ← 第 15 讲
│   └── README.md
├── Week16/                                    ← 第 16 讲
│   └── README.md
│
└── 物理实验                                   ← 配套物理实验材料
    └── （实验数据 / 报告待补充）
```

> 说明：`.exe` 编译产物被 `.gitignore` 排除，不会出现在仓库里（本地照常保留，可正常运行）。

---

## 📋 每周实验索引

| 周次 | 主题 | 主要内容 | 状态 |
| :---: | :--- | :--- | :---: |
| 01 | 个人简介网页制作 | `self-introduction.html` | ✅ |
| 02 | 网页互动小作品 | `hellokitty-adventure.html` | ✅ |
| 03 | 待补充 | — | ⬜ |
| 04 | 待补充 | — | ⬜ |
| 05 | 数据与逻辑分离 · 地点与地图 | `第五讲.cpp`、`world_map.cpp` 等 7 个源码 | ✅ |
| 06 | 布尔表达式与条件判断 | `第六讲.cpp`、`第六讲1.cpp`、`第六讲2.cpp` | ✅ |
| 07 | 待补充 | — | ⬜ |
| 08 | 待补充 | — | ⬜ |
| 09 | 待补充 | — | ⬜ |
| 10 | 待补充 | — | ⬜ |
| 11 | 待补充 | — | ⬜ |
| 12 | 待补充 | — | ⬜ |
| 13 | 待补充 | — | ⬜ |
| 14 | 待补充 | — | ⬜ |
| 15 | 待补充 | — | ⬜ |
| 16 | 待补充 | — | ⬜ |

✅ 已完成　⬜ 待完成

---

## 🧭 目录与提交约定

| 约定 | 规则 |
| :--- | :--- |
| **目录命名** | 统一使用 `WeekNN`（两位数字，如 `Week05`），与第 N 讲一一对应 |
| **代码命名** | 沿用课堂文件名（如 `第五讲.cpp`）；个人练习用 `<主题>_<序号>.cpp` |
| **报告存放** | 实验报告（PDF / 图片）放在对应周的 `report/` 子目录中 |
| **大文件** | 视频、压缩包等 >10 MB 的素材用 Git LFS 或外链，不直接入库 |
| **提交粒度** | 每完成一次实验提交一次，信息写成"做了什么 + 为什么这么做" |
| **分支** | `main` 存放稳定版；实验性尝试开 `dev/xxx` 分支 |

### 提交信息示例

```text
feat(week05): 用 struct + map 实现可扩展的地点与出口字典

- 地点信息（描述 + 出口）用结构体封装，逻辑与数据分离
- 用 map<string, string> 表示"方向 -> 地点ID"，便于后续扩展
- 编译运行验证通过，输出与预期一致
```

---

## 🚀 如何使用这个仓库

### 方式一：一键推送（零基础推荐）

桌面上有现成的 `推送到GitHub.bat`，**双击它就行**：

1. 自动检查 GitHub 命令行工具 → 自动打开浏览器让你登录（粘贴一次性代码）
2. 问你 GitHub 账号的邮箱（可跳过，用于让提交记录显示你的头像）
3. 自动创建**公开仓库**并推送，最后直接打印公开网址

仓库内也存了一份：`tools/推送到GitHub.bat`，效果相同。

### 方式二：手动命令

```bash
# 1) 克隆到本地
git clone <仓库地址>

# 2) 进入目录
cd 人机协同实验

# 3) 把本周实验成果放进对应周次目录，例如
cp 第五讲.cpp Week05/

# 4) 提交并推送
git add .
git commit -m "feat(week05): 补充第五讲实验代码"
git push
```

---

## 🧰 技术栈

- **C / C++** — 课堂主体内容（结构体、字典 `map`、布尔表达式、数据与逻辑分离）
- **HTML / CSS / JavaScript** — 网页与交互小作品
- **Git & GitHub** — 版本管理与作品集托管
- **Markdown** — 文档与实验报告

---

## 📄 许可协议

本仓库内容采用 [MIT License](LICENSE) 开源协议发布。
© 2026 南昌大学 自动化专业 · 徐代祺（6108126026）

---

<div align="center">

<sub>本仓库由 GitHub 自动初始化并推送 · 南昌大学自动化学院 · 徐代祺</sub>

</div>
