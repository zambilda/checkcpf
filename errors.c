#include "errors.h"

#if LANGUAGE == LANGUAGE_PT
const char msg_usage[]       = "uso: %s cpf [-q]\n";
const char msg_valid[]       = "%s: CPF válido\n";
const char msg_invalid[]     = "%s: CPF inválido (código %d)\n";
const char msg_too_short[]   = "\t[%d] muito curto: comprimento %zu, esperado %d\n";
const char msg_too_long[]    = "\t[%d] muito longo: comprimento %zu, esperado %d\n";
const char msg_non_numeric[] = "\t[%d] caractere não numérico '%c' na posição %d\n";
const char msg_wrong_digit[] = "\t[%d] dígito incorreto na posição %d: '%c', esperado '%d'\n";
const char msg_blacklisted[] = "\t[%d] CPF na lista de bloqueio\n";
#endif

#if LANGUAGE == LANGUAGE_EN
const char msg_usage[]       = "usage: %s cpf [-q]\n";
const char msg_valid[]       = "%s: valid CPF\n";
const char msg_invalid[]     = "%s: invalid CPF (code %d)\n";
const char msg_too_short[]   = "\t[%d] too short: length %zu, expected %d\n";
const char msg_too_long[]    = "\t[%d] too long: length %zu, expected %d\n";
const char msg_non_numeric[] = "\t[%d] non-numeric character '%c' at position %d\n";
const char msg_wrong_digit[] = "\t[%d] wrong digit at position %d: '%c', expected '%d'\n";
const char msg_blacklisted[] = "\t[%d] CPF is blocklisted\n";
#endif

