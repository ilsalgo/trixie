#pragma once
#define PET_NAME "Trixie"
// Il nome si scrive in include/owner.h (ignorato da git): #define PET_OWNER_NAME "Nome"
// Solo lettere senza accenti: il carattere usato a schermo non le contiene.
#if __has_include("owner.h")
#include "owner.h"
#endif
#ifndef PET_OWNER_NAME
#define PET_OWNER_NAME ""
#endif
