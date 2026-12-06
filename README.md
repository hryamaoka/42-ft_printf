*This project has been created as part of the 42 curriculum by hyamaoka.*

# 42-ft_printf

**Grade: 100/100** (mandatory part)

## Description

A reimplementation of the C `printf` function, built as the static library `libftprintf.a`. It supports the conversions `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%` and returns the number of characters printed, like the original.

## Algorithm and data structure

**Single pass over the format string.** `ft_printf` walks the format string once, character by character:

1. A normal character is written immediately.
2. When `%` is found, the next character is the conversion specifier. `ft_process_format` reads the matching argument with `va_arg` and calls the printer for that type.
3. Every printer returns how many characters it wrote, and the counts are summed and returned.

| Specifier | Printer | Method |
|---|---|---|
| `%c` `%%` | `ft_putchar` | Write one character |
| `%s` | `ft_putstr` | Write the string; `NULL` prints `(null)` |
| `%d` `%i` | `ft_putnbr` | Recursive base-10 printing; `INT_MIN` is handled as a special case |
| `%u` | `ft_putnbr_unsigned` | Recursive base-10 printing of `unsigned int` |
| `%x` `%X` | `ft_puthex` | Recursive base-16 printing with a lowercase or uppercase digit table |
| `%p` | `ft_putptr` | `0x` followed by the address in hex; `NULL` prints `(nil)` |

**Why this design:**

- **No buffer and no intermediate strings.** Output goes straight to `write`, so there is no `malloc`, nothing to free, and no possible leak. The cost is one `write` call per character, which is acceptable for this project.
- **Recursion for numbers.** Printing the higher digits first by recursion produces the digits in the correct order without building and reversing a string. The depth is at most 10 (decimal) or 16 (hex), so stack usage is negligible.
- **The only data structure is the `va_list`.** Arguments are consumed in order, and a simple `if / else if` dispatch on the specifier keeps the code easy to read and to check against the Norm.

## Instructions

```sh
make          # builds libft (bundled) and libftprintf.a
make clean / make fclean / make re
```

```c
#include "ft_printf.h"

int main(void)
{
    int n = ft_printf("%s has %d students (%x in hex)\n", "42", 42, 42);
    ft_printf("printed %d characters\n", n);
}
```

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a
```

## Resources

- [printf(3) - Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg(3) - variable argument lists](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [cppreference: printf](https://en.cppreference.com/w/c/io/fprintf)

---

<details>
<summary>Japanese Translation (Click to expand)</summary>

*このプロジェクトは、42 のカリキュラムの一環として hyamaoka が作成しました。*

# 42-ft_printf

**評価：100/100**（必須パート）

## 説明

C の `printf` を再実装した静的ライブラリ `libftprintf.a` です。変換指定子 `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%` に対応し、本家と同じく出力した文字数を返します。

## アルゴリズムとデータ構造

**書式文字列を1回だけ走査します。** `ft_printf` は書式文字列を先頭から1文字ずつ読みます。

1. 通常の文字は、その場で出力します。
2. `%` を見つけたら、次の文字を変換指定子として読みます。`ft_process_format` が `va_arg` で対応する引数を取り出し、型ごとの出力関数を呼びます。
3. 各出力関数は書き出した文字数を返し、その合計を戻り値にします。

| 指定子 | 関数 | 方法 |
|---|---|---|
| `%c` `%%` | `ft_putchar` | 1文字を出力 |
| `%s` | `ft_putstr` | 文字列を出力。`NULL` は `(null)` と出力 |
| `%d` `%i` | `ft_putnbr` | 再帰で10進数を出力。`INT_MIN` は特別に処理 |
| `%u` | `ft_putnbr_unsigned` | `unsigned int` を再帰で10進数出力 |
| `%x` `%X` | `ft_puthex` | 小文字・大文字の数字表を使い、再帰で16進数を出力 |
| `%p` | `ft_putptr` | `0x` に続けてアドレスを16進数で出力。`NULL` は `(nil)` |

**この設計にした理由：**

- **バッファも中間の文字列も使わない。** すぐに `write` で出力するので、`malloc` も解放も不要で、メモリリークも起きません。1文字ごとに `write` を呼ぶコストはありますが、この課題では問題になりません。
- **数値は再帰で出力する。** 上の桁から再帰で出力すれば、文字列を作って反転させなくても正しい順に並びます。再帰の深さは最大でも10（10進）か16（16進）なので、スタックの消費はわずかです。
- **データ構造は `va_list` だけ。** 引数は順番に取り出し、指定子ごとの分岐も単純な `if / else if` にして、読みやすく Norm にも合わせやすくしています。

## 使い方

```sh
make          # 同梱の libft と libftprintf.a をビルド
make clean / make fclean / make re
```

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a
```

## 参考資料

- [printf(3) - Linux man ページ](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg(3) - 可変長引数](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [cppreference: printf](https://en.cppreference.com/w/c/io/fprintf)

</details>
