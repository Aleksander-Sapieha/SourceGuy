; l_the_adventure.asm
; An assembly program for a simple game, to learn assembly programming.
; Author: Aleksander Sapieha
; Contact: sourceguy68@gmail.com
; Assembler: NASM
; Architecture: x86-64 Linux
;
; Edits:
;  10th december 2026 (Aleksander Sapieha)
;      Initial creation of the adventure game assembly program.
;

%define CLEAR_SCREEN_LEN 9
%define SYS_WRITE 1
%define SYS_EXIT 60

section .data
    ; Stats
    global health
    global hunger
    global stamina
    health db 100
    hunger db 50
    stamina db 50

    ; Text messages
    menu_header db "=== The Adventure ===", 10
    menu_header_len equ $ - menu_header
    menu_choice_1 db "1. Start Game", 10
    menu_choice_1_len equ $ - menu_choice_1
    menu_choice_2 db "2. Exit", 10
    menu_choice_2_len equ $ - menu_choice_2
    prompt_message db "What will you do?", 10
    prompt_message_len equ $ - prompt_message
    error_message db "Invalid choice.", 10
    error_message_len equ $ - error_message
    stats_header db "=== STATS ===", 10
    stats_header_len equ $ - stats_header
    health_stat db "Health: ", 10
    health_stat_len equ $ - health_stat
    hunger_stat db "Hunger: ", 10
    hunger_stat_len equ $ - hunger_stat
    stamina_stat db "Stamina: ", 10
    stamina_stat_len equ $ - stamina_stat
    choice_menu db "=== CHOOSE ===", 10
    choice_menu_len equ $ - choice_menu
    choice_choice1 db "1. Eat", 10
    choice_choice1_len equ $ - choice_choice1
    choice_choice2 db "2. Sleep", 10
    choice_choice2_len equ $ - choice_choice2
    choice_choice3 db "3. Exit", 10
    choice_choice3_len equ $ - choice_choice3
    eating_message db "You are eating.", 10
    eating_message_len equ $ - eating_message
    sleeping_message db "You are sleeping.", 10
    sleeping_message_len equ $ - sleeping_message

    ; Other
    clear_screen db 27, "[2J[H[2J", 0

section .bss
    choice resb 1
    stat_buffer resb 3  ; Buffer to hold up to 3 digits for a number 0-255

section .text
    global _start

_start:
    ; Display the menu header
    mov rax, SYS_WRITE          ; sys_write
    mov rdi, 1          ; stdout
    mov rsi, menu_header
    mov rdx, menu_header_len
    syscall

    ; Display menu choice 1
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, menu_choice_1
    mov rdx, menu_choice_1_len
    syscall

    ; Display menu choice 2
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, menu_choice_2
    mov rdx, menu_choice_2_len
    syscall

    ; Display prompt message
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, prompt_message
    mov rdx, prompt_message_len
    syscall

    call read_choice
    jc exit_game

    ; Check user choice
    cmp al, '1'

    ; Clear the screen before starting the game
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, clear_screen
    mov rdx, CLEAR_SCREEN_LEN
    syscall

    je start_game
    cmp al, '2'
    je exit_game
    ; Invalid choice
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, error_message
    mov rdx, error_message_len
    syscall
    ; Clear the screen before redisplaying the menu
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, clear_screen
    mov rdx, CLEAR_SCREEN_LEN
    syscall
    jmp _start

start_game:
    ; Display stats header
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, stats_header
    mov rdx, stats_header_len
    syscall

    ; Display health stat
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, health_stat
    mov rdx, health_stat_len
    syscall
    movzx rax, byte [health]
    call print_number

    ; Display hunger stat
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, hunger_stat
    mov rdx, hunger_stat_len
    syscall
    movzx rax, byte [hunger]
    call print_number

    ; Display stamina stat
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, stamina_stat
    mov rdx, stamina_stat_len
    syscall
    movzx rax, byte [stamina]
    call print_number

    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, choice_menu
    mov rdx, choice_menu_len
    syscall
    ; Display choice 1
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, choice_choice1
    mov rdx, choice_choice1_len
    syscall

    ; Display choice 2
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, choice_choice2
    mov rdx, choice_choice2_len
    syscall

    ; Display choice 3
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, choice_choice3
    mov rdx, choice_choice3_len
    syscall

    call read_choice
    jc exit_game

    cmp al, '1'
    je eat
    cmp al, '2'
    je sleep
    cmp al, '3'
    je exit_game
    ; Invalid choice
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, error_message
    mov rdx, error_message_len
    syscall

    jmp start_game

eat:
    ; Clear the screen before displaying the eating message
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, clear_screen
    mov rdx, CLEAR_SCREEN_LEN
    syscall

    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, eating_message
    mov rdx, eating_message_len
    syscall

    ; Increase hunger when eating
    inc byte [hunger]
    call clamp_stats

    jmp start_game

clamp_stats:
    cmp byte [hunger], 100
    jbe .done_hunger
    mov byte [hunger], 100

.done_hunger:
    cmp byte [stamina], 100
    jbe .done_stamina
    mov byte [stamina], 100

.done_stamina:
    ret

sleep:
    ; Clear the screen before displaying the sleeping message
    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, clear_screen
    mov rdx, CLEAR_SCREEN_LEN
    syscall

    mov rax, SYS_WRITE
    mov rdi, 1
    mov rsi, sleeping_message
    mov rdx, sleeping_message_len
    syscall
    ; Increase stamina when sleeping
    inc byte [stamina]
    call clamp_stats

    jmp start_game

read_choice:
    xor r8d, r8d
    xor r9d, r9d
.read:
    xor eax, eax        ; sys_read
    xor edi, edi        ; stdin
    mov rsi, choice
    mov edx, 1
    syscall
    test rax, rax
    jz .eof

    mov al, [choice]
    cmp al, 10
    je .done
    cmp al, 13
    je .read
    test r9b, r9b
    jnz .invalid
    mov r8b, al
    mov r9b, 1
    jmp .read

.invalid:
    xor r8d, r8d
    jmp .read

.done:
    mov al, r8b
    clc
    ret

.eof:
    test r9b, r9b
    jnz .done
    stc
    ret

; Convert number in rax to ASCII and print it
; Input: rax = number to print
print_number:
    push rax
    push rdi
    push rsi
    push rdx
    push rcx
    
    xor rcx, rcx        ; digit counter
    mov rsi, stat_buffer + 2
    mov byte [rsi], 10  ; newline at end
    inc rcx
    
    ; Handle special case of 0
    cmp rax, 0
    jne .convert_loop
    mov byte [rsi - 1], '0'
    mov rsi, rsi - 1
    inc rcx
    jmp .print

.convert_loop:
    cmp rax, 0
    je .print
    
    xor rdx, rdx
    mov r8, 10
    div r8              ; rax / 10, remainder in rdx
    
    add dl, '0'         ; convert digit to ASCII
    dec rsi
    mov [rsi], dl
    inc rcx
    jmp .convert_loop

.print:
    mov rax, SYS_WRITE  ; sys_write
    mov rdi, 1          ; stdout
    mov rdx, rcx
    syscall
    
    pop rcx
    pop rdx
    pop rsi
    pop rdi
    pop rax
    ret

exit_game:
    mov rax, SYS_EXIT   ; sys_exit
    xor rdi, rdi
    syscall