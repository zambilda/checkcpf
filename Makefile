.PHONY: build test clean

build:
	cc main.c validator.c reporter.c errors.c -o cpfcheck

test:
	sh tests/run.sh

clean:
	rm cpfcheck -f
