; Factorial
; 5! =120

LOAD R0,#7
LOAD R1,#1

loop:
    CMP R0,#0    ;Check if N==0
    JMP Z,done   ;If 0 we are done

    LOAD R2,R1
    LOAD R3,R0
    SUB R3,R3,#1

multiply:
    CMP R3,#0
    JMP Z,next
    ADD R1,R1,R2
    SUB R3,R3,#1
    JMP multiply

next:
    SUB R0,R0,#1
    JMP loop

done:
    HALT
