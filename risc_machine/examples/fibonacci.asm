; Fibonacci
; Calculate first N Fibonacci numbers
; Input:
;   R0 = count
;
; Output:
;   R1 = Fibonacci(N)

; Calculate Fib(10)
LOAD R0,#10

; fib(0)=0
LOAD R1,#0

; fib(1)=1
LOAD R2,#1

; counter
LOAD R3,#0

loop:
    CMP R3,R0
    JMP Z,done

    ; R4 = R1 + R2
    ADD R4,R1,R2

    ; shift values
    LOAD R1,R2
    LOAD R2,R4

    ; counter++
    ADD R3,R3,#1

    JMP loop

done:
    HALT