; imgCvtGrayFloatToInt.asm
; Converts a single-precision float grayscale image (0.0 - 1.0)
; into a uint8 grayscale image (0 - 255) using  i = f * 255.

bits 64
default rel                     ; RIP-relative addressing (needed on x64)

section .data
    scale   dd 255.0            ; single-precision constant 255.0

section .text


%ifidn __OUTPUT_FORMAT__, macho64
global _imgCvtGrayFloatToInt
_imgCvtGrayFloatToInt:
%else
global imgCvtGrayFloatToInt
imgCvtGrayFloatToInt:
%endif

; ---- move arguments into common registers --------------------------
%ifidn __OUTPUT_FORMAT__, win64
    ; Windows x64: height=ecx, width=edx, in=r8, out=r9
    mov     r10d, ecx
    mov     r11d, edx
%else
    ; System V (Linux/Mac): height=edi, width=esi, in=rdx, out=rcx
    mov     r10d, edi
    mov     r11d, esi
    mov     r8,  rdx
    mov     r9,  rcx
%endif

; ---- total pixel count = height * width ----------------------------
    imul    r10, r11            ; r10 = number of pixels
    test    r10, r10
    jle     done                ; nothing to do for empty image

    movss   xmm1, [scale]       ; xmm1 = 255.0 (loaded once)

convert_loop:
    movss   xmm0, [r8]          ; xmm0 = f (current float pixel)
    mulss   xmm0, xmm1          ; xmm0 = f * 255.0
    cvtss2si eax, xmm0          ; eax  = round-to-nearest integer

    
    cmp     eax, 0
    jge     not_neg
    xor     eax, eax
not_neg:
    cmp     eax, 255
    jle     store
    mov     eax, 255
store:
    mov     [r9], al            ; store one byte (uint8)

    add     r8, 4               ; next float  (4 bytes)
    inc     r9                  ; next uint8  (1 byte)
    dec     r10
    jnz     convert_loop

done:
    ret
