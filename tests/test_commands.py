import unittest
from pathlib import Path
from host_support import compile_run, function

ROOT = Path(__file__).resolve().parents[1]


class CommandTests(unittest.TestCase):
    def test_multiple_connections_enable_disable_and_failure(self):
        compile_run('''
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
typedef enum { DISABLE = 0, ENABLE = 1 } FunctionalState;
static char sent[64];
static bool reply = true;
bool ESP8266_Cmd(char *cmd, char *first, char *second, unsigned wait) {
    assert(strcmp(first, "OK") == 0 && second == NULL && wait == 500);
    strcpy(sent, cmd);
    return reply;
}
''' + function(ROOT / 'firmware/HARDWARE/ESP8266/esp8266.c',
               'ESP8266_Enable_MultipleId') + '''
int main(void) {
    assert(ESP8266_Enable_MultipleId(ENABLE));
    assert(strcmp(sent, "AT+CIPMUX=1") == 0);
    assert(ESP8266_Enable_MultipleId(DISABLE));
    assert(strcmp(sent, "AT+CIPMUX=0") == 0);
    reply = false;
    assert(!ESP8266_Enable_MultipleId(ENABLE));
    return 0;
}
''')


if __name__ == '__main__':
    unittest.main()
