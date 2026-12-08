# Our changes to memtest86plus

Branch `ours` = upstream 83f4c762 plus the commit below. Upstream is https://github.com/memtest86plus/memtest86plus
(open source, GPL-2.0, active, merges within about a week). Nothing has been sent upstream.

| Commit | Bug | Reason | Kind | Upstream status |
|---|---|---|---|---|
| a7718a3 | lib/div64.c `__udivdi3` divides through `double`, so 64-bit quotients above 2^53 are inexact, and it needs the x87 FPU | An exact shift-subtract division fixes the result and lets a core without an FPU run the 32-bit build | fix at cause; needs a test in the project's own form (none in this commit) | not sent (branch fix/udivdi3-exact) |
