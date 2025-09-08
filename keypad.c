#include "keypad.h"

char getKey(){
    char tecla;
    int col;
    TRISB = 0x0F; //Parte Alta Salida-Parte Baja Entrada
    LATB = 0x0F; //Manda ceros en las filas del key pad
    col = checkCols();
    TRISB = 0xF0; //Parte Alta Entrada-Parte Baja Salida
    LATB = 0xF0; //Manda ceros en las columnas del key pad
    tecla = checkRows(col);
    return tecla;
}

int checkCols(){
     int col=4;
     if(PORTBbits.RB0==0){
          col = 0;
     }else if(PORTBbits.RB1==0){
          col = 1;
     }else if(PORTBbits.RB2==0){
          col = 2;
     }else if(PORTBbits.RB3==0){
          col = 3;
     }
    return col;
}

char checkRows(int col){
     char tecla;
     if(col==4){
          tecla = ' ';
     }else{
          tecla = map[0][col];
     if(PORTBbits.RB4==0){
          tecla = map[0][col];
     }else if(PORTBbits.RB5==0){
          tecla = map[1][col];
     }else if(PORTBbits.RB6==0){
          tecla = map[2][col];
     }else if(PORTBbits.RB7==0){
          tecla = map[3][col];
        }
    }
    return tecla;
}
