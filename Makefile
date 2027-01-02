.PHONY: build test clean

build:
	cc main.c validator.c utils.c reporter.c errors.c -o checkcpf

test:
	cc ./tests/tests.c validator.c utils.c reporter.c errors.c -o runner
	./runner

clean:
	rm -f checkcpf
	rm -f runner

PREFIX = /usr/local

install: build
	mkdir -p $(PREFIX)/bin
	install -m 755 checkcpf $(PREFIX)/bin/

uninstall:
	rm -f $(PREFIX)/bin/checkcpf

