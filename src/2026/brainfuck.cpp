// brainfuck.cpp
// Main entry point for the BrainFuck interpreter program, implemented in C++ with no standard library or other dependencies.
// Provides low-level system call wrappers and basic I/O functions for the BrainFuck interpreter.
// Author: Aleksander Sapieha
// Contact: sourceguy68@gmail.com
// Compiler: g++
//
// Edits:
//  9th december 2026 (Aleksander Sapieha)
//      Initial creation of the BrainFuck interpreter.
//
//  10th december 2026 (Aleksander Sapieha)
//      Removed all dependecies and standard library usage
//

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

typedef unsigned char byte;
typedef unsigned int uint;
typedef unsigned long size_t;

namespace syscalls{

    long syscall1(
        long number,
        long arg1
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall1

    long syscall3(
        long number,
        long arg1,
        long arg2,
        long arg3
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall3

    long syscall4(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3), "r"(arg4_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall4

    long syscall5(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        register long arg5_reg asm("r8") = arg5;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
            "r"(arg4_reg), "r"(arg5_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall5

    long syscall6(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5,
        long arg6
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        register long arg5_reg asm("r8") = arg5;
        register long arg6_reg asm("r9") = arg6;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
              "r"(arg4_reg), "r"(arg5_reg), "r"(arg6_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    }
} // namespace syscalls

namespace bfio{

    size_t strlen(const char* str) {
        size_t len = 0;
        while (str[len] != '\0') ++len;
        return len;
    } // strlen

    void write_all(int fd, const char* b, size_t length) {
        while (length > 0) {
            long written = syscalls::syscall3(1, fd, (long)b, length);
            if (written == -4) continue;
            if (written <= 0) {
                syscalls::syscall1(60, EXIT_FAILURE);
            }
            b += written;
            length -= written;
        }
    }

    void write(const char* b) {
        write_all(1, b, strlen(b));
    } // write

    void writeerr(const char* b) {
        write_all(2, b, strlen(b));
    } // writeerr

    void in(byte* b) {
        syscalls::syscall3(0, 0, (long)b, 1);
    } // in

    void exit(int status) {
        syscalls::syscall1(60, status);
    } // exit

    void to_string(int value, char* buffer) {

        if (value == 0) {
            buffer[0] = '0';
            buffer[1] = '\0';
            return;
        }

        int pos = 0;

        if (value < 0) {
            buffer[pos++] = '-';
            value = -value;
        }

        int start = pos;

        while (value > 0) {
            buffer[pos++] = '0' + (value % 10);
            value /= 10;
        }

        for (int i = start, j = pos - 1; i < j; ++i, --j) {
            char tmp = buffer[i];
            buffer[i] = buffer[j];
            buffer[j] = tmp;
        }
        buffer[pos] = '\0';
    } // to_string

} // namespace bfio

namespace bf { // BrainFuck interpreter namespace
    
    void run(const char* code) {
            unsigned char tape[30000];
            for (size_t i = 0; i < 30000; ++i) tape[i] = 0;
            size_t ptr = 0;
            for (size_t i = 0; code[i] != '\0'; ++i) {
                switch (code[i]) {
                    case '>': ++ptr; break;
                    case '<': --ptr; break;
                    case '+': ++tape[ptr]; break;
                    case '-': --tape[ptr]; break;
                    case '.': bfio::write_all(1, (char*)&tape[ptr], 1); break;
                    case ',': bfio::in(&tape[ptr]); break;
                    case '@': bfio::exit(EXIT_SUCCESS); break;
                    case '#': {
                        char buffer[12];
                        bfio::to_string(static_cast<int>(tape[ptr]), buffer);
                        bfio::write(buffer);
                        break;
                    }
                    case '?': tape[ptr] = 0; break;
                    case '!': bfio::exit(EXIT_FAILURE); break;
                    case 'j': {
                        if (i + 1 >= bfio::strlen(code) || code[i + 1] < '0' || code[i + 1] > '9') {
                            bfio::writeerr((char*)"Error: j requires a nonnegative decimal argument\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        if (ptr >= 30000) {
                            bfio::writeerr((char*)"Error: j would move the pointer outside the tape\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        const size_t limit = 30000 - 1 - ptr;
                        size_t steps = 0;
                        while (i + 1 < bfio::strlen(code) && code[i + 1] >= '0' && code[i + 1] <= '9') {
                            const size_t digit = code[++i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                bfio::writeerr((char*)"Error: j would move the pointer outside the tape\n");
                                bfio::exit(EXIT_FAILURE);
                            }
                            steps = steps * 10 + digit;
                        }
                        ptr += steps;
                        break;
                    }
                    case 'h': {
                        if (i - 1 < 0 || code[i - 1] < '0' || code[i - 1] > '9') {
                            bfio::writeerr((char*)"Error: h requires a nonnegative decimal argument\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        if (ptr == 0) {
                            bfio::writeerr((char*)"Error: h would move the pointer outside the tape\n");
                            bfio::exit(EXIT_FAILURE);
                        }
                        const size_t limit = ptr;
                        size_t steps = 0;
                        while (i - 1 >= 0 && code[i - 1] >= '0' && code[i - 1] <= '9') {
                            const size_t digit = code[--i] - '0';
                            if (steps > limit / 10 || (steps == limit / 10 && digit > limit % 10)) {
                                bfio::writeerr((char*)"Error: h would move the pointer outside the tape\n");
                                bfio::exit(EXIT_FAILURE);
                            }
                            steps = steps * 10 + digit;
                        }
                        ptr -= steps;
                        break;
                    }
                    case '[':
                        if (tape[ptr] == 0) {
                            int loop = 1;
                            while (loop > 0) {
                                ++i;
                                if (code[i] == '[') ++loop;
                                if (code[i] == ']') --loop;
                            }
                        }
                        break;
                    case ']':
                        if (tape[ptr] != 0) {
                            int loop = 1;
                            while (loop > 0) {
                                --i;
                                if (code[i] == '[') --loop;
                                if (code[i] == ']') ++loop;
                            }
                        }
                        break;
                }
            }
        }
} // namespace bf

int main(int argc, char* argv[]) {
    // Check if a file was provided
    if (argc < 2) {
        bfio::writeerr((char*)"Usage: ");
        bfio::writeerr(argv[0]);
        bfio::writeerr((char*)" <file.bf>\n");
        return 1;
    }

    // Open the BrainFuck file
    long file;
    do {
        file = syscalls::syscall3(2, (long)argv[1], 0, 0);
    } while (file == -4);
    if (file < 0) {
        bfio::writeerr("Error: Could not open file ");
        bfio::writeerr(argv[1]);
        bfio::writeerr("\n");
        return EXIT_FAILURE;
    }

    size_t capacity = 4096;
    long mapping = syscalls::syscall6(9, 0, capacity, 3, 0x22, -1, 0);
    if (mapping < 0) {
        bfio::writeerr("Error: Could not allocate memory for file\n");
        syscalls::syscall1(3, file);
        return EXIT_FAILURE;
    }
    char* code = (char*)mapping;
    size_t len = 0;
    while (true) {
        if (len == capacity - 1) {
            if (capacity > (~size_t(0)) / 2) {
                bfio::writeerr("Error: File is too large\n");
                syscalls::syscall1(3, file);
                syscalls::syscall3(11, (long)code, capacity, 0);
                return EXIT_FAILURE;
            }
            size_t new_capacity = capacity * 2;
            long resized = syscalls::syscall4(25, (long)code, capacity, new_capacity, 1);
            if (resized < 0) {
                bfio::writeerr("Error: Could not allocate memory for file\n");
                syscalls::syscall1(3, file);
                syscalls::syscall3(11, (long)code, capacity, 0);
                return EXIT_FAILURE;
            }
            code = (char*)resized;
            capacity = new_capacity;
        }
        long count = syscalls::syscall3(0, file, (long)(code + len), capacity - len - 1);
        if (count == -4) continue;
        if (count < 0) {
            bfio::writeerr("Error: Could not read file ");
            bfio::writeerr(argv[1]);
            bfio::writeerr("\n");
            syscalls::syscall1(3, file);
            syscalls::syscall3(11, (long)code, capacity, 0);
            return EXIT_FAILURE;
        }
        if (count == 0) break;
        len += count;
    }
    code[len] = '\0';
    syscalls::syscall1(3, file);
    bf::run(code);
    syscalls::syscall3(11, (long)code, capacity, 0);

    return EXIT_SUCCESS;
} // main

asm (
    ".text\n"
    ".global _start\n"
    ".type _start, @function\n"
    "_start:\n"
    "xor %ebp, %ebp\n"
    "mov (%rsp), %rdi\n"
    "lea 8(%rsp), %rsi\n"
    "lea 8(%rsi,%rdi,8), %rdx\n"
    "and $-16, %rsp\n"
    "call main\n"
    "mov %eax, %edi\n"
    "mov $60, %eax\n"
    "syscall\n"
    "ud2\n"
    ".size _start, .-_start\n"
);