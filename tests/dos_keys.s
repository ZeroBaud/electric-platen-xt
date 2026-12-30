# Presses keys in the real EP.EXE for dos_check.py. Stays in memory, reads KEYS.BIN (4 bytes a step: make code of Ctrl or Alt or 0, make code
# of the key, wait in 1/100 seconds) and starts after the seconds given as "KEYS SS NN"; NN: looks at the screen every so many 1/100 seconds.
# After the last step it writes TIMES.BIN: for every step when the screen changed first and last (two words), then the screen (4000 bytes).
.intel_syntax noprefix
.code16
.arch i8086, jumps
.globl _start
_start: jmp setup
.set MAXSTEPS, 400
old8: .long 0
indos: .long 0
divacc: .word 0
step: .word 0
steps: .word 0
since: .word 0            # ticks since the current key
state: .byte 0            # 0 = waiting to start, 1 = running, 2 = finished, 3 = written
busy: .byte 0
lookevery: .word 1
untillook: .word 1
startwait: .word 0
relcount: .byte 0
fname: .asciz "C:\\TIMES.BIN"
savess: .word 0
savesp: .word 0
tick:
  push ax
  push cx
  push dx
  push bx
  push bp
  push si
  push di
  push ds
  push es
  push cs
  pop ds
  cld
  cmp byte ptr state, 0
  jne 1f
  dec word ptr startwait
  jnz chain
  mov byte ptr state, 1
  call snapshot
  call press
  jmp chain
1: cmp byte ptr state, 1
  jne fin
  inc word ptr since
  mov bx, step
  shl bx, 1
  shl bx, 1
  mov al, [keys+bx]
  or al, al
  jz 7f
  cmp word ptr since, 10
  jne 8f
  mov al, [keys+bx+1]     # now the key that goes with the modifier
  call sendkey
8: cmp word ptr since, 30
  jne 7f
  mov al, [keys+bx]
  or al, 0x80
  call sendkey            # let go of the modifier last
7: cmp word ptr since, 15   # let go of the key 20 ms after pressing it
  jne 2f
  call release
2: dec word ptr untillook
  jnz 6f
  mov ax, lookevery
  mov untillook, ax
  call compare
6:
  mov bx, step
  shl bx, 1
  shl bx, 1
  mov ax, [keys+bx+2]
  cmp word ptr since, ax
  jb chain
  inc word ptr step
  mov ax, step
  cmp ax, steps
  jae 3f
  call press
  jmp chain
3: mov byte ptr state, 2
  jmp chain
fin: cmp byte ptr state, 2
  jne chain
  les bx, indos
  cmp byte ptr es:[bx], 0
  jne chain
  mov byte ptr state, 3
  call writefile
chain:
  mov ax, 11932
  add divacc, ax
  jc 4f
  mov al, 0x20
  out 0x20, al
  pop es
  pop ds
  pop di
  pop si
  pop bp
  pop bx
  pop dx
  pop cx
  pop ax
  iret
4: pop es
  pop ds
  pop di
  pop si
  pop bp
  pop bx
  pop dx
  pop cx
  pop ax
  jmp dword ptr cs:[old8]
sendkey:                  # al = scan code, through the keyboard controller
  push ax
  mov al, 0xD2
  out 0x64, al
  pop ax
  out 0x60, al
  ret
press:
  mov word ptr since, 0
  mov bx, step
  shl bx, 1
  shl bx, 1
  mov word ptr [times+bx], 0
  mov word ptr [times+bx+2], 0
  mov al, [keys+bx]
  or al, al
  jnz sendkey             # the modifier first; its key follows on the next tick
  mov al, [keys+bx+1]
  jmp sendkey
release:
  mov bx, step
  shl bx, 1
  shl bx, 1
  mov al, [keys+bx+1]
  or al, 0x80
  jmp sendkey
snapshot:
  push ds
  push cs
  pop es
  mov di, offset copy
  mov ax, 0xB800
  mov ds, ax
  xor si, si
  mov cx, 2000
  rep movsw
  pop ds
  ret
compare:
  mov ax, 0xB800
  mov es, ax
  mov si, offset copy
  xor di, di
  mov cx, 2000
  repe cmpsw
  je 9f
  mov bx, step
  shl bx, 1
  shl bx, 1
  mov ax, since
  cmp word ptr [times+bx], 0
  jne 8f
  mov [times+bx], ax
8: mov [times+bx+2], ax
  call snapshot
9: ret
writefile:
  mov savess, ss
  mov savesp, sp
  mov ax, cs
  cli
  mov ss, ax
  mov sp, offset stacktop
  sti
  mov ah, 0x51
  int 0x21
  push bx
  mov bx, cs
  mov ah, 0x50
  int 0x21
  mov ah, 0x3C
  xor cx, cx
  mov dx, offset fname
  int 0x21
  mov bx, ax
  mov cx, steps
  shl cx, 1
  shl cx, 1
  mov dx, offset times
  mov ah, 0x40
  int 0x21
  mov cx, 4000
  mov dx, offset copy
  mov ah, 0x40
  int 0x21
  mov ah, 0x3E
  int 0x21
  pop bx
  mov ah, 0x50
  int 0x21
  cli
  mov ss, savess
  mov sp, savesp
  sti
  ret
copy: .space 4000
keys: .space MAXSTEPS*4
times: .space MAXSTEPS*4
.space 256
stacktop:
.align 16
setup:
  mov ax, 0x3D00
  mov dx, offset kname
  int 0x21
  jc bad
  mov bx, ax
  mov ah, 0x3F
  mov cx, MAXSTEPS*4
  mov dx, offset keys
  int 0x21
  shr ax, 1
  shr ax, 1
  mov steps, ax
  mov ah, 0x3E
  int 0x21
  xor ax, ax              # start delay in whole seconds from the command line: two digits
  mov al, ds:[0x82]
  sub al, 48
  mov cl, 10
  mul cl
  mov cl, ds:[0x83]
  sub cl, 48
  xor ch, ch
  add ax, cx
  mov cx, 100
  mul cx
  mov startwait, ax
  mov al, ds:[0x85]       # look at the screen every this many ticks: two digits
  sub al, 48
  mov cl, 10
  mul cl
  mov cl, ds:[0x86]
  sub cl, 48
  xor ch, ch
  add ax, cx
  mov lookevery, ax
  mov untillook, ax
  mov ah, 0x34
  int 0x21
  mov word ptr indos, bx
  mov word ptr [indos+2], es
  mov ax, 0x3508
  int 0x21
  mov word ptr old8, bx
  mov word ptr [old8+2], es
  cli
  mov ax, 0x2508
  mov dx, offset tick
  int 0x21
  mov al, 0x36            # 100 interrupts a second; DOS still gets its usual 18.2
  out 0x43, al
  mov ax, 11932
  out 0x40, al
  mov al, ah
  out 0x40, al
  sti
  mov dx, offset setup
  int 0x27
bad: mov dx, offset msg
  mov ah, 9
  int 0x21
  mov ax, 0x4C01
  int 0x21
kname: .asciz "KEYS.BIN"
msg: .ascii "no KEYS.BIN\r\n$"
