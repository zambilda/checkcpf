#!/bin/sh
#
# Black-box tests: builds cpfcheck in a temporary directory and checks its
# output and exit status. Works with any LANGUAGE set in config.h.
#
# usage: make test

cd "$(dirname "$0")/.." || exit 1

tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
bin=$tmp/cpfcheck

${CC:-cc} main.c validator.c reporter.c errors.c -o "$bin" || exit 1

passed=0
failed=0
known=0

# check DESCRIPTION COMMAND...: COMMAND must succeed
check()
{
	desc=$1
	shift
	if "$@"; then
		passed=$((passed + 1))
	else
		failed=$((failed + 1))
		echo "FAIL: $desc"
	fi
}

# known_bug DESCRIPTION COMMAND...: COMMAND should succeed, but does not yet.
# Once the bug is fixed this fails, as a reminder to turn it into a check.
known_bug()
{
	desc=$1
	shift
	if "$@"; then
		failed=$((failed + 1))
		echo "FIXED: $desc (replace known_bug with check)"
	else
		known=$((known + 1))
		echo "known bug: $desc"
	fi
}

# has_code CODE CPF: the validation code of CPF is CODE (see README)
has_code()
{
	out=$("$bin" "$2" -q)
	if [ "$1" -eq 1 ]; then
		[ -z "$out" ]
	else
		case $out in
		*" $1)") true ;;
		*) false ;;
		esac
	fi
}

# prints TEXT ARGS...: the output of cpfcheck ARGS contains TEXT
prints()
{
	text=$1
	shift
	case $("$bin" "$@" 2>&1) in
	*"$text"*) true ;;
	*) false ;;
	esac
}

# exits STATUS ARGS...: cpfcheck ARGS exits with STATUS
exits()
{
	want=$1
	shift
	"$bin" "$@" >/dev/null 2>&1
	[ $? -eq "$want" ]
}

# fails ARGS...: cpfcheck ARGS exits with a non-zero status
fails()
{
	! "$bin" "$@" >/dev/null 2>&1
}

# same_digits CPF: default and verbose modes agree on the expected digits
same_digits()
{
	[ "$("$bin" "$1" | grep "'")" = "$("$bin" "$1" -v | grep "'")" ]
}

# valid CPFs
check "valid CPF"                        has_code 1 52998224725
check "10th digit: remainder 10 is 0"    has_code 1 70499962206
check "11th digit: remainder 10 is 0"    has_code 1 73662585120

# one factor at a time
check "too short, no check digits"       has_code 2 529982247
check "too short, right 10th digit"      has_code 2 5299822472
check "empty string"                     has_code 2 ""
check "too long"                         has_code 3 529982247250
check "non-numeric char"                 has_code 5 5299a224725
check "wrong 10th digit"                 has_code 7 52998224715
check "wrong 11th digit"                 has_code 11 52998224720
check "blacklisted sequence"             has_code 13 01234567890
for d in 0 1 2 3 4 5 6 7 8 9; do
	check "blacklisted repeated $d"  has_code 13 $d$d$d$d$d$d$d$d$d$d$d
done

# combined factors
check "too short, wrong 10th digit"      has_code 14 5299822471
check "too long and non-numeric"         has_code 15 529.982.247-25
check "too long, wrong 11th digit"       has_code 33 529982247200
check "non-numeric 11th digit"           has_code 55 5299822472x
check "wrong 10th and 11th digits"       has_code 77 52998224710

# output
check "expected 10th digit"              prints "'2'" 52998224715
check "expected 11th digit"              prints "'5'" 52998224720
check "expected 10th digit, verbose"     prints "'2'" 52998224715 -v
check "many CPFs: reports the first"     prints 52998224720 52998224720 52998224715
check "many CPFs: reports the last"      prints 52998224715 52998224720 52998224715

# exit status
check "exit status for a valid CPF"      exits 0 52998224725
check "exit status without arguments"    fails

# known bugs
known_bug "verbose mode shows the wrong expected 11th digit" \
	same_digits 52998224720
known_bug "huge input overflows the length and is accepted" \
	has_code 3 "52998224725$(printf '%065536d' 0)"
known_bug "exit status is 0 for an invalid CPF" \
	fails 52998224720
known_bug "exit status is 0 when only one of many CPFs is invalid" \
	fails 52998224720 52998224725
known_bug "repeated letter is reported as blacklisted" \
	has_code 5 aaaaaaaaaaa

echo "$passed passed, $failed failed, $known known bugs"
[ "$failed" -eq 0 ]
