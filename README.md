# Calculator

## About
An cli ( for now ) calculator with propper grammer rules.

## Goal
* Learn how language grammer works and is implimented.
* Prove that most simple things can be hard to impliment.

## Implimentaion
### Grammer
``` ebnf
expression  = operand, operation, operand ;
operand     = positive integer | expression ;

operation       = addition | subtraction | multiplication | division ;
addition        = "+" ;
subtraction     = "-" ;
multiplication  = "*" ;
division        = "/" ;

digit excluding zero    = "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9" ;
digit                   = "0" | digit excluding zero ;
positive integer        = digit excluding zero, { digit } ;
```