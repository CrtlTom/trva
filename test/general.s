label1:
    jal x1 x0 label2
    add x0 x0 x1
label2:
    addi x5 x28 0b00111
    lhu x21 x8 10
    sh x12 x20 0b110
    beq x0 x0 label1
    auipc x12 x0 0x12345000
