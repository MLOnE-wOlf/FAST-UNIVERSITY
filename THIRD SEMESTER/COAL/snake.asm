
; =========================================================
; SNAKE GAME - 8086 ASSEMBLY LANGUAGE
; Assembler : NASM
; Emulator  : DOSBox
; Format    : COM
; Architecture: Intel 8086
; =========================================================

bits 16
org 100h

; ---------------------------------------------------------
; LONG CONDITIONAL JUMP MACROS
; These prevent "short jump out of range" errors.
; ---------------------------------------------------------

%macro JE_FAR 1
    jne %%skip
    jmp near %1
%%skip:
%endmacro

%macro JNE_FAR 1
    je %%skip
    jmp near %1
%%skip:
%endmacro

%macro JZ_FAR 1
    jnz %%skip
    jmp near %1
%%skip:
%endmacro

%macro JNZ_FAR 1
    jz %%skip
    jmp near %1
%%skip:
%endmacro

%macro JB_FAR 1
    jae %%skip
    jmp near %1
%%skip:
%endmacro

%macro JAE_FAR 1
    jb %%skip
    jmp near %1
%%skip:
%endmacro

%macro JA_FAR 1
    jbe %%skip
    jmp near %1
%%skip:
%endmacro

; ---------------------------------------------------------
; DATA
; ---------------------------------------------------------

start:
    jmp initialize

snakeX      times 100 db 0
snakeY      times 100 db 0

snakeLen    db 5
foodX       db 20
foodY       db 10

direction   db 1
; 0 = UP
; 1 = RIGHT
; 2 = DOWN
; 3 = LEFT

score       db 0
gameOver    db 0
exitFlag    db 0

oldTailX    db 0
oldTailY    db 0

tempChar    db 0
tempAttr    db 0
tempTens    db 0
tempOnes    db 0

scoreText   db 'SCORE:',0
gameOverText db 'GAME OVER!$'
restartText db 'Press R to Restart or ESC to Exit$'

; =========================================================
; INITIALIZE GAME
; =========================================================

initialize:

    push cs
    pop ds

    cld

    mov ax, 0003h
    int 10h

    mov ax, 0B800h
    mov es, ax

    mov byte [snakeLen], 5
    mov byte [direction], 1
    mov byte [score], 0
    mov byte [gameOver], 0
    mov byte [exitFlag], 0

    ; Initial snake position

    mov byte [snakeX], 40
    mov byte [snakeX+1], 39
    mov byte [snakeX+2], 38
    mov byte [snakeX+3], 37
    mov byte [snakeX+4], 36

    mov byte [snakeY], 12
    mov byte [snakeY+1], 12
    mov byte [snakeY+2], 12
    mov byte [snakeY+3], 12
    mov byte [snakeY+4], 12

    call drawBorder
    call makeFood

; =========================================================
; MAIN GAME LOOP
; =========================================================

gameLoop:

    call checkKeyboard

    cmp byte [exitFlag], 1
    JE_FAR exitProgram

    call moveSnake
    call checkCollision

    cmp byte [gameOver], 1
    JE_FAR gameOverScreen

    call checkFood
    call drawScreen
    call delay

    jmp near gameLoop

; =========================================================
; KEYBOARD INPUT
; =========================================================

checkKeyboard:

    mov ah, 01h
    int 16h

    jz keyboardDone

    mov ah, 00h
    int 16h

    cmp al, 27
    JE_FAR escapeKey

    cmp ah, 48h
    JE_FAR keyUp

    cmp ah, 50h
    JE_FAR keyDown

    cmp ah, 4Dh
    JE_FAR keyRight

    cmp ah, 4Bh
    JE_FAR keyLeft

keyboardDone:
    ret

escapeKey:
    mov byte [exitFlag], 1
    ret

keyUp:
    cmp byte [direction], 2
    JE_FAR keyboardDone

    mov byte [direction], 0
    ret

keyRight:
    cmp byte [direction], 3
    JE_FAR keyboardDone

    mov byte [direction], 1
    ret

keyDown:
    cmp byte [direction], 0
    JE_FAR keyboardDone

    mov byte [direction], 2
    ret

keyLeft:
    cmp byte [direction], 1
    JE_FAR keyboardDone

    mov byte [direction], 3
    ret

