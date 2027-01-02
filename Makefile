.PHONY: build test clean

build:
	cc main.c validator.c utils.c reporter.c errors.c -o checkcpf

test:
	cc ./tests/tests.c validator.c utils.c reporter.c errors.c -o runner
	./runner

clean:
	rm -f checkcpf
	rm -f runner

