# checkcpf

A small command-line validator for CPF numbers, the Brazilian individual
taxpayer ID. It is written in C, has no dependencies, and tells you exactly
what is wrong with an invalid number.

```console
$ ./checkcpf 52998224725 52998224720
52998224725: valid CPF
52998224720: invalid CPF (code 11)
	[11] wrong digit at position 11: '0', expected '5'
```

It only checks whether a number is well formed. It does not tell whether the
CPF was issued or who it belongs to.

## Building

On Unix-based systems, with `make` and a C compiler:

```sh
git clone https://github.com/zambilda/checkcpf
cd checkcpf
make
```

| Command      | What it does                 |
| ------------ | ---------------------------- |
| `make`       | builds `./checkcpf`          |
| `make test`  | runs the tests               |
| `make clean` | removes the built program    |

## Usage

```
./checkcpf CPF... [-q | -v]
```

Pass one or more CPFs, digits only: `52998224725`, not `529.982.247-25`.
The option, if any, must be the last argument.

| Option | Output                                                             |
| ------ | ------------------------------------------------------------------ |
| none   | the result for each CPF and the reasons it is invalid              |
| `-q`   | quiet: only invalid CPFs, without the reasons                      |
| `-v`   | verbose: also says when the check digits could not be verified     |

The exit status is 0 if all the CPFs are valid and 1 otherwise, so it can be
used in scripts:

```sh
if ./checkcpf "$cpf" -q; then
	echo "ok"
fi
```

### Language

Messages are in English by default. For Portuguese, change this line in
`config.h` and build again:

```c
#define LANGUAGE LANGUAGE_PT
```

## Validation codes

A valid CPF has code 1. The code of an invalid CPF is the product of one prime
number for each problem found:

| Factor | Problem                                    |
| -----: | ------------------------------------------ |
|      2 | too short                                  |
|      3 | too long                                   |
|      5 | has a non-numeric character <sup>1</sup>   |
|      7 | wrong 10th digit                           |
|     11 | wrong 11th digit                           |
|     13 | blacklisted <sup>2</sup>                   |

For example:

- 15 = 3 × 5: too long and has a non-numeric character
- 33 = 3 × 11: too long and has a wrong 11th digit
- 77 = 7 × 11: both check digits are wrong

<sup>1</sup> Only the first 11 characters are checked.

<sup>2</sup> Numbers with 11 equal digits, such as 11111111111, and
01234567890. Their check digits are right, but they are not considered valid
CPFs.

## How the check digits work

A CPF has 11 digits, d1 to d11. The last two are calculated from the first
nine:

```
d10 = ((1*d1 + 2*d2 + ... + 9*d9)  % 11) % 10
d11 = ((1*d2 + 2*d3 + ... + 9*d10) % 11) % 10
```

The two are independent checks: d10 covers the digits 1 to 9, and d11 covers
the digits 2 to 10. The program checks each one against the digits as they were
given and does not try to correct anything. So if d10 is wrong, d11 is still
checked using that wrong d10, and will usually be reported too.

d10 is only checked if the first nine characters are digits, and d11 only if
the first ten are.

## Using the validator in your code

`validator.c` and `validator.h` do not depend on the other files:

```c
#include <stdio.h>
#include "validator.h"

int main(void)
{
	struct cpf_info info;

	valcpf("52998224720", &info);
	if (info.vcode % EU11 == 0)
		printf("expected 11th digit: %d\n", info.ed11);

	return 0;
}
```

The fields `ed10` and `ed11` hold the expected check digits. They are only set
when `has_expected_digits(&info)` is true, and `ed11` is -1 if the 10th
character is missing or is not a digit.

## License

[MIT](LICENSE)
