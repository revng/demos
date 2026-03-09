use-after-free: use-after-free.c
	gcc -O2 use-after-free.c -o use-after-free

use-after-free.bc: use-after-free
	revng artifact cleanup-ir --analyze use-after-free --debug-names --progress | revng opt > use-after-free.bc

decompiled: use-after-free.bc

cfg: use-after-free.bc
	opt-16 -passes=strip,dot-cfg use-after-free.bc -o /dev/null

klee: use-after-free.bc
	@clang-16 -O2 support.c -Xclang -emit-llvm -c -o support.ll
	@llvm-link-16 use-after-free.bc support.ll -o use-after-free.linked.bc --suppress-warnings
	klee --warnings-only-to-file --external-call-warnings=none --posix-runtime --libc=klee use-after-free.linked.bc

clean:
	-rm -rf use-after-free klee* *.bc *.ll .*.dot

.PHONY: clean klee decompiled