; =========================================================
; MOVE SNAKE
; =========================================================

moveSnake:

    ; Save previous tail position

    xor cx, cx
    mov cl, [snakeLen]

    mov si, cx
    dec si

    mov al, [snakeX+si]
    mov [oldTailX], al

    mov al, [snakeY+si]
    mov [oldTailY], al

    ; Move body segments

    mov si, cx
    dec si

shiftBody:

    mov al, [snakeX+si-1]
    mov [snakeX+si], al

    mov al, [snakeY+si-1]
    mov [snakeY+si], al

    dec si
    jnz shiftBody

    ; Move head

    cmp byte [direction], 0
    JE_FAR moveUp

    cmp byte [direction], 1
    JE_FAR moveRight

    cmp byte [direction], 2
    JE_FAR moveDown

    jmp near moveLeft

moveUp:
    dec byte [snakeY]
    ret

moveRight:
    inc byte [snakeX]
    ret

moveDown:
    inc byte [snakeY]
    ret

moveLeft:
    dec byte [snakeX]
    ret

; =========================================================
; COLLISION DETECTION
; =========================================================

checkCollision:

    ; Wall collision

    cmp byte [snakeX], 1
    JB_FAR collisionDetected

    cmp byte [snakeX], 78
    JA_FAR collisionDetected

    cmp byte [snakeY], 2
    JB_FAR collisionDetected

    cmp byte [snakeY], 22
    JA_FAR collisionDetected

    ; Self collision

    xor cx, cx
    mov cl, [snakeLen]

    mov si, 1

checkBody:

    cmp si, cx
    JAE_FAR collisionDone

    mov al, [snakeX]
    cmp al, [snakeX+si]
    JNE_FAR nextBody

    mov al, [snakeY]
    cmp al, [snakeY+si]
    JE_FAR collisionDetected

nextBody:

    inc si
    jmp near checkBody

collisionDone:
    ret

collisionDetected:
    mov byte [gameOver], 1
    ret

; =========================================================
; CHECK FOOD
; =========================================================

checkFood:

    mov al, [snakeX]
    cmp al, [foodX]
    JNE_FAR foodDone

    mov al, [snakeY]
    cmp al, [foodY]
    JNE_FAR foodDone

    ; Maximum snake length = 100

    cmp byte [snakeLen], 100
    JAE_FAR foodDone

    xor cx, cx
    mov cl, [snakeLen]

    mov si, cx

    ; Add new tail segment

    mov al, [oldTailX]
    mov [snakeX+si], al

    mov al, [oldTailY]
    mov [snakeY+si], al

    inc byte [snakeLen]

    ; Increase score

    cmp byte [score], 99
    JAE_FAR scoreDone

    inc byte [score]

scoreDone:

    call makeFood

foodDone:
    ret

; =========================================================
; GENERATE FOOD
; =========================================================

makeFood:

foodAgain:

    ; Generate X coordinate (1-78)

    mov ah, 00h
    int 1Ah

    mov ax, dx
    xor dx, dx

    mov bx, 78
    div bx

    inc dl
    mov [foodX], dl

    ; Generate Y coordinate (2-22)

    mov ah, 00h
    int 1Ah

    mov ax, dx
    xor dx, dx

    mov bx, 21
    div bx

    add dl, 2
    mov [foodY], dl

    ; Check whether food overlaps snake

    xor cx, cx
    mov cl, [snakeLen]

    mov si, 0

foodCheck:

    cmp si, cx
    JAE_FAR foodReady

    mov al, [foodX]
    cmp al, [snakeX+si]
    JNE_FAR nextFoodCheck

    mov al, [foodY]
    cmp al, [snakeY+si]
    JE_FAR foodAgain

nextFoodCheck:

    inc si
    jmp near foodCheck

foodReady:
    ret

; =========================================================
; DRAW SCREEN
; =========================================================

drawScreen:

    ; Clear playing area

    mov dh, 2

clearRows:

    mov dl, 1

clearColumns:

    mov al, ' '
    mov bl, 07h

    call writeCell

    inc dl

    cmp dl, 79
    JB_FAR clearColumns

    inc dh

    cmp dh, 23
    JB_FAR clearRows

    ; Draw score label

    mov si, scoreText

    mov dh, 0
    mov dl, 1
    mov bl, 0Fh

    call writeText

    ; Convert score into two digits

    mov al, [score]
    xor ah, ah

    mov bl, 10
    div bl

    add al, '0'
    mov [tempTens], al

    mov al, ah
    add al, '0'
    mov [tempOnes], al

    ; Draw tens

    mov dh, 0
    mov dl, 8

    mov al, [tempTens]
    mov bl, 0Fh

    call writeCell

    ; Draw ones

    mov dl, 9

    mov al, [tempOnes]
    mov bl, 0Fh

    call writeCell

    ; Draw snake

    xor cx, cx
    mov cl, [snakeLen]

    mov si, 0

drawSnakeLoop:

    mov dh, [snakeY+si]
    mov dl, [snakeX+si]

    cmp si, 0
    JNE_FAR bodyCharacter

    mov al, '@'
    mov bl, 0Ah

    jmp near drawSnakePart

bodyCharacter:

    mov al, 'o'
    mov bl, 02h

drawSnakePart:

    call writeCell

    inc si
    loop drawSnakeLoop

    ; Draw food

    mov dh, [foodY]
    mov dl, [foodX]

    mov al, '*'
    mov bl, 0Ch

    call writeCell

    ret

; =========================================================
; DRAW BORDER
; =========================================================

drawBorder:

    ; Horizontal borders

    mov dl, 0

borderHorizontal:

    mov dh, 1
    mov al, '#'
    mov bl, 0Bh

    call writeCell

    mov dh, 23
    mov al, '#'
    mov bl, 0Bh

    call writeCell

    inc dl

    cmp dl, 80
    JB_FAR borderHorizontal

    ; Vertical borders

    mov dh, 2

borderVertical:

    mov dl, 0
    mov al, '#'
    mov bl, 0Bh

    call writeCell

    mov dl, 79
    mov al, '#'
    mov bl, 0Bh

    call writeCell

    inc dh

    cmp dh, 23
    JB_FAR borderVertical

    ret

; =========================================================
; WRITE CHARACTER TO VIDEO MEMORY
;
; DH = ROW
; DL = COLUMN
; AL = CHARACTER
; BL = COLOR
; =========================================================

writeCell:

    mov [tempChar], al
    mov [tempAttr], bl

    ; Calculate row * 160

    mov al, 160
    mul dh

    mov di, ax

    ; Calculate column * 2

    xor ax, ax
    mov al, dl

    shl ax, 1

    add di, ax

    ; Write character and color

    mov al, [tempChar]
    mov ah, [tempAttr]

    mov [es:di], ax

    ret

; =========================================================
; WRITE TEXT
;
; SI = TEXT ADDRESS
; DH = ROW
; DL = COLUMN
; BL = COLOR
; =========================================================

writeText:

nextText:

    lodsb

    cmp al, 0
    JE_FAR textDone

    call writeCell

    inc dl

    jmp near nextText

textDone:
    ret

; =========================================================
; GAME SPEED
; =========================================================

delay:

    push cx
    push dx

    mov dx, 2

delayOuter:

    mov cx, 0FFFFh

delayInner:

    loop delayInner

    dec dx

    jnz delayOuter

    pop dx
    pop cx

    ret

; =========================================================
; GAME OVER SCREEN
; =========================================================

gameOverScreen:

    ; Position cursor

    mov dh, 12
    mov dl, 34
    mov bh, 0

    mov ah, 02h
    int 10h

    ; Display GAME OVER

    mov dx, gameOverText
    mov ah, 09h

    int 21h

    ; Position cursor

    mov dh, 14
    mov dl, 23
    mov bh, 0

    mov ah, 02h
    int 10h

    ; Display restart message

    mov dx, restartText
    mov ah, 09h

    int 21h

waitRestart:

    mov ah, 00h
    int 16h

    cmp al, 'r'
    JE_FAR initialize

    cmp al, 'R'
    JE_FAR initialize

    cmp al, 27
    JE_FAR exitProgram

    jmp near waitRestart

; =========================================================
; EXIT PROGRAM
; =========================================================

exitProgram:

    mov ax, 0003h
    int 10h

    mov ax, 4C00h
    int 21h

