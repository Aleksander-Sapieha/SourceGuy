; The Adventure.asm
; An assembly program for the adventure game.
; Author: Aleksander Sapieha
; Contact: sourceguy68@gmail.com
; Assembler: NASM
; Edits:
;  10th december 2026 (Aleksander Sapieha)
;      Initial creation of the adventure game assembly program.
;

section .data
    menu_header db "=== The Adventure ===", 0
    menu_choice_1 db "1. Start Game", 0
    menu_choice_2 db "2. Exit", 0
    prompt_message db "What will you do?", 0
    error_message db "Invalid choice.", 0

section .bss
    choice resb 1

section .text
    global _start

_start:
    ; Display the menu header
    mov rax, 1          ; sys_write
    mov rdi, 1          ; stdout
    mov rsi, menu_header
    mov rdx, 21         ; length of menu_header
    syscall

    ; Display menu choice 1
    mov rax, 1
    mov rdi, 1
    mov rsi, menu_choice_1
    mov rdx, 13         ; length of menu_choice_1
    syscall

    ; Display menu choice 2
    mov rax, 1
    mov rdi, 1
    mov rsi, menu_choice_2
    mov rdx, 9          ; length of menu_choice_2
    syscall

    ; Display prompt message
    mov rax, 1
    mov rdi, 1
    mov rsi, prompt_message
    mov rdx, 18         ; length of prompt_message
    syscall

    ; Read user choice
    mov rax, 0          ; sys_read
    mov rdi, 0          ; stdin
    mov rsi, choice
    mov rdx, 1
    syscall

    ; Check user choice
    mov al, [choice]
    cmp al, '1'
    je start_game
    cmp al, '2'
    je exit_game
    ; Invalid choice
    mov rax, 1
    mov rdi, 1
    mov rsi, error_message
    mov rdx, 15         ; length of error_message
    syscall
    jmp _start

start_game:
    ; Placeholder for starting the game
    jmp _start

exit_game:
    mov rax, 60         ; sys_exit
    xor rdi, rdi
    syscall