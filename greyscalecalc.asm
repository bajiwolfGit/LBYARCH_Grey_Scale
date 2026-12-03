section .data
    grey dd 255.0
section .text


global greyscalecalc
greyscalecalc:
    
    mulss xmm0, [grey]
    CVTSS2SI eax, xmm0
    ret