; Sum numbers from 1 to N
; Output:
;   R1 = sum

LOAD R0,#5       ; N
LOAD R1,#0       ; sum
LOAD R2,#1       ; current

loop:
    CMP R2,R0
    JMP Z,done

    ADD R1,R1,R2
    ADD R2,R2,#1

    JMP loop

done:
    ADD R1,R1,R0  ; add final N
    HALT