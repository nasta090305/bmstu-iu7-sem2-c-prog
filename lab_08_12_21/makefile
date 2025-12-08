OBJS := out/matrix.o out/main.o

C_FILES := src/matrix.c /src/main.c

FLAGS := -std=c99 -Iinc -Wall -Werror -Wpedantic -Wextra

app.exe : $(OBJS)
	gcc $(OBJS) -o app.exe

out/%.o : */%.c inc/*.h
	mkdir -p out
	$(CC) $(FLAGS) -c $< -o $@

.PHONY: clean
clean :
	rm -f out/* ./*.exe

app_msan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=memory -fPIE -pie -fno-omit-frame-pointer -g $(C_FILES) -lm

app_ubsan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=undefined -fno-omit-frame-pointer -g $(C_FILES) -lm

app_asan.exe : $(C_FILES)
	clang -o app.exe $(FLAGS) -fsanitize=address -fno-omit-frame-pointer -g $(C_FILES) -lm

unit_tests.exe : out/matrix.o out/check_main.o out/check_mul_matrix.o out/check_sum_matrix.o out/check_determinant.o
	gcc -o $@ $(FLAGS) $^ -lcheck -lm

.PHONY: unit
unit: unit_tests.exe
	./unit_tests.exe

.PHONY: func
func: app.exe
	./func_tests/scripts/func_tests.sh

.PHONY: unit_home
unit_home: out/matrix.o out/check_main.o out/check_mul_matrix.o out/check_sum_matrix.o out/check_determinant.o
	gcc -o unit_tests.exe -g $(FLAGS) $^ -lcheck -lm -lpthread -lrt -lsubunit