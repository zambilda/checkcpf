#include "errors.h"

#if LANGUAGE == LANGUAGE_PT
const char musage[] = "uso: %s cpf [-q | -v]\n";
const char mval[]   = "%s: CPF válido\n";
const char mnval[]  = "%s: CPF inválido (código %d)\n";
const char mts[]    = "\t[%d] muito curto: comprimento %zu, esperado %d\n";
const char mtl[]    = "\t[%d] muito longo: comprimento %zu, esperado %d\n";
const char mhnnc[]  = "\t[%d] caractere não numérico '%c' na posição %d\n";
const char mud[]    = "\t[%d] dígito incorreto na posição %d: '%c', esperado '%d'\n";
const char mbl[]    = "\t[%d] CPF na lista de bloqueio\n";
const char wsmv[]   = "\t[%d] dígitos verificadores não conferidos\n";
#endif

#if LANGUAGE == LANGUAGE_EN
const char musage[] = "usage: %s cpf [-q | -v]\n";
const char mval[]   = "%s: valid CPF\n";
const char mnval[]  = "%s: invalid CPF (code %d)\n";
const char mts[]    = "\t[%d] too short: length %zu, expected %d\n";
const char mtl[]    = "\t[%d] too long: length %zu, expected %d\n";
const char mhnnc[]  = "\t[%d] non-numeric character '%c' at position %d\n";
const char mud[]    = "\t[%d] wrong digit at position %d: '%c', expected '%d'\n";
const char mbl[]    = "\t[%d] CPF is blocklisted\n";
const char wsmv[]   = "\t[%d] check digits not verified\n";
#endif

