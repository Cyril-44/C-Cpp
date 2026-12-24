# T866342 Threshold

## 题目描述

有这样一道编程题：

给定一个长度为 $n$ 的不降正整数序列 $a$（值域为 $m$），考虑以下伪代码：

```
while val != 0 do
    i = 1
    while i <= n and val > 0 do
        val = val - a[i]
        i = i + 1
    end while
    if val > 0 then
        break
    end if
    val = -val
end while
```

要求判断当 `val` 的初始值取 $1 \sim m$ 中的每一个正整数时，这段程序能否在有限次循环且不执行 break 语句的情况下正常退出。

小 A 不想思考，于是决定直接模拟，然后使用一个计数器 `tot` 统计减法次数并设定一个阈值 `lim`，在减法次数达到 `lim` 后直接退出循环并判定不可行，具体伪代码如下：

```
for i = 1 to m do
    val = i
    tot = 0
    while val != 0 and tot < lim do
        j = 1
        while j <= n and val > 0 and tot < lim do
            val = val - a[j]
            j = j + 1
            tot = tot + 1
        end while
        if val > 0 then
            break
        end if
        val = -val
    end while
    ok[i] = (val == 0)
end for
```

但是小 A 不知道该如何设置阈值 `lim`，设置小了可能会 `WA`，设置大了又可能 `TLE`。因此，小 A 想要知道确保程序对于所有可能的序列 $a$ 都始终能求出正确答案，阈值 `lim` 最少应当是多少。同时，他需要你给出一个序列 $a$ 使其在 `lim` 少一的时候无法求出正确答案。你能做到吗？

## 输入格式

一行两个正整数 $n,m$。

## 输出格式

第一行一个正整数表示 `lim` 的取值。

接下来一行 $n$ 个正整数表示一种可能的序列 $a$。

## 说明/提示

$n \leq 10^{6},m \leq 10^{18}$。