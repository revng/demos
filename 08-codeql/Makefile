use-after-free: use-after-free.c
	gcc -O2 use-after-free.c -o use-after-free

decompiled/functions.c: use-after-free
	revng artifact emit-recompilable-archive --analyze use-after-free --progress --debug-names | tar xzf -
	@sed -i 's/  free_2/  free/g' decompiled/functions.c

decompiled: decompiled/functions.c

codeql:
	codeql database create --overwrite codeql.db \
    --language=cpp \
    --command='gcc -c -w decompiled/functions.c -o /dev/null'
	codeql database analyze --rerun codeql.db \
    --download codeql/cpp-queries:Critical/UseAfterFree.ql \
    --verbose --format=csv --output=codeql.output.csv
	./digest.py > output.c

clean:
	-rm -rf use-after-free decompiled codeql.db codeql.output.csv output.c

.PHONY: clean codeql decompiled


