#ifndef KEYPAD_H
#define    KEYPAD_H

#include <xc.h>

char getKey(void);
int checkCols(void);
char checkRows(int col);

char map[4][4] = {
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

#endif    /* KEYPAD_H */