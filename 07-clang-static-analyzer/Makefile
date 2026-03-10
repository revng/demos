use-after-free: use-after-free.c
	gcc -O2 use-after-free.c -o use-after-free

decompiled/functions.c: use-after-free
	revng artifact emit-recompilable-archive --analyze use-after-free --progress --debug-names | tar xzf -
	@sed -i '1i#include <stdlib.h>' decompiled/functions.c
	@sed -i 's/  free_2/  free/g' decompiled/functions.c
	@sed -i 's/ malloc_2/ malloc/g' decompiled/functions.c

decompiled: decompiled/functions.c

clang-static-analyzer: decompiled/functions.c
	clang-16 -ffreestanding -Wno-everything decompiled/functions.c \
    --analyze --analyzer-no-default-checks \
		-Xanalyzer -analyzer-checker=unix.Malloc \
		-Xanalyzer -analyzer-output=html

clean:
	-rm -rf use-after-free decompiled functions.plist

.PHONY: clean clang-static-analyzer decompiled

