
; =========================================================
; TIC TAC TOE GAME - 8086 ASSEMBLY LANGUAGE
; Assembler : NASM
; Emulator  : DOSBox
; Format    : COM
; Architecture: Intel 8086
; =========================================================

bits 16
org 100h

; ---------------------------------------------------------
; DATA
; ---------------------------------------------------------

start:
    jmp initialize

board       times 9 db ' '
current     db 'X'
moves       db 0
gameOver    db 0
exitFlag    db 0

playerText  db 'PLAYER: $'
titleText   db 'TIC TAC TOE$'
drawText    db 'GAME DRAW!$'
winText     db 'PLAYER $'
invalidText db 'INVALID MOVE!$'
restartText db 'Press R to Restart or ESC to Exit$'

; =========================================================
; INITIALIZE GAME
; =========================================================

initialize:

    push cs
    pop ds

    mov ax, 0003h
    int 10h

    mov byte [current], 'X'
    mov byte [moves], 0
    mov byte [gameOver], 0
    mov byte [exitFlag], 0

    mov si, board
    mov cx, 9

clearBoard:
    mov byte [si], ' '
    inc si
    loop clearBoard

    call drawScreen

; =========================================================
; MAIN GAME LOOP
; =========================================================

gameLoop:

    call getInput

    cmp byte [exitFlag], 1
    je exitProgram

    cmp byte [gameOver], 1
    je gameOverScreen

    call checkWinner

    cmp byte [gameOver], 1
    je gameOverScreen

    cmp byte [moves], 9
    je drawGame

    call switchPlayer
    call drawScreen

    jmp gameLoop

; =========================================================
; GET PLAYER INPUT
; =========================================================

getInput:

    mov ah, 00h
    int 16h

    cmp al, 27
    je escapeGame

    cmp al, '1'
    jb getInput

    cmp al, '9'
    ja getInput

    sub al, '1'

    xor ah, ah
    mov si, ax

    cmp byte [board+si], ' '
    jne invalidMove

    mov al, [current]
    mov [board+si], al

    inc byte [moves]

    ret

invalidMove:

    call drawScreen

    mov dh, 18
    mov dl, 25
    call setCursor

    mov dx, invalidText
    mov ah, 09h
    int 21h

    jmp getInput

escapeGame:

    mov byte [exitFlag], 1
    ret

; =========================================================
; SWITCH PLAYER
; =========================================================

switchPlayer:

    cmp byte [current], 'X'
    jne changeToX

    mov byte [current], 'O'
    ret

changeToX:

    mov byte [current], 'X'
    ret

; =========================================================
; CHECK WINNER
; =========================================================

checkWinner:

    ; Row 1
    mov si, 0
    call checkLine
    cmp byte [gameOver], 1
    je winnerFound

    ; Row 2
    mov si, 3
    call checkLine
    cmp byte [gameOver], 1
    je winnerFound

    ; Row 3
    mov si, 6
    call checkLine
    cmp byte [gameOver], 1
    je winnerFound

    ; Column 1
    mov si, 0
    call checkColumn
    cmp byte [gameOver], 1
    je winnerFound

    ; Column 2
    mov si, 1
    call checkColumn
    cmp byte [gameOver], 1
    je winnerFound

    ; Column 3
    mov si, 2
    call checkColumn
    cmp byte [gameOver], 1
    je winnerFound

    ; Diagonal 1
    mov si, 0
    call checkDiagonal1
    cmp byte [gameOver], 1
    je winnerFound

    ; Diagonal 2
    mov si, 2
    call checkDiagonal2
    cmp byte [gameOver], 1
    je winnerFound

    ret

winnerFound:
    ret

; =========================================================
; CHECK ROW
; =========================================================

checkLine:

    mov al, [board+si]

    cmp al, ' '
    je noWin

    cmp al, [board+si+1]
    jne noWin

    cmp al, [board+si+2]
    jne noWin

    mov byte [gameOver], 1
    ret

; =========================================================
; CHECK COLUMN
; =========================================================

checkColumn:

    mov al, [board+si]

    cmp al, ' '
    je noWin

    cmp al, [board+si+3]
    jne noWin

    cmp al, [board+si+6]
    jne noWin

    mov byte [gameOver], 1
    ret

