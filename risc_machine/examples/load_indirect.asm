; Sum array in memory
; Memory:
; [100]=5
; [101]=10
; [102]=15
; Result R1 = 30

LOAD R0,#100     ; address pointer
LOAD R1,#0       ; sum
LOAD R2,#3       ; count

loop:
    CMP R2,#0
    JMP Z,done

    LOAD R3,[R0] ; load array value
    ADD R1,R1,R3

    ADD R0,R0,#1
    SUB R2,R2,#1

    JMP loop

done:
    HALT