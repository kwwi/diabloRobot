# 非凸量化交易面试：算法题与 C 实现

这份材料面向量化交易 / 量化开发面试。每题都从最直接的暴力做法出发，逐步推到更优解，并给出可编译、可自测的 C 程序。

非凸科技的公开面经里，算法相关题目包括：最长公共子序列、1000 瓶药水找毒药、多线程计算股票因子，以及 Coding 在线测试中的中等难度算法。量化开发岗还会碰到订单簿、行情队列、滑动窗口因子、无锁队列和缓存友好的数值计算。本仓库按这些方向组织题目，同时覆盖量化公司常见的 LeetCode 风格题。

## 怎么用

```bash
cd quant-interview
make test
```

`make test` 会编译全部程序并运行自测。单个题目：

```bash
make bin/01_order_book
./bin/01_order_book
```

讲解在 `docs/`，代码在 `src/`。每篇讲解开头都有「先看懂题目」：先用日常语言说明这是现实中的哪件事、题目里的专业词是什么意思，并给一个带数字的小例子。读懂这一节之后，再看后面的暴力解和逐步优化。建议先自己写暴力解，再对照讲解，最后看 C 实现。

## 题目索引

### 订单簿与撮合

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 01 | 限价订单簿撮合 | 价格时间优先、哈希撤单 | [docs/01_order_book.md](docs/01_order_book.md) | [src/01_order_book.c](src/01_order_book.c) |
| 02 | 集合竞价出清价 | 前缀买量 / 后缀卖量 | [docs/02_auction_clearing.md](docs/02_auction_clearing.md) | [src/02_auction_clearing.c](src/02_auction_clearing.c) |
| 03 | VWAP | 前缀和 | [docs/03_vwap.md](docs/03_vwap.md) | [src/03_vwap.c](src/03_vwap.c) |

### 时间序列与滑动窗口

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 04 | 简单移动平均 SMA | 滑动窗口加减 | [docs/04_sma.md](docs/04_sma.md) | [src/04_sma.c](src/04_sma.c) |
| 05 | 指数移动平均 EMA | 递推 | [docs/05_ema.md](docs/05_ema.md) | [src/05_ema.c](src/05_ema.c) |
| 06 | 滑动窗口最大值 | 单调队列 | [docs/06_sliding_window_max.md](docs/06_sliding_window_max.md) | [src/06_sliding_window_max.c](src/06_sliding_window_max.c) |
| 07 | 数据流中位数 | 对顶堆 | [docs/07_stream_median.md](docs/07_stream_median.md) | [src/07_stream_median.c](src/07_stream_median.c) |
| 08 | 最大回撤 | 扫描维护峰值 | [docs/08_max_drawdown.md](docs/08_max_drawdown.md) | [src/08_max_drawdown.c](src/08_max_drawdown.c) |
| 09 | 滚动相关系数 | 滑动维护五个累加量 | [docs/09_rolling_corr.md](docs/09_rolling_corr.md) | [src/09_rolling_corr.c](src/09_rolling_corr.c) |
| 47 | 夏普比率 | 均值与样本标准差 | [docs/47_sharpe.md](docs/47_sharpe.md) | [src/47_sharpe.c](src/47_sharpe.c) |

### 交易约束下的动态规划

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 10 | 买卖股票 I | 维护历史最低价 | [docs/10_stock_one.md](docs/10_stock_one.md) | [src/10_stock_one.c](src/10_stock_one.c) |
| 11 | 买卖股票 II | 状态机 / 贪心 | [docs/11_stock_unlimited.md](docs/11_stock_unlimited.md) | [src/11_stock_unlimited.c](src/11_stock_unlimited.c) |
| 12 | 最多 k 笔交易 | DP | [docs/12_stock_k.md](docs/12_stock_k.md) | [src/12_stock_k.c](src/12_stock_k.c) |
| 13 | 含冷冻期 | 三状态 DP | [docs/13_stock_cooldown.md](docs/13_stock_cooldown.md) | [src/13_stock_cooldown.c](src/13_stock_cooldown.c) |
| 14 | 含手续费 | 两状态 DP | [docs/14_stock_fee.md](docs/14_stock_fee.md) | [src/14_stock_fee.c](src/14_stock_fee.c) |
| 19 | 最长公共子序列 | 二维 DP | [docs/19_lcs.md](docs/19_lcs.md) | [src/19_lcs.c](src/19_lcs.c) |
| 20 | 最长递增子序列 | O(n²) DP 与耐心排序 | [docs/20_lis.md](docs/20_lis.md) | [src/20_lis.c](src/20_lis.c) |
| 21 | 0-1 背包 | 倒序滚动数组 | [docs/21_knapsack.md](docs/21_knapsack.md) | [src/21_knapsack.c](src/21_knapsack.c) |
| 22 | 零钱兑换 | 完全背包 | [docs/22_coin_change.md](docs/22_coin_change.md) | [src/22_coin_change.c](src/22_coin_change.c) |
| 23 | 最大子数组和 | Kadane | [docs/23_max_subarray.md](docs/23_max_subarray.md) | [src/23_max_subarray.c](src/23_max_subarray.c) |
| 24 | 编辑距离 | 二维 DP | [docs/24_edit_distance.md](docs/24_edit_distance.md) | [src/24_edit_distance.c](src/24_edit_distance.c) |

### 堆、排序与选择

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 15 | 第 K 大元素 | 堆 / 快速选择 | [docs/15_kth_largest.md](docs/15_kth_largest.md) | [src/15_kth_largest.c](src/15_kth_largest.c) |
| 16 | 前 K 个高频元素 | 计数 + 小根堆 | [docs/16_top_k_frequent.md](docs/16_top_k_frequent.md) | [src/16_top_k_frequent.c](src/16_top_k_frequent.c) |
| 17 | 合并 K 路有序行情 | K 路归并堆 | [docs/17_merge_k_streams.md](docs/17_merge_k_streams.md) | [src/17_merge_k_streams.c](src/17_merge_k_streams.c) |
| 18 | 股票跨度 / 下一个更大 | 单调栈 | [docs/18_stock_span.md](docs/18_stock_span.md) | [src/18_stock_span.c](src/18_stock_span.c) |

### 概率、抽样与逻辑

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 25 | 1000 瓶药水找毒药 | 二进制编码 | [docs/25_poison_bottles.md](docs/25_poison_bottles.md) | [src/25_poison_bottles.c](src/25_poison_bottles.c) |
| 26 | 蓄水池抽样 | 流式等概率抽样 | [docs/26_reservoir_sampling.md](docs/26_reservoir_sampling.md) | [src/26_reservoir_sampling.c](src/26_reservoir_sampling.c) |
| 27 | 带权随机抽样 | 前缀和 + 二分 | [docs/27_weighted_random.md](docs/27_weighted_random.md) | [src/27_weighted_random.c](src/27_weighted_random.c) |
| 28 | Fisher-Yates 洗牌 | 均匀随机排列 | [docs/28_fisher_yates.md](docs/28_fisher_yates.md) | [src/28_fisher_yates.c](src/28_fisher_yates.c) |
| 29 | 蒙特卡洛估计 | 样本均值 | [docs/29_monte_carlo.md](docs/29_monte_carlo.md) | [src/29_monte_carlo.c](src/29_monte_carlo.c) |

### 数值方法

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 30 | 牛顿法开方 | 二次收敛 | [docs/30_newton_sqrt.md](docs/30_newton_sqrt.md) | [src/30_newton_sqrt.c](src/30_newton_sqrt.c) |
| 31 | 快速幂 | 二进制分解 | [docs/31_fast_pow.md](docs/31_fast_pow.md) | [src/31_fast_pow.c](src/31_fast_pow.c) |
| 32 | 整数平方根 | 二分答案 | [docs/32_binary_sqrt.md](docs/32_binary_sqrt.md) | [src/32_binary_sqrt.c](src/32_binary_sqrt.c) |
| 33 | 一元最小二乘 | 正规方程 | [docs/33_ols.md](docs/33_ols.md) | [src/33_ols.c](src/33_ols.c) |
| 34 | 高斯消元 | 部分主元 | [docs/34_gaussian.md](docs/34_gaussian.md) | [src/34_gaussian.c](src/34_gaussian.c) |
| 46 | 分块矩阵乘法 | 循环顺序与 cache | [docs/46_blocked_matmul.md](docs/46_blocked_matmul.md) | [src/46_blocked_matmul.c](src/46_blocked_matmul.c) |

### 量化公司常考的经典题

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 35 | 两数之和 | 哈希表 | [docs/35_two_sum.md](docs/35_two_sum.md) | [src/35_two_sum.c](src/35_two_sum.c) |
| 36 | 三数之和 | 排序 + 双指针 | [docs/36_three_sum.md](docs/36_three_sum.md) | [src/36_three_sum.c](src/36_three_sum.c) |
| 37 | 无重复最长子串 | 滑动窗口 | [docs/37_longest_unique.md](docs/37_longest_unique.md) | [src/37_longest_unique.c](src/37_longest_unique.c) |
| 38 | LRU 缓存 | 哈希 + 双向链表 | [docs/38_lru.md](docs/38_lru.md) | [src/38_lru.c](src/38_lru.c) |
| 39 | 接雨水 | 预处理 / 双指针 | [docs/39_trapping_rain.md](docs/39_trapping_rain.md) | [src/39_trapping_rain.c](src/39_trapping_rain.c) |
| 40 | 合并区间 | 排序扫描 | [docs/40_merge_intervals.md](docs/40_merge_intervals.md) | [src/40_merge_intervals.c](src/40_merge_intervals.c) |
| 41 | 最长连续序列 | 哈希集合 | [docs/41_longest_consecutive.md](docs/41_longest_consecutive.md) | [src/41_longest_consecutive.c](src/41_longest_consecutive.c) |
| 42 | Dijkstra 最短路 | 非负权最短路 | [docs/42_dijkstra.md](docs/42_dijkstra.md) | [src/42_dijkstra.c](src/42_dijkstra.c) |
| 48 | 只出现一次的数字 | 异或 | [docs/48_single_number.md](docs/48_single_number.md) | [src/48_single_number.c](src/48_single_number.c) |

### 交易系统与并发

| 编号 | 题目 | 核心技巧 | 讲解 | 代码 |
| --- | --- | --- | --- | --- |
| 43 | 环形缓冲区 | 固定数组队列 | [docs/43_ring_buffer.md](docs/43_ring_buffer.md) | [src/43_ring_buffer.c](src/43_ring_buffer.c) |
| 44 | 多线程计算股票因子 | 按股票切分 | [docs/44_factor_threads.md](docs/44_factor_threads.md) | [src/44_factor_threads.c](src/44_factor_threads.c) |
| 45 | SPSC 无锁环形队列 | acquire / release | [docs/45_spsc_ring.md](docs/45_spsc_ring.md) | [src/45_spsc_ring.c](src/45_spsc_ring.c) |

## 复习顺序建议

1. 先做 10、11、04、06、35、37，把滑动窗口、哈希和最基础的股票 DP 写熟。
2. 再做 01、02、07、15、17、18，覆盖撮合、堆和单调结构。
3. 然后做 12–14、19–24，把交易约束 DP 和字符串 / 背包 DP 串起来。
4. 数值与概率看 25–34、47。
5. 量化开发加练 38、43–46。非凸面经里的 LCS、毒药瓶、多线程因子分别对应 19、25、44。

## 实现约定

- 语言是 C11，编译选项 `-std=c11 -Wall -Wextra -O2`。
- 每个程序自带断言，成功时打印 `PASS`。
- 教学实现优先把思路写清楚。订单簿、哈希表用了固定容量，面试时要主动说明容量、冲突处理和扩容。
- 价格在撮合题里用整数 tick，避免浮点比较。