; =========================================================
; CHECK FIRST DIAGONAL
; =========================================================

checkDiagonal1:

    mov al, [board]

    cmp al, ' '
    je noWin

    cmp al, [board+4]
    jne noWin

    cmp al, [board+8]
    jne noWin

    mov byte [gameOver], 1
    ret

; =========================================================
; CHECK SECOND DIAGONAL
; =========================================================

checkDiagonal2:

    mov al, [board+2]

    cmp al, ' '
    je noWin

    cmp al, [board+4]
    jne noWin

    cmp al, [board+6]
    jne noWin

    mov byte [gameOver], 1
    ret

noWin:
    ret

; =========================================================
; DRAW GAME SCREEN
; =========================================================

drawScreen:

    mov ax, 0003h
    int 10h

    ; Display title

    mov dh, 2
    mov dl, 32
    call setCursor

    mov dx, titleText
    mov ah, 09h
    int 21h

    ; Display player turn

    mov dh, 4
    mov dl, 34
    call setCursor

    mov dx, playerText
    mov ah, 09h
    int 21h

    mov dl, [current]
    mov ah, 02h
    int 21h

    ; Draw board

    mov dh, 7
    mov dl, 30
    call setCursor

    mov si, 0

    ; Row 1

    call drawRow
    call drawSeparator

    ; Row 2

    call drawRow
    call drawSeparator

    ; Row 3

    call drawRow

    ; Instructions

    mov dh, 16
    mov dl, 22
    call setCursor

    mov dx, instructionText
    mov ah, 09h
    int 21h

    ret

; =========================================================
; DRAW BOARD ROW
; =========================================================

drawRow:

    mov dl, 30
    call setColumn

    mov al, '|'
    call printChar

    mov cx, 3

rowLoop:

    mov al, [board+si]

    cmp al, ' '
    jne printSymbol

    mov al, ' '

printSymbol:

    call printChar

    mov al, '|'
    call printChar

    inc si

    loop rowLoop

    ret

; =========================================================
; DRAW SEPARATOR
; =========================================================

drawSeparator:

    mov dl, 30
    call setColumn

    mov al, '-'
    mov cx, 7

separatorLoop:

    call printChar
    loop separatorLoop

    ret

; =========================================================
; PRINT CHARACTER
; =========================================================

printChar:

    mov ah, 09h
    mov bh, 0
    mov bl, 0Ah
    mov cx, 1
    int 10h

    mov ah, 03h
    mov bh, 0
    int 10h

    inc dl
    call setCursor

    ret

; =========================================================
; SET CURSOR POSITION
; =========================================================

setCursor:

    mov bh, 0
    mov ah, 02h
    int 10h

    ret

setColumn:

    mov dh, 0
    call setCursor
    ret

; =========================================================
; DRAW GAME OVER
; =========================================================

gameOverScreen:

    call drawScreen

    mov dh, 13
    mov dl, 34
    call setCursor

    mov dx, winText
    mov ah, 09h
    int 21h

    mov dl, [current]
    mov ah, 02h
    int 21h

    mov dh, 15
    mov dl, 25
    call setCursor

    mov dx, restartText
    mov ah, 09h
    int 21h

waitRestart:

    mov ah, 00h
    int 16h

    cmp al, 'r'
    je initialize

    cmp al, 'R'
    je initialize

    cmp al, 27
    je exitProgram

    jmp waitRestart

; =========================================================
; DRAW GAME DRAW
; =========================================================

drawGame:

    call drawScreen

    mov dh, 13
    mov dl, 35
    call setCursor

    mov dx, drawText
    mov ah, 09h
    int 21h

    mov dh, 15
    mov dl, 25
    call setCursor

    mov dx, restartText
    mov ah, 09h
    int 21h

    jmp waitRestart

; =========================================================
; INSTRUCTIONS
; =========================================================

instructionText db 'Select a position using keys 1-9$'

; =========================================================
; EXIT PROGRAM
; =========================================================

exitProgram:

    mov ax, 0003h
    int 10h

    mov ax, 4C00h
    int 21h
