
#include "main.h"

extern Uart uartUsb;

char HexDigito(uint8_t val) {
    val &= 0x0F;
    return (val < 10) ? ('0' + val) : ('A' + (val - 10));
}

uint8_t IntATexto(uint16_t num, char* buf) {
    if (num == 0) {
        buf[0] = '0';
        return 1;
    }
    char temp[6];
    uint8_t i = 0;
    while (num > 0) {
        temp[i++] = '0' + (num % 10);
        num /= 10;
    }
    for (uint8_t j = 0; j < i; j++) {
        buf[j] = temp[i - 1 - j];
    }
    return i;
}

void EnviarTrama(const char* payload) {
    char trama[32];
    uint8_t chk = 0;
    uint8_t i = 0;

    trama[i++] = '$';
    while (*payload) {
        chk ^= (uint8_t)(*payload);
        trama[i++] = *payload++;
    }
    trama[i++] = '*';
    trama[i++] = HexDigito(chk >> 4);
    trama[i++] = HexDigito(chk);
    trama[i++] = '\n';
    trama[i]   = '\0';

    uartUsb.Transmit(trama);
}

// del LPC845 A QT
void EnviarVelocidad(uint16_t kmh) {
    char p[16] = "VEL,";
    uint8_t len = IntATexto(kmh, p + 4);
    p[4 + len] = '\0';
    EnviarTrama(p);
}

void EnviarRpm(uint16_t rpm) {
    char p[16] = "RPM,";
    uint8_t len = IntATexto(rpm, p + 4);
    p[4 + len] = '\0';
    EnviarTrama(p);
}

void EnviarCombustible(uint8_t porc, uint8_t estado) {
    char p[20] = "COMB,";
    uint8_t i = 5;
    i += IntATexto(porc, p + i);
    p[i++] = ',';
    p[i++] = '0' + estado;
    p[i]   = '\0';
    EnviarTrama(p);
}

void EnviarMarcha(char marcha) { // 'R', 'N', '1', '2', '3', '4'
    char p[8] = { 'M', 'A', 'R', ',', marcha, '\0' };
    EnviarTrama(p);
}

//LEE DE QT

void LeerQt(bool& motorEncendido, bool& cruceroActivo) {
    static char rx[32];
    if (uartUsb.RxMensaje(rx, 31) != nullptr) {
        // Verifica "$PWR,X"
        if (rx[0] == '$' && rx[1] == 'P' && rx[2] == 'W' && rx[3] == 'R' && rx[4] == ',') {
            motorEncendido = (rx[5] == '1');
            EnviarTrama(motorEncendido ? "PWR,1" : "PWR,0");
        }
        // Verifica "$CRU,X"
        else if (rx[0] == '$' && rx[1] == 'C' && rx[2] == 'R' && rx[3] == 'U' && rx[4] == ',') {
            cruceroActivo = (rx[5] == '1');
            EnviarTrama(cruceroActivo ? "CRU,1" : "CRU,0");
        }
    }
}
