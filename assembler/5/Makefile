all: bench
CC = gcc
NASM = nasm
CFLAGS = -Wall -Wextra -std=c11 -m64 -msse2
LDFLAGS = -lm
OPTS = O0 O1 O2 O3 Ofast

STB_URL = https://raw.githubusercontent.com/nothings/stb/master
STB_HDR = stb_image.h stb_image_write.h

.PHONY: all bench clean deps check_env

check_env:
	@if [ ! -f test_in.png ]; then \
	echo "ОШИБКА: Не найден 'test_in.png'. Положите тестовое PNG в папку проекта."; \
	exit 1; \
	fi
deps:
	@echo "Проверка зависимостей..."
	@for h in $(STB_HDR); do \
	if [ ! -f $$h ]; then \
	echo "Скачиваю $$h..."; \
	curl -fsSL $(STB_URL)/$$h -o $$h 2>/dev/null || wget -q $(STB_URL)/$$h -O $$h; \
	if [ ! -f $$h ]; then \
	echo "Не удалось скачать $$h. Проверьте интернет-соединение."; \
	exit 1; \
	fi; \
	else \
	echo "$$h уже существует."; \
	fi; \
	done

bench: check_env deps
	@echo "=== Запуск бенчмарков ==="
	@for opt in $(OPTS); do \
	echo "\n--- Сборка и тест C-версии (-$$opt) ---"; \
	$(CC) $(CFLAGS) -$$opt main.c gaussian_blur.c -o blur_c_$$opt $(LDFLAGS); \
	time ./blur_c_$$opt test_in.png out_c_$$opt.png 2>&1 | grep real; \
	\
	echo "\n--- Сборка и тест ASM-версии (-$$opt) ---"; \
	$(NASM) -f elf64 gaussian_blur.s -o blur.o; \
	$(CC) $(CFLAGS) -$$opt -DUSE_ASM main.c blur.o -o blur_asm_$$opt $(LDFLAGS); \
	time ./blur_asm_$$opt test_in.png out_asm_$$opt.png 2>&1 | grep real; \
	done

clean:      
	rm -f blur_* blur.o out_*.png
