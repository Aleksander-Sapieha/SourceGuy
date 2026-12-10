; bfc.asm
; Author: Aleksander Sapieha
; Contact: sourceguy68@gmail.com
; Assembler: NASM
; Architecture: x86-64 Linux
; Description: Brainfuck compiler. Emits a static x86-64 ELF executable.
; Usage: bfc <source.bf> <output>
; Build: nasm -f elf64 bfc.asm -o bfc.o && ld bfc.o -o bfc
; Edits:
;  10th december 2026 (Aleksander Sapieha)
;      Initial creation of the brainfuck compiler assembly program.
;      Completed: real ELF generation, all 8 commands, loop patching.
;
; Generated program layout:
;   code at 0x400000 (R+X, includes ELF/program headers, entry 0x4000b0)
;   tape at 0x500000 (30000 zeroed bytes, R+W, bss segment)
;   rbx = data pointer

%define HDR_SIZE   176
%define MAX_SRC    65535

section .data

usage      db "Usage: bfc <source.bf> <output>", 10
usage_len  equ $ - usage
err_br     db "bfc: unmatched bracket", 10
err_br_len equ $ - err_br
err_io     db "bfc: cannot open/read/write file", 10
err_io_len equ $ - err_io

; ELF header + 2 program headers (patched with the final size before writing)
elf_header:
    db 0x7f, "ELF", 2, 1, 1, 0
    dq 0
    dw 2                    ; ET_EXEC
    dw 0x3e                 ; x86-64
    dd 1
    dq 0x400000 + HDR_SIZE  ; entry
    dq 64                   ; phoff
    dq 0                    ; shoff
    dd 0
    dw 64, 56, 2, 64, 0, 0
; PT_LOAD: code
    dd 1, 5
    dq 0, 0x400000, 0x400000
elf_filesz dq 0
elf_memsz  dq 0
    dq 0x1000
; PT_LOAD: tape (bss)
    dd 1, 6
    dq 0, 0x500000, 0x500000
    dq 0, 30000
    dq 0x1000

; Machine code templates
t_prologue: db 0xbb, 0x00, 0x00, 0x50, 0x00           ; mov ebx, 0x500000
t_prologue_len equ $ - t_prologue
t_inc:   db 0xfe, 0x03                                ; inc byte [rbx]
t_dec:   db 0xfe, 0x0b                                ; dec byte [rbx]
t_right: db 0x48, 0xff, 0xc3                          ; inc rbx
t_left:  db 0x48, 0xff, 0xcb                          ; dec rbx
t_put:   db 0xb8, 1, 0, 0, 0                          ; mov eax, 1 (write)
         db 0xbf, 1, 0, 0, 0                          ; mov edi, 1 (stdout)
         db 0x48, 0x89, 0xde                          ; mov rsi, rbx
         db 0xba, 1, 0, 0, 0                          ; mov edx, 1
         db 0x0f, 0x05                                ; syscall
t_put_len equ $ - t_put
t_get:   db 0xb8, 0, 0, 0, 0                          ; mov eax, 0 (read)
         db 0xbf, 0, 0, 0, 0                          ; mov edi, 0 (stdin)
         db 0x48, 0x89, 0xde                          ; mov rsi, rbx
         db 0xba, 1, 0, 0, 0                          ; mov edx, 1
         db 0x0f, 0x05                                ; syscall
t_get_len equ $ - t_get
t_open:  db 0x80, 0x3b, 0x00, 0x0f, 0x84, 0, 0, 0, 0  ; cmp byte [rbx],0 ; je rel32
t_close: db 0x80, 0x3b, 0x00, 0x0f, 0x85, 0, 0, 0, 0  ; cmp byte [rbx],0 ; jne rel32
t_loop_len equ 9
t_epilogue: db 0xb8, 60, 0, 0, 0                      ; mov eax, 60
            db 0x31, 0xff                             ; xor edi, edi
            db 0x0f, 0x05                             ; syscall
t_epilogue_len equ $ - t_epilogue

section .bss

src     resb MAX_SRC + 1        ; NUL-terminated source
lstack  resq 65536              ; open-bracket positions
outbuf  resb 2*1024*1024        ; generated code (<= 20 bytes per command)

section .text
global _start

_start:
    cmp qword [rsp], 3
    jb  .usage

    ; read the whole source file
    mov eax, 2                  ; sys_open
    mov rdi, [rsp+16]
    xor esi, esi                ; O_RDONLY
    xor edx, edx
    syscall
    test rax, rax
    js  .io
    mov rbx, rax                ; input fd (not used for generated code)

    xor r15d, r15d              ; bytes read so far
.read:
    xor eax, eax                ; sys_read
    mov rdi, rbx
    lea rsi, [src + r15]
    mov edx, MAX_SRC
    sub rdx, r15
    jz  .read_done
    syscall
    cmp rax, -4
    je  .read
    test rax, rax
    js  .io
    jz  .read_done
    add r15, rax
    jmp .read
.read_done:
    mov eax, 3                  ; sys_close
    mov rdi, rbx
    syscall

    ; compile
    lea r14, [outbuf]
    mov r12d, HDR_SIZE          ; output offset (headers are written separately)
    lea rsi, [t_prologue]
    mov ecx, t_prologue_len
    call emit
    xor r13d, r13d              ; bracket stack depth
    xor ebx, ebx                ; source index

.next:
    cmp rbx, r15
    jae .done
    movzx eax, byte [src + rbx]
    inc rbx

    cmp al, '+'
    je  .c_inc
    cmp al, '-'
    je  .c_dec
    cmp al, '>'
    je  .c_right
    cmp al, '<'
    je  .c_left
    cmp al, '.'
    je  .c_put
    cmp al, ','
    je  .c_get
    cmp al, '['
    je  .c_open
    cmp al, ']'
    je  .c_close
    jmp .next                   ; anything else is a comment

.c_inc:   lea rsi, [t_inc]
          mov ecx, 2
          jmp .simple
.c_dec:   lea rsi, [t_dec]
          mov ecx, 2
          jmp .simple
.c_right: lea rsi, [t_right]
          mov ecx, 3
          jmp .simple
.c_left:  lea rsi, [t_left]
          mov ecx, 3
          jmp .simple
.c_put:   lea rsi, [t_put]
          mov ecx, t_put_len
          jmp .simple
.c_get:   lea rsi, [t_get]
          mov ecx, t_get_len
.simple:
    call emit
    jmp .next

.c_open:
    cmp r13, 65536
    jae .bracket
    lea rsi, [t_open]
    mov ecx, t_loop_len
    call emit
    mov [lstack + r13*8], r12   ; position just after the je
    inc r13
    jmp .next

.c_close:
    test r13, r13
    jz  .bracket
    dec r13
    mov rbp, [lstack + r13*8]   ; loop body start (end of matching je)
    lea rsi, [t_close]
    mov ecx, t_loop_len
    call emit                   ; r12 now = end of jne
    mov rax, rbp
    sub rax, r12                ; backward jump to body start
    mov [r14 + r12 - 4], eax
    mov rax, r12
    sub rax, rbp                ; patch je to jump past the jne
    mov [r14 + rbp - 4], eax
    jmp .next

.done:
    test r13, r13
    jnz .bracket
    lea rsi, [t_epilogue]
    mov ecx, t_epilogue_len
    call emit

    mov [elf_filesz], r12
    mov [elf_memsz], r12

    ; write output: open(path, O_WRONLY|O_CREAT|O_TRUNC, 0755)
    mov eax, 2
    mov rdi, [rsp+24]
    mov esi, 0x241
    mov edx, 0o755
    syscall
    test rax, rax
    js  .io
    mov rbx, rax

    xor rbp, rbp                ; write ELF header, handling short writes
.write_header:
    cmp rbp, HDR_SIZE
    jae .header_written
    mov eax, 1
    mov rdi, rbx
    lea rsi, [elf_header + rbp]
    mov rdx, HDR_SIZE
    sub rdx, rbp
    syscall
    cmp rax, -4
    je  .write_header
    test rax, rax
    jle .io
    add rbp, rax
    jmp .write_header
.header_written:

    mov rbp, HDR_SIZE           ; write code, handling short writes
.write:
    cmp rbp, r12
    jae .written
    mov eax, 1
    mov rdi, rbx
    lea rsi, [r14 + rbp]
    mov rdx, r12
    sub rdx, rbp
    syscall
    cmp rax, -4
    je  .write
    test rax, rax
    jle .io
    add rbp, rax
    jmp .write
.written:
    mov eax, 3
    mov rdi, rbx
    syscall
    xor edi, edi
    jmp .exit

.usage:
    lea rsi, [usage]
    mov edx, usage_len
    jmp .fail
.bracket:
    lea rsi, [err_br]
    mov edx, err_br_len
    jmp .fail
.io:
    lea rsi, [err_io]
    mov edx, err_io_len
.fail:
    mov eax, 1
    mov edi, 2
    syscall
    mov edi, 1
.exit:
    mov eax, 60
    syscall

; emit: copy rcx bytes from rsi to outbuf+r12, advance r12
emit:
    lea rdi, [r14 + r12]
    add r12, rcx
    rep movsb
    ret
