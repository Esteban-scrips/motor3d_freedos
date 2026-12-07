
#ifndef OBJLOADER_H
#define OBJLOADER_H

#include "Model.h"

class OBJLoader
{
public:
    static int Load(const char *filename, Model &model);
};

#endif
