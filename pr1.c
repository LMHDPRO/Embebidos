/*
 * File:   pr1.c
 * Author: polit
 *
 * Created on 29 de agosto de 2025, 02:13 PM
 */

#include "configs.h"
#include "keypad.h"
#define _XTAL_FREQ 8000000
#define DISP LATD

#define D1 LATCbits.LC0
#define D2 LATCbits.LC6
#define D3 LATCbits.LC7
#define D4 LATAbits.LA0

#define BUZZ LATCbits.LC1
// SERVO en CCP1 (RC2)

#define O 0
#define P 10
#define E 11
#define N 12
#define R 13
#define DP 14

void MUX(void);
void beep(void);
void KEY(void);
void SERVO_Init(void);
void SERVO_Move(unsigned char angle);
void beep_open(void);
void beep_error(void);

char codes7[]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7C,0x07,0x7F,0x67, 0x73, 0x79, 0x37, 0x50, 0x80};
char dig1,dig2,dig3,dig4;
char count;

void main(void) {
    OSCCONbits.IRCF = 7;   // 8 MHz
    TRISD = OUT;
    TRISC = OUT;           // CCP1 (RC2) como salida
    ADCON1 = 0x0F;
    //TRISC = 0b11111011;
    TRISCbits.TRISC2 = 0;
    TRISAbits.TRISA0 = 0;
    count = 0;
    dig1 = 0;
    dig2 = 0;
    dig3 = 0;
    dig4 = 0;

    SERVO_Init();          // Inicializar PWM del servo
    
    while(1){
        for(int i=0; i<6; i++)
            MUX(); //40 ms
        KEY();
    }
    return;
}

void beep(){
    BUZZ = ON;
    __delay_ms(50);
    BUZZ = OFF;
}

void MUX(){
    DISP =codes7[dig1];
    D1 = ON;
    __delay_ms(10);
    D1 = OFF;
    DISP =codes7[dig2];
    D2 = ON;
    __delay_ms(10);
    D2 = OFF;
    DISP =codes7[dig3];
    D3 = ON;
    __delay_ms(10);
    D3 = OFF;
    DISP =codes7[dig4];
    D4 = ON;
    __delay_ms(10);
    D4 = OFF;
}

void KEY(){
    char key;
    key = getKey();
    if(key != ' '){
        // El beep() general que estaba aquí se ha quitado.

        switch(key){
            case '#': // Cuando se presiona '#' para verificar
                if(dig1==1 && dig2==2 && dig3==3 && dig4==4){
                    // --- 1. SONIDO DE ÉXITO ---
                    beep_open(); // Pitido largo para la contraseña correcta.
                    
                    // Password correcto
                    dig1 = O;
                    dig2 = P;
                    dig3 = E;
                    dig4 = N;

                    // Bucle para mostrar "OPEn"
                    for(int i=0; i<50; i++){
                        MUX();
                    }

                    SERVO_Move(90);      // abrir puerta
                    __delay_ms(2000);
                    SERVO_Move(0);       // cerrar puerta

                }else{
                    // --- 2. SONIDO DE ERROR ---
                    beep_error(); // 4 pitidos cortos para la contraseña incorrecta.

                    // Password incorrecto
                    dig1 = E;
                    dig2 = R;
                    dig3 = R;
                    dig4 = DP; 

                    // Bucle para mostrar "Err."
                     for(int i=0; i<25; i++){
                        MUX();
                    }
                }
                
                // Reset a 0000 DESPUÉS de mostrar el mensaje y sonar
                dig1 = 0; dig2 = 0; dig3 = 0; dig4 = 0;
                count = 0;
                break;

            default: // NÚMERO
                // --- 3. SONIDO PARA NÚMEROS ---
                beep(); // El beep simple ahora solo suena al presionar un número.
                
                switch(count){
                    case 0: dig1 = key - '0'; count++; break;
                    case 1: dig2 = key - '0'; count++; break;
                    case 2: dig3 = key - '0'; count++; break;
                    case 3: dig4 = key - '0'; count = 0; break; // Corregido para entrada cíclica
                }
                break;
        }
    }
}

// --- NUEVA FUNCIÓN: PITIDO LARGO PARA "OPEN" ---
void beep_open(){
    BUZZ = 1;
    __delay_ms(400); // Un pitido largo
    BUZZ = 0;
}

// --- NUEVA FUNCIÓN: 4 PITIDOS CORTOS PARA "ERROR" ---
void beep_error(){
    for(char i=0; i<4; i++){
        BUZZ = 1;
        __delay_ms(10);
        BUZZ = 0;
        __delay_ms(250);
    }
}

/* ================= SERVO CONTROL CORREGIDO ================= */

void SERVO_Init(void){
    TRISCbits.TRISC2 = 0;      // RC2 como salida
    CCP1CON = 0x0C;            // Modo PWM
    PR2 = 249;                 // Período de 20ms
    T2CON = 0b00000111;        // Prescaler 16, Timer2 ON
    
    // Posición inicial a 90° (1.5ms)
    CCPR1L = 23;               // 1.5ms pulse
    CCP1CONbits.DC1B = 3;
}

void SERVO_Move(unsigned char angle){
    unsigned int pulse_width;
    
    // CORRECCIÓN: Mapear ángulo 0-180° a pulso de 1000-2000?s (1-2ms)
    pulse_width = 1000 + (angle * 1000 / 180);  // 1000-2000?s (1-2ms)
    
    // Convertir a counts: 0.5?s por count ? dividir entre 0.5 = multiplicar por 2
    pulse_width = pulse_width * 2;  // 2000-4000 counts
    
    // Convertir a valor de registro (dividir entre 4)
    pulse_width = pulse_width / 4;  // 500-1000 para CCPR1L
    
    CCPR1L = (pulse_width >> 2);
    CCP1CONbits.DC1B = pulse_width & 0x03;
    
    __delay_ms(500);  // Tiempo para que el servo se mueva
}



