# 寒假前题单（2026-11-27 → 2027-01-10）

> 目标：15 个考点单元全部通关，**不碰真题**。
> 节奏：一天 1–2 道，一周 6–10 道；通关优先于数量，12 道是上限不是 KPI。
> 标记：[学] 学习题，可看题解；[验] 限时验证，30 分钟、不看题解、一次 AC；[迁] 迁移题，提高−/提高、换个包装。
> 用法：做完把 [ ] 改成 [x]。验证题两次没过，停下看教材，别硬赶下一个单元。
> 原 1301 条导出清单已由 git 保留；提交本次改动后，可用 `git show HEAD~1:题目.txt` 找回。
> 规则：做前已AC：🔧 ；一次AC：🚅 ；两次AC：🚄 ;多次AC：🚝 ；查看标签后AC：🚃 ；查看题解/使用AI工具后AC：🚂 。

---

## W0 · ① 排序 / 自定义比较（11/27–11/30，2 题 + 1 选做）
- [ 🚂 ] [P1012](https://www.luogu.com.cn/problem/P1012) 拼数 [学]
- [ 🚄 ] [P1093](https://www.luogu.com.cn/problem/P1093) 奖学金 [验]
- [ 🚅 ] [P1104](https://www.luogu.com.cn/problem/P1104) 生日 [迁]（选做）

## W1 · ② 二分查找 / 二分答案（12/01–12/06，3 题）
- [ 🚅 ] [P2249](https://www.luogu.com.cn/problem/P2249) 查找 [学]
- [ 🚂 ] [P1873](https://www.luogu.com.cn/problem/P1873) 砍树 [验]
- [ 🚂 ] [P1182](https://www.luogu.com.cn/problem/P1182) 数列分段 Section II [迁]

## W1 · cacc 找感觉（12/03–12/05，3 题，可选）
> 12/06 比赛，裸考找感觉。三题各 30 分钟，不深究、不追分。
- [ 🚄 ] [P1042](https://www.luogu.com.cn/problem/P1042) 乒乓球 [模拟]
- [ 🚄 ] [P1308](https://www.luogu.com.cn/problem/P1308) 统计单词数 [字符串]
- [ 🚂 ] [P1605](https://www.luogu.com.cn/problem/P1605) 迷宫 [DFS]

## W2 · ③ 双指针 / 滑动窗口（12/07–12/09，2 题）
- [ 🚂 ] [P1638](https://www.luogu.com.cn/problem/P1638) 逛画展 [学]
- [ 🚅 ] [P1147](https://www.luogu.com.cn/problem/P1147) 连续正整数和 [验]

## W2 · ④ 前缀和 / 差分（12/10–12/11，3 题）
- [ ] [P3131](https://www.luogu.com.cn/problem/P3131) Subsequences Summing to Sevens S [学]
- [ ] [P2367](https://www.luogu.com.cn/problem/P2367) 语文成绩 [验]
- [ ] [P2004](https://www.luogu.com.cn/problem/P2004) 领地选择 [迁]

## W2 · ⑤ 枚举 / 全排列（12/12–12/13，2 题）
- [ 🔧 ] [P1706](https://www.luogu.com.cn/problem/P1706) 全排列问题 [学]
- [ 🚄 ] [P1036](https://www.luogu.com.cn/problem/P1036) 选数 [验]

## W3 · ⑥ DFS / BFS（12/14–12/16，3 题）
- [ 🚄 ] [P1162](https://www.luogu.com.cn/problem/P1162) 填涂颜色 [学]
- [ ] [P1443](https://www.luogu.com.cn/problem/P1443) 马的遍历 [验]
- [ 🚅 ] [P1596](https://www.luogu.com.cn/problem/P1596) Lake Counting S [迁]

## W3 · 补 DFS 
| 状态 | 题目 | 类型 | 关键点 |
| :--- | :--- | :--- | :--- |
|🚂| [P1605 迷宫](https://www.luogu.com.cn/problem/P1605) | 网格路径计数 | 回溯、终点判断 |
|🚅| [P1596 Lake Counting](https://www.luogu.com.cn/problem/P1596) | 连通块（八方向） | 不撤销 |
|🚅| [P1451 求细胞数量](https://www.luogu.com.cn/problem/P1451) | 连通块 | 四方向 |
|🚄| [P1162 填涂颜色](https://www.luogu.com.cn/problem/P1162) | 连通块 / 染色 | 从边界外灌水 |
|🚂| [P1706 全排列问题](https://www.luogu.com.cn/problem/P1706) | 全排列 | 字典序、`used` |
|🚄| [P1157 组合的输出](https://www.luogu.com.cn/problem/P1157) | 组合 | `start` 参数 |
|  | [P1036 选数](https://www.luogu.com.cn/problem/P1036) | 子集 / 组合 | 素数判断 |
|  | [P1219 八皇后](https://www.luogu.com.cn/problem/P1219) | 逐行回溯 | 三条线标记 |
|  | [P1784 数独](https://www.luogu.com.cn/problem/P1784) | 约束回溯 | 行/列/宫标记 |
|  | [P1434 滑雪](https://www.luogu.com.cn/problem/P1434) | 记忆化搜索 | `memo` |
|  | [P1120 小木棍](https://www.luogu.com.cn/problem/P1120) | 剪枝 | 四类剪枝 |
|  | [P1763 埃及分数](https://www.luogu.com.cn/problem/P1763) | 迭代加深 / IDA* | 了解即可 |

## W3 · ⑦ 贪心（12/17–12/18，2 题）
- [ ] [P1803](https://www.luogu.com.cn/problem/P1803) 凌乱的yyy / 线段覆盖 [学]
- [ ] [P1094](https://www.luogu.com.cn/problem/P1094) 纪念品分组 [验]

## W3 · ⑫ 数学基础（12/19–12/20，3 题）
- [ ] [P1226](https://www.luogu.com.cn/problem/P1226) 快速幂 [学]
- [ ] [P3383](https://www.luogu.com.cn/problem/P3383) 线性筛素数 [验]
- [ ] [P2822](https://www.luogu.com.cn/problem/P2822) 组合数问题 [迁]

## W4 · ⑧ 线性 DP / 背包（12/21–12/24，4 题，含 1 选做）
- [ ] [P1048](https://www.luogu.com.cn/problem/P1048) 采药 [学]
- [ ] [P1216](https://www.luogu.com.cn/problem/P1216) 数字三角形 [验]
- [ ] [P1115](https://www.luogu.com.cn/problem/P1115) 最大子段和 [迁]
- [ ] [P1507](https://www.luogu.com.cn/problem/P1507) NASA的食物计划 [补]（选做，二维背包）

## W4 · ⑨ 区间 DP / LIS（12/25–12/27，3 题）
- [ ] [P1020](https://www.luogu.com.cn/problem/P1020) 导弹拦截 [学]
- [ ] [B3637](https://www.luogu.com.cn/problem/B3637) 最长上升子序列 [验]
- [ ] [P1775](https://www.luogu.com.cn/problem/P1775) 石子合并（弱化版）[迁]

## W5 · ⑩ 位运算 / 状压 DP（12/28–12/30，3 题）
- [ ] [P1433](https://www.luogu.com.cn/problem/P1433) 吃奶酪 [学]
- [ ] [P2622](https://www.luogu.com.cn/problem/P2622) 关灯问题 II [验]
- [ ] [P1896](https://www.luogu.com.cn/problem/P1896) 互不侵犯 [迁]

## W5 · ⑪ 图论基础（12/31–01/03，4 题，含 1 补）
- [ ] [P5318](https://www.luogu.com.cn/problem/P5318) 查找文献 [学]
- [ ] [P3371](https://www.luogu.com.cn/problem/P3371) 单源最短路径（弱化版）[验]
- [ ] [P3367](https://www.luogu.com.cn/problem/P3367) 并查集 [迁]
- [ ] [P1113](https://www.luogu.com.cn/problem/P1113) 杂务 [补]（拓扑）

## W6 · ⑬ 组合计数 / 期望（01/04–01/06，3 题）
- [ ] [P1044](https://www.luogu.com.cn/problem/P1044) 栈 [学]（卡特兰）
- [ ] [P1287](https://www.luogu.com.cn/problem/P1287) 盒子与球 [验]
- [ ] [P4316](https://www.luogu.com.cn/problem/P4316) 绿豆蛙的归宿 [迁]（期望）

## W6 · ⑭ 字符串（01/07–01/08，3 题）
- [ ] [P3370](https://www.luogu.com.cn/problem/P3370) 字符串哈希 [学]
- [ ] [P3375](https://www.luogu.com.cn/problem/P3375) KMP [验]
- [ ] [P2580](https://www.luogu.com.cn/problem/P2580) 于是他错误的点名开始了 [迁]（字典树）

## W6 · ⑮ 数据结构（01/09–01/10，4 题，含 1 补）
- [ ] [P3378](https://www.luogu.com.cn/problem/P3378) 堆 [学]
- [ ] [P5788](https://www.luogu.com.cn/problem/P5788) 单调栈 [验]
- [ ] [P1886](https://www.luogu.com.cn/problem/P1886) 滑动窗口 [迁]
- [ ] [P3374](https://www.luogu.com.cn/problem/P3374) 树状数组 1 [补]

---

## 机动 / 补题（哪个单元没通关，从这里补；也可替换选做题）
- [ ] [P2615](https://www.luogu.com.cn/problem/P2615) 神奇的幻方 [模拟]
- [ ] [P2670](https://www.luogu.com.cn/problem/P2670) 扫雷游戏 [模拟/网格]
- [ ] [P1098](https://www.luogu.com.cn/problem/P1098) 字符串的展开 [大模拟]
- [ ] [P1067](https://www.luogu.com.cn/problem/P1067) 多项式输出 [大模拟]

---

## 寒假前不做（避免提前消耗）
- 真题套卷（2019–2026 研究生组 / A 组）
- 4 小时全真模拟
- 线段树、树形 DP、数位 DP 等国赛专题（寒假再上）

---

## 通关记录（验证题一次 AC 才算过）

| 单元 | 通关日期 | 验证题 | 备注 |
| :--- | :--- | :--- | :--- |
| ① 排序 | 2026-11-28 | 验证题二次AC；迁移题一次AC | 验证题排序重载未考虑全面 |
| ② 二分 | | | |
| ③ 双指针 | 2026-12-07 | 验证题一次AC | 并未涉及到所有双指针，验证题为双指针+前缀和；未涉及到单调队列 |
| ④ 前缀和差分 | | | |
| ⑤ 枚举 | 2026-12-07 | 验证题二次AC | 简单题 |
| ⑥ DFS/BFS | | | |
| ⑦ 贪心 | | | |
| ⑧ 线性 DP | | | |
| ⑨ 区间 DP/LIS | | | |
| ⑩ 状压 | | | |
| ⑪ 图论 | | | |
| ⑫ 数学 | | | |
| ⑬ 组合/期望 | | | |
| ⑭ 字符串 | | | |
| ⑮ 数据结构 | | | |
