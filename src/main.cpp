
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <dos.h>
#include <math.h>
#include <string.h>
#include "engine/OBJLoader.h"
#include "engine/ModelRenderer.h"
#include "engine/Renderer.h"
#include "engine/Camera.h"
#include "engine/BlockWorld.h"
#include "engine/WorldFile.h"
#include "graphics/ZBuffer.h"
#include "graphics/TextureManager.h"
#include "platform/Mouse.h"
#include "platform/Video.h"
#include "engine/Collision.h"
static TextureManager textureManager;
// ------------------------------------------------------------
// Fuente 3x5 para el contador FPS
// ------------------------------------------------------------
// ------------------------------------------------------------
// Archivos de texturas
// El orden determina el ID de cada textura
// ------------------------------------------------------------

static const char *textureFiles[] =
{
    "grass.pcx",    // 0
    "glass.pcx",    // 1
    "hoja.pcx",     // 2
    "regrbl.pcx",   // 3
    "stonek.pcx",   // 4
    "stone.pcx",    // 5
    "wood.pcx",     // 6

    "arir.pcx",     // 7
    "bb1.pcx",      // 8
    "bb2.pcx",      // 9
    "bb.pcx",       // 10
    "bcian.pcx",    // 11
    "bg1.pcx",      // 12
    "bg2.pcx",      // 13
    "bgl.pcx",      // 14
    "bgo.pcx",      // 15
    "bmage.pcx",    // 16
    "boran.pcx",    // 17
    "bpink.pcx",    // 18
    "bpurp.pcx",    // 19
    "bred.pcx",     // 20
    "bro.pcx",      // 21
    "bw.pcx",       // 22
    "byell.pcx",    // 23
    "brick.pcx",    // 24
    "dirg.pcx",     // 25
    "dirt.pcx",      // 26
    "hojabr.pcx",   // 27
    "hojar.pcx",    // 28
    "hojay.pcx",    // 29
    "solu.pcx",     // 30
    "stoneb.pcx",   // 31
    "stonel.pcx",   // 32
    "tablab.pcx",   // 33
    "tabla.pcx",    // 34
    "tablaw.pcx",   // 35
    "woodb.pcx",    // 36
    "woodw.pcx",    // 37
    "wime.pcx" ,     // 38
    "arir2.pcx",     // 39
    "arir3.pcx",     // 40
    "ldig.pcx",     // 41
	"lbri.pcx",     // 42
	"lston.pcx",    // 43
	"lstok.pcx",    // 44
	
	"lbb1.pcx",    //45
	"lbb2.pcx",    //46
	"lbb.pcx",    //47
	"lbbro.pcx",    //48
	"lbcia.pcx",    //49
	"lbg1.pcx",    //50
	"lbg2.pcx",    //51
	"lbgl.pcx",    //52
	"lbgo.pcx",    //53
	"lbmag.pcx",    //54
	"lbora.pcx",    //55
	"lbpin.pcx",    //56
	"lbpur.pcx",    //57
	"lbred.pcx",    //58
	"lbw.pcx",    //59
	"lbyel.pcx",    //60
	"woolb.pcx",//61
	"wool.pcx",//62
	"woolw.pcx",//63
	"lwoob.pcx",//64
	"lwood.pcx",//65
	"lwoow.pcx",//66
	"st.pcx",//67
	"stw.pcx",//68
	"stb.pcx",//69
	"hojro.pcx",//70
	"lglas.pcx",//71
};

#define TEXTURE_FILE_COUNT \
    (sizeof(textureFiles) / sizeof(textureFiles[0]))

static unsigned char GetGlyphRow(char c, int row)
{
    static const unsigned char digits[10][5] =
    {
        {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
        {7,1,7,1,7}, {5,5,7,1,1}, {7,4,7,1,7},
        {7,4,7,5,7}, {7,1,1,1,1}, {7,5,7,5,7},
        {7,5,7,1,7}
    };

    static const unsigned char letters[26][5] =
    {
        {2,5,7,5,5}, {6,5,6,5,6}, {3,4,4,4,3},
        {6,5,5,5,6}, {7,4,6,4,7}, {7,4,6,4,4},
        {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
        {1,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7},
        {5,7,7,5,5}, {5,7,7,7,5}, {2,5,5,5,2},
        {6,5,6,4,4}, {2,5,5,3,1}, {6,5,6,5,5},
        {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
        {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5},
        {5,5,2,2,2}, {7,1,2,4,7}
    };

    static const unsigned char colon[5] = {0,2,0,2,0};
    static const unsigned char dash[5] = {0,0,7,0,0};

    if (row < 0 || row >= 5)
        return 0;

    if (c >= '0' && c <= '9')
        return digits[c - '0'][row];

    if (c >= 'a' && c <= 'z')
        c = (char)(c - 'a' + 'A');

    if (c >= 'A' && c <= 'Z')
        return letters[c - 'A'][row];

    if (c == ':')
        return colon[row];

    if (c == '-')
        return dash[row];

    if (c == '>')
        return (row == 2) ? 6 : 0;

    return 0;
}



static void DrawText(
    Renderer &renderer,
    int x,
    int y,
    const char *text,
    unsigned char color
)
{
    int i;
    int row;
    int col;

    for (i = 0; text[i] != 0; i++)
    {
        for (row = 0; row < 5; row++)
        {
            unsigned char bits;

            bits = GetGlyphRow(text[i], row);

            for (col = 0; col < 3; col++)
            {
                if (bits & (4 >> col))
                {
                    renderer.PutPixel(
                        x + i * 4 + col,
                        y + row,
                        color
                    );
                }
            }
        }
    }
}


static void DrawCommandLine(
    Renderer &renderer,
    const char *commandBuffer,
    int commandLength,
    int consoleActive,
    const char *consoleMessage
)
{
    int x;
    int y;
    int i;
    int start;

    if (!consoleActive)
        return;

    /* Fondo de la línea de comandos */
    for (y = 108; y < 125; y++)
    {
        for (x = 0; x < 200; x++)
            renderer.PutPixel(x, y, UI_BLACK_INDEX);
    }

    /* Borde superior */
    for (x = 0; x < 200; x++)
        renderer.PutPixel(x, 108, UI_YELLOW_INDEX);

    /* Mostrar mensaje temporal o texto ingresado */
    if (consoleMessage[0] != '\0')
    {
        DrawText(renderer, 5, 114,
                 consoleMessage, UI_YELLOW_INDEX);
    }
    else
    {
        /* Prompt */
        DrawText(renderer, 5, 114, ">", UI_YELLOW_INDEX);

        /* Mostrar los últimos caracteres ingresados */
        start = 0;

        if (commandLength > 45)
            start = commandLength - 45;

        for (i = start; i < commandLength; i++)
        {
            char character[2];

            character[0] = commandBuffer[i];
            character[1] = '\0';

            DrawText(
                renderer,
                13 + (i - start) * 4,
                114,
                character,
                UI_WHITE_INDEX
            );
        }
    }
}

static int BlockFromName(const char *name)
{
    int i;
    int j;
    int match;

    char input[32];
    const char *blockName;

    /* Convertir el nombre recibido a mayusculas */
    i = 0;

    while (name[i] != '\0' && i < 31)
    {
        input[i] = name[i];

        if (input[i] >= 'a' && input[i] <= 'z')
            input[i] = input[i] - 'a' + 'A';

        i++;
    }

    input[i] = '\0';

    /* AIR es un caso especial */
    if (strcmp(input, "AIR") == 0)
        return Block::EMPTY;

    /* Buscar en el registro de bloques */
    for (i = 0; i < Block::GetAvailableCount(); i++)
    {
        int blockID = Block::GetAvailableID(i);

        blockName = Block::GetName(blockID);

        match = 1;

        for (j = 0; input[j] != '\0' || blockName[j] != '\0'; j++)
        {
            char a = input[j];
            char b = blockName[j];

            if (a >= 'a' && a <= 'z')
                a = a - 'a' + 'A';

            if (b >= 'a' && b <= 'z')
                b = b - 'a' + 'A';

            if (a != b)
            {
                match = 0;
                break;
            }
        }

        if (match)
            return blockID;
    }

    return -1;
}

static void ShowBlockList()
{
    printf("\n");
    printf("================================\n");
    printf("          BLOQUES MOTOR3D\n");
    printf("================================\n\n");

    printf(" ID   NOMBRE\n");
    printf("--------------------\n");

    printf(" 0    air\n");
    printf(" 1    grass\n");
    printf(" 2    glass\n");
    printf(" 3    leaves\n");
    printf(" 4    regrbl\n");
    printf(" 5    stonek\n");
    printf(" 6    stone\n");
    printf(" 7    wood\n");

    printf("\n");
    printf("Presione una tecla para continuar.\n");

    getch();
}

static void ShowWorldList()
{
    struct find_t fileInfo;
    FILE *file;

    char token[32];
    char internalName[64];


    int count;
    unsigned result;

    count = 0;

    printf("\n");
    printf("================================\n");
    printf("       MUNDOS DISPONIBLES\n");
    printf("================================\n\n");

    result = _dos_findfirst(
        "*.wld",
        _A_NORMAL | _A_ARCH,
        &fileInfo
    );

    while (result == 0)
    {
        file = fopen(fileInfo.name, "rt");

        if (file != NULL)
        {
            if (fscanf(file, "%31s", token) == 1 &&
                strcmp(token, "MOTOR3D_WORLD") == 0 &&
                fscanf(file, "%31s %63s",token, internalName) == 2 &&
    			strcmp(token, "NAME") == 0)
            {
                count++;

                printf("%d. %-20s (%s)\n",
                    count,
                    internalName,
                    fileInfo.name);
            }

            fclose(file);
        }

        result = _dos_findnext(&fileInfo);
    }

    _dos_findclose(&fileInfo);

    if (count == 0)
    {
        printf("No hay mundos disponibles.\n");
    }

    printf("\nPresione una tecla para continuar.\n");

    getch();
}

static int FindWorldFileByInternalName(
    const char *requestedName,
    char *result,
    int resultSize
)
{
    struct find_t fileInfo;
    FILE *file;

    char token[32];
    char internalName[64];


    unsigned searchResult;

    searchResult = _dos_findfirst(
        "*.wld",
        _A_NORMAL | _A_ARCH,
        &fileInfo
    );

    while (searchResult == 0)
    {
        file = fopen(fileInfo.name, "rt");

        if (file != NULL)
        {
            if (fscanf(file, "%31s", token) == 1 &&
                strcmp(token, "MOTOR3D_WORLD") == 0 &&
                fscanf(file, "%31s %63s", token, internalName) == 2 &&
    			strcmp(token, "NAME") == 0)
            {
                if (strcmp(internalName, requestedName) == 0)
                {
                    strncpy(result, fileInfo.name, resultSize - 1);
                    result[resultSize - 1] = '\0';

                    fclose(file);
                    _dos_findclose(&fileInfo);

                    return 1;
                }
            }

            fclose(file);
        }

        searchResult = _dos_findnext(&fileInfo);
    }

    _dos_findclose(&fileInfo);

    return 0;
}

static int SelectWorldFile(char *result, int resultSize)
{
    struct find_t fileInfo;
    FILE *file;

    char files[100][64];
    char token[32];
    char internalName[64];


    int count;
    int choice;
    unsigned searchResult;

    count = 0;

    searchResult = _dos_findfirst(
        "*.wld",
        _A_NORMAL | _A_ARCH,
        &fileInfo
    );

    printf("\n");
    printf("================================\n");
    printf("       SELECCIONAR MUNDO\n");
    printf("================================\n\n");

    while (searchResult == 0)
    {
        file = fopen(fileInfo.name, "rt");

        if (file != NULL)
        {
            if (fscanf(file, "%31s", token) == 1 &&
    			strcmp(token, "MOTOR3D_WORLD") == 0 &&
			    fscanf(file, "%31s %63s",
			        token, internalName) == 2 &&
			    strcmp(token, "NAME") == 0)
            {
                if (count < 100)
                {
                    strncpy(
                        files[count],
                        fileInfo.name,
                        sizeof(files[count]) - 1
                    );

                    files[count][sizeof(files[count]) - 1] = '\0';

                    count++;

                    printf("%d. %s\n", count, internalName);
                }
            }

            fclose(file);
        }

        searchResult = _dos_findnext(&fileInfo);
    }

    _dos_findclose(&fileInfo);

    if (count == 0)
    {
        printf("No hay mundos disponibles.\n");
        getch();
        return 0;
    }

    printf("\nNumero del mundo (0 para cancelar): ");

    if (scanf("%d", &choice) != 1)
    {
        choice = 0;
    }

    /* Limpiar el resto de la linea ingresada. */
    while (getchar() != '\n')
    {
    }

    if (choice < 1 || choice > count)
    {
        return 0;
    }

    strncpy(result, files[choice - 1], resultSize - 1);
    result[resultSize - 1] = '\0';

    return 1;
}


static void DrawTextureIcon(
    Renderer &renderer,
    const TextureManager &textureManager,
    int textureID,
    int x,
    int y,
    int size
)
{
    const Texture *texture;
    int width;
    int height;
    int drawWidth;
    int drawHeight;
    int px;
    int py;
    int tx;
    int ty;
    int offsetX;
    int offsetY;

    texture = textureManager.GetTexture(textureID);

    if (!texture || !texture->IsValid())
        return;

    width = texture->GetWidth();
    height = texture->GetHeight();

    if (width <= 0 || height <= 0)
        return;

    /* Calcular dimensiones conservando la proporcion */
    if (width >= height)
    {
        drawWidth = size;
        drawHeight = height * size / width;
    }
    else
    {
        drawHeight = size;
        drawWidth = width * size / height;
    }

    if (drawWidth < 1) drawWidth = 1;
    if (drawHeight < 1) drawHeight = 1;

    /* Centrar la imagen */
    offsetX = (size - drawWidth) / 2;
    offsetY = (size - drawHeight) / 2;

    for (py = 0; py < drawHeight; py++)
    {
        for (px = 0; px < drawWidth; px++)
        {
            tx = px * width / drawWidth;
            ty = py * height / drawHeight;

            renderer.PutPixel(
                x + offsetX + px,
                y + offsetY + py,
                texture->GetPixel(tx, ty)
            );
        }
    }
}


static int hotbarSlots[9] =
{
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY,
    Block::EMPTY
};



static void DrawInventory(
    Renderer &renderer,
    const TextureManager &textureManager,
    int selectedSlot
)
{
    int i;
    int j;
    int x;
    int y;
    int slotX;
    int slotsX;
    int textureID;
    int blockID;
    int color;

    const int slotSize = 20;
    const int iconSize = 16;
    const int slotGap = 1;
    const int slotStep = slotSize + slotGap;
    const int slotsWidth = slotSize * 9 + slotGap * 8;
    const int totalWidth = renderer.GetWidth();

    x = 0;
    slotsX = (totalWidth - slotsWidth) / 2;
    y = renderer.GetHeight() - slotSize;

    // Fondo negro de la barra
    for (i = 0; i < totalWidth; i++)
    {
        for (j = 0; j < slotSize; j++)
        {
            renderer.PutPixel(x + i, y + j, 0);
        }
    }

    
    // Dibujar las nueve casillas
    for (i = 0; i < 9; i++)
    {
        slotX = slotsX + i * slotStep;

        blockID = hotbarSlots[i];

        color = (i == selectedSlot)
            ? UI_YELLOW_INDEX
            : UI_GRAY_INDEX;

        // Borde superior
        renderer.DrawLine(
            slotX, y,
            slotX + slotSize - 1, y,
            color
        );

        // Borde inferior
        renderer.DrawLine(
            slotX, y + slotSize - 1,
            slotX + slotSize - 1, y + slotSize - 1,
            color
        );

        // Borde izquierdo
        renderer.DrawLine(
            slotX, y,
            slotX, y + slotSize - 1,
            color
        );

        // Borde derecho
        renderer.DrawLine(
            slotX + slotSize - 1, y,
            slotX + slotSize - 1, y + slotSize - 1,
            color
        );

        // Dibujar textura centrada
        if (blockID != Block::EMPTY)
		{
    		textureID = Block::GetTextureID(blockID);

            if (textureID >= 0)
            {
                DrawTextureIcon(
                    renderer,
                    textureManager,
                    textureID,
                    slotX + (slotSize - iconSize) / 2,
                    y + (slotSize - iconSize) / 2,
                    iconSize
                );
            }
        }
    }
}




static void DrawBlockMenu(
    Renderer &renderer,
    const TextureManager &textureManager,
    int blockIndex,
    int targetSlot
)
{
    int x;
    int y;
    int i;
    int first;
    int count;
    int visible;
    int color;
    int selectedBlock;
	int slabOrientation;
    int textureID;
    int previewX;
    int previewY;
    char text[32];

    const int panelX = 10;
    const int panelY = 10;
    const int panelWidth = 180;
    const int panelHeight = 105;
    const int maxVisible = 7;
    const int previewSize = 40;

    x = panelX;
    y = panelY;

    // Fondo del menu
    for (i = 0; i < panelWidth; i++)
    {
        int j;

        for (j = 0; j < panelHeight; j++)
        {
            renderer.PutPixel(x + i, y + j, 0);
        }
    }

    // Borde
    renderer.DrawLine(x, y, x + panelWidth - 1, y,
                      UI_YELLOW_INDEX);
    renderer.DrawLine(x, y + panelHeight - 1,
                      x + panelWidth - 1, y + panelHeight - 1,
                      UI_YELLOW_INDEX);
    renderer.DrawLine(x, y, x, y + panelHeight - 1,
                      UI_YELLOW_INDEX);
    renderer.DrawLine(x + panelWidth - 1, y,
                      x + panelWidth - 1, y + panelHeight - 1,
                      UI_YELLOW_INDEX);

    DrawText(renderer, x + 8, y + 5,
             "BLOCK MENU", UI_YELLOW_INDEX);

    sprintf(text, "SLOT: %d", targetSlot + 1);
    DrawText(renderer, x + 105, y + 5,
             text, UI_WHITE_INDEX);

    count = Block::GetAvailableCount();

    first = 0;

    if (blockIndex >= maxVisible)
        first = blockIndex - maxVisible + 1;

    visible = count - first;

    if (visible > maxVisible)
        visible = maxVisible;

    // Lista de bloques
    for (i = 0; i < visible; i++)
    {
        int current;

        current = first + i;

        color = (current == blockIndex)
            ? UI_YELLOW_INDEX
            : UI_WHITE_INDEX;

        if (current == blockIndex)
            DrawText(renderer, x + 7, y + 19 + i * 9,
                     ">", UI_YELLOW_INDEX);

        DrawText(
            renderer,
            x + 17,
            y + 19 + i * 9,
            Block::GetName(Block::GetAvailableID(current)),
            (unsigned char)color
        );
    }

    // Vista previa del bloque seleccionado
    if (blockIndex >= 0 && blockIndex < count)
    {
        selectedBlock = Block::GetAvailableID(blockIndex);
        textureID = Block::GetTextureID(selectedBlock);

        previewX = x + 125;
        previewY = y + 42;

        DrawText(renderer, x + 126, y + 29,
                 "PREVIEW", UI_WHITE_INDEX);

        // Marco de la vista previa
        renderer.DrawLine(
            previewX - 2, previewY - 2,
            previewX + previewSize + 1, previewY - 2,
            UI_GRAY_INDEX
        );

        renderer.DrawLine(
            previewX - 2, previewY + previewSize + 1,
            previewX + previewSize + 1, previewY + previewSize + 1,
            UI_GRAY_INDEX
        );

        renderer.DrawLine(
            previewX - 2, previewY - 2,
            previewX - 2, previewY + previewSize + 1,
            UI_GRAY_INDEX
        );

        renderer.DrawLine(
            previewX + previewSize + 1, previewY - 2,
            previewX + previewSize + 1, previewY + previewSize + 1,
            UI_GRAY_INDEX
        );

        if (textureID >= 0)
        {
            DrawTextureIcon(
                renderer,
                textureManager,
                textureID,
                previewX,
                previewY,
                previewSize
            );
        }
    }

    DrawText(renderer, x + 8, y + 88,
             "ENTER: SET  ESC: EXIT", UI_WHITE_INDEX);
}



struct RaycastHit
{
    int hit;
    int x;
    int y;
    int z;

    int previousX;
    int previousY;
    int previousZ;
};


int RaycastWorld(
    const BlockWorld &world,
    float originX,
    float originY,
    float originZ,
    float dirX,
    float dirY,
    float dirZ,
    float maxDistance,
    RaycastHit &result
)
{
    int x;
    int y;
    int z;

    int stepX;
    int stepY;
    int stepZ;

    int blockID;
	int slabOrientation;
    float deltaX;
    float deltaY;
    float deltaZ;

    float maxX;
    float maxY;
    float maxZ;

    float t;
    float cellEnter;
    float cellExit;

    float boxMinX;
    float boxMaxX;
    float boxMinY;
    float boxMaxY;
    float boxMinZ;
    float boxMaxZ;

    float t1;
    float t2;
    float temp;

    float tNear;
    float tFar;
	float nearX;
	float nearY;
	float nearZ;


    result.hit = 0;

    result.x = 0;
    result.y = 0;
    result.z = 0;

    result.previousX = 0;
    result.previousY = 0;
    result.previousZ = 0;

    x = (int)floor(originX);
    y = (int)floor(originY);
    z = (int)floor(originZ);

    stepX = 0;
    stepY = 0;
    stepZ = 0;

    deltaX = 1.0e30f;
    deltaY = 1.0e30f;
    deltaZ = 1.0e30f;

    maxX = 1.0e30f;
    maxY = 1.0e30f;
    maxZ = 1.0e30f;

    if (dirX > 0.0f)
    {
        stepX = 1;
        deltaX = 1.0f / dirX;
        maxX = ((float)(x + 1) - originX) / dirX;
    }
    else if (dirX < 0.0f)
    {
        stepX = -1;
        deltaX = -1.0f / dirX;
        maxX = (originX - (float)x) / -dirX;
    }

    if (dirY > 0.0f)
    {
        stepY = 1;
        deltaY = 1.0f / dirY;
        maxY = ((float)(y + 1) - originY) / dirY;
    }
    else if (dirY < 0.0f)
    {
        stepY = -1;
        deltaY = -1.0f / dirY;
        maxY = (originY - (float)y) / -dirY;
    }

    if (dirZ > 0.0f)
    {
        stepZ = 1;
        deltaZ = 1.0f / dirZ;
        maxZ = ((float)(z + 1) - originZ) / dirZ;
    }
    else if (dirZ < 0.0f)
    {
        stepZ = -1;
        deltaZ = -1.0f / dirZ;
        maxZ = (originZ - (float)z) / -dirZ;
    }

    cellEnter = 0.0f;

    while (cellEnter <= maxDistance)
    {
        blockID = world.GetBlock(x, y, z);

        cellExit = maxX;

        if (maxY < cellExit)
            cellExit = maxY;

        if (maxZ < cellExit)
            cellExit = maxZ;

        if (cellExit > maxDistance)
            cellExit = maxDistance;

		if (Block::IsSlab(blockID))
        {
                        /*
                Caja real de la losa según su orientación.
            */

            slabOrientation =
                world.GetOrientation(x, y, z);

            boxMinX = (float)x;
            boxMaxX = (float)x + 1.0f;

            boxMinY = (float)y;
            boxMaxY = (float)y + 1.0f;

            boxMinZ = (float)z;
            boxMaxZ = (float)z + 1.0f;

            switch (slabOrientation)
            {
                case 1:
                    /* Mitad superior */
                    boxMinY = (float)y + 0.5f;
                    break;

                case 2:
                    /* Mitad X- */
                    boxMaxX = (float)x + 0.5f;
                    break;

                case 3:
                    /* Mitad X+ */
                    boxMinX = (float)x + 0.5f;
                    break;

                case 4:
                    /* Mitad Z- */
                    boxMaxZ = (float)z + 0.5f;
                    break;

                case 5:
                    /* Mitad Z+ */
                    boxMinZ = (float)z + 0.5f;
                    break;

                default:
                    /* Mitad inferior */
                    boxMaxY = (float)y + 0.5f;
                    break;
            }

            tNear = -1.0e30f;
            tFar = 1.0e30f;
			nearX = -1.0e30f;
			nearY = -1.0e30f;
			nearZ = -1.0e30f;

            /* Eje X */

            if (dirX == 0.0f)
            {
                if (originX < boxMinX ||
                    originX > boxMaxX)
                {
                    tFar = -1.0f;
                }
            }
            else
            {
                t1 = (boxMinX - originX) / dirX;
                t2 = (boxMaxX - originX) / dirX;

                if (t1 > t2)
                {
                    temp = t1;
                    t1 = t2;
                    t2 = temp;
                }
				nearX = t1;
                if (t1 > tNear)
                    tNear = t1;

                if (t2 < tFar)
                    tFar = t2;
            }

            /* Eje Y */

            if (dirY == 0.0f)
            {
                if (originY < boxMinY ||
                    originY > boxMaxY)
                {
                    tFar = -1.0f;
                }
            }
            else
            {
                t1 = (boxMinY - originY) / dirY;
                t2 = (boxMaxY - originY) / dirY;

                if (t1 > t2)
                {
                    temp = t1;
                    t1 = t2;
                    t2 = temp;
                }
				nearY = t1;
                if (t1 > tNear)
                    tNear = t1;

                if (t2 < tFar)
                    tFar = t2;
            }

            /* Eje Z */

            if (dirZ == 0.0f)
            {
                if (originZ < boxMinZ ||
                    originZ > boxMaxZ)
                {
                    tFar = -1.0f;
                }
            }
            else
            {
                t1 = (boxMinZ - originZ) / dirZ;
                t2 = (boxMaxZ - originZ) / dirZ;

                if (t1 > t2)
                {
                    temp = t1;
                    t1 = t2;
                    t2 = temp;
                }
				nearZ = t1;
                if (t1 > tNear)
                    tNear = t1;

                if (t2 < tFar)
                    tFar = t2;
            }

            /*
                La interseccion debe ocurrir dentro
                del tramo del rayo correspondiente
                a esta celda del DDA.
            */

            if (tFar >= tNear &&
    			tFar >= cellEnter &&
			    tNear <= cellExit &&
			    tFar >= 0.0f)
			{
			    result.hit = 1;

			    result.x = x;
			    result.y = y;
			    result.z = z;

		    /* Determinar la cara de entrada. */

    			if (nearY == tNear)
			    {
			        if (dirY < 0.0f)
			        {
			            /* Cara superior. */
            			result.previousX = x;
			            result.previousY = y + 1;
			            result.previousZ = z;
			        }
			        else
			        {
			            /* Cara inferior. */
			            result.previousX = x;
            			result.previousY = y - 1;
			            result.previousZ = z;
			        }
			    }
			    else if (nearX == tNear)
			    {
			        if (dirX > 0.0f)
        			{
			            result.previousX = x - 1;
			        }
			        else
			        {
            			result.previousX = x + 1;
			        }

			        result.previousY = y;
			        result.previousZ = z;
			    }
			    else
			    {
			        if (dirZ > 0.0f)
		        	{
		          		result.previousZ = z - 1;
		        	}
      				else
     				{
		            	result.previousZ = z + 1;
        			}

	        		result.previousX = x;
	        		result.previousY = y;
			    }

			    return 1;
			}
        }
        else if (Block::IsSolid(blockID) ||
                 blockID == Block::WIREFRAME)
        {
            result.hit = 1;

            result.x = x;
            result.y = y;
            result.z = z;

            return 1;
        }

        result.previousX = x;
        result.previousY = y;
        result.previousZ = z;

        if (maxX < maxY && maxX < maxZ)
        {
            t = maxX;
            maxX += deltaX;
            x += stepX;
        }
        else if (maxY < maxZ)
        {
            t = maxY;
            maxY += deltaY;
            y += stepY;
        }
        else
        {
            t = maxZ;
            maxZ += deltaZ;
            z += stepZ;
        }

        if (t > maxDistance)
            break;

        cellEnter = t;
    }

    return 0;
}



static int BlockIntersectsPlayer(
    int bx,
    int by,
    int bz,
    float playerX,
    float playerY,
    float playerZ
)
{
    float playerMinX = playerX - 0.30f;
    float playerMaxX = playerX + 0.30f;

    float playerMinY = playerY - 1.62f;
    float playerMaxY = playerY + 0.18f;

    float playerMinZ = playerZ - 0.30f;
    float playerMaxZ = playerZ + 0.30f;

    if ((float)(bx + 1) <= playerMinX ||
        (float)bx >= playerMaxX)
        return 0;

    if ((float)(by + 1) <= playerMinY ||
        (float)by >= playerMaxY)
        return 0;

    if ((float)(bz + 1) <= playerMinZ ||
        (float)bz >= playerMaxZ)
        return 0;

    return 1;
}


static void DrawSelectionBox(
    const BlockWorld &world,
	Renderer &renderer,
    const Camera &camera,
    int x,
    int y,
    int z,
    int blockID
)
{
    Vector3 v[8];
    int sx[8];
    int sy[8];
    float depth;
    float minX, maxX;
	float minY, maxY;
	float minZ, maxZ;
	int orientation;
    int i;

        minX = (float)x;
    maxX = (float)x + 1.0f;

    minY = (float)y;
    maxY = (float)y + 1.0f;

    minZ = (float)z;
    maxZ = (float)z + 1.0f;

    if (Block::IsSlab(blockID))
    {
        orientation = world.GetOrientation(x, y, z);

        switch (orientation)
        {
            case 1:
                minY = (float)y + 0.5f;
                break;

            case 2:
                maxX = (float)x + 0.5f;
                break;

            case 3:
                minX = (float)x + 0.5f;
                break;

            case 4:
                maxZ = (float)z + 0.5f;
                break;

            case 5:
                minZ = (float)z + 0.5f;
                break;

            case 6:
                /* Placa vertical centrada en X */
                minX = (float)x + 0.25f;
                maxX = (float)x + 0.75f;
                break;

            case 7:
                /* Placa vertical centrada en Z */
                minZ = (float)z + 0.25f;
                maxZ = (float)z + 0.75f;
                break;

            default:
                maxY = (float)y + 0.5f;
                break;
        }
    }

    v[0] = Vector3(minX, minY, minZ);
    v[1] = Vector3(maxX, minY, minZ);
    v[2] = Vector3(maxX, maxY, minZ);
    v[3] = Vector3(minX, maxY, minZ);

    v[4] = Vector3(minX, minY, maxZ);
    v[5] = Vector3(maxX, minY, maxZ);
    v[6] = Vector3(maxX, maxY, maxZ);
    v[7] = Vector3(minX, maxY, maxZ);
    for (i = 0; i < 8; i++)
    {
        if (!camera.Project(
            v[i], 200, 125,
            sx[i], sy[i], depth))
        {
            return;
        }
    }

    /* Cara frontal */
    renderer.DrawLine(sx[0], sy[0], sx[1], sy[1], 15);
    renderer.DrawLine(sx[1], sy[1], sx[2], sy[2], 15);
    renderer.DrawLine(sx[2], sy[2], sx[3], sy[3], 15);
    renderer.DrawLine(sx[3], sy[3], sx[0], sy[0], 15);

    /* Cara trasera */
    renderer.DrawLine(sx[4], sy[4], sx[5], sy[5], 15);
    renderer.DrawLine(sx[5], sy[5], sx[6], sy[6], 15);
    renderer.DrawLine(sx[6], sy[6], sx[7], sy[7], 15);
    renderer.DrawLine(sx[7], sy[7], sx[4], sy[4], 15);

    /* Unir ambas caras */
    renderer.DrawLine(sx[0], sy[0], sx[4], sy[4], 15);
    renderer.DrawLine(sx[1], sy[1], sx[5], sy[5], 15);
    renderer.DrawLine(sx[2], sy[2], sx[6], sy[6], 15);
    renderer.DrawLine(sx[3], sy[3], sx[7], sy[7], 15);
}


static void DrawCrosshair(Renderer &renderer)
{
    int cx;
    int cy;
    unsigned char color;

    cx = renderer.GetWidth() / 2;
    cy = renderer.GetHeight() / 2;

    // Blanco.
    color = UI_BLACK_INDEX;

    // Horizontal.
    renderer.PutPixel(cx - 4, cy, color);
    renderer.PutPixel(cx - 3, cy, color);
    renderer.PutPixel(cx - 2, cy, color);
    renderer.PutPixel(cx + 2, cy, color);
    renderer.PutPixel(cx + 3, cy, color);
    renderer.PutPixel(cx + 4, cy, color);

    // Vertical.
    renderer.PutPixel(cx, cy - 4, color);
    renderer.PutPixel(cx, cy - 3, color);
    renderer.PutPixel(cx, cy - 2, color);
    renderer.PutPixel(cx, cy + 2, color);
    renderer.PutPixel(cx, cy + 3, color);
    renderer.PutPixel(cx, cy + 4, color);
}


// ------------------------------------------------------------
// Programa principal
// ------------------------------------------------------------
#define BACKGROUND_PALETTE_INDEX 255

#define BACKGROUND_R  20
#define BACKGROUND_G  40
#define BACKGROUND_B  80



int main()
{
    Renderer renderer(200, 125);
	ZBuffer zbuffer(200, 125);
    Camera camera;

   

    Model model;
	Model slabModel;
    ModelRenderer modelRenderer;
	
	BlockWorld world(20, 20, 20);
	
	int cmdX;
	int cmdY;
	int cmdZ;
	float tpX;
	float tpY;
	float tpZ;
	int cmdX2;
	int cmdY2;
	int cmdZ2;
	int fillX;
	int fillY;
	int fillZ;
	int fillCount;
	int cmdBlock;
	char cmdName[32];
	int cmdCount;
	int coordinatesVisible;
	int consoleActive;
	int commandLength;
	char commandBuffer[128];
	char commandHistory[10][128];
	int historyCount;
	int historyPosition;
	int historyIndex;
	char consoleMessage[48];
	char worldName[64];
	char worldFileName[64];
	strcpy(worldName, "Mundo1");
	worldFileName[0] = '\0';
	time_t messageUntil;
	coordinatesVisible = 0;	
	consoleActive = 0;
	commandLength = 0;
	historyCount = 0;
	historyPosition = 0;

    commandBuffer[0] = '\0';
	
	consoleMessage[0] = '\0';

	messageUntil = 0;
    
	float angleX;
    float angleY;
    float rotationSpeed;

    float cameraX;
    float cameraY;
    float cameraZ;

    float yaw;
    float pitch;

    int running;
    int fps;
    int frames;
	
	clock_t sceneStart;
	clock_t sceneEnd;

	clock_t presentStart;
	clock_t presentEnd;

	unsigned long sceneTime;
	unsigned long presentTime;
	
	float moveX;
	float moveY;
	float moveZ;
	
	float verticalVelocity = 0.0f;
    int canJump = 0;
    float gravity = 0.023f;
    int creativeMode = 0;

    time_t fpsStart;
    time_t currentTime;

    char fpsText[32];

    int key;

	int mouseDX;
	int mouseDY;
	int mouseButtons;
	
	float localMoveX;
	float localMoveZ;	
	
	float mouseSensitivity;


	RaycastHit rayHit;

	float dirX;
	float dirY;
	float dirZ;

	int previousButtons;
	int selectedBlock;
	int slabOrientation;
	int selectedSlot;
	int inventoryMenuActive;
	int menuBlockIndex;
	int menuTargetSlot;
	int worldChanged;
	int menuOption;
	int worldReady;
	int confirmDelete;
	int newWidth;
	int newHeight;
	int newDepth;

	char newWorldName[64];


	// --------------------------------------------------------
	// Cargar todas las texturas
	// --------------------------------------------------------

	int i;
	char texturePath[64];

	for (i = 0; i < (int)TEXTURE_FILE_COUNT; i++)
	{
	    sprintf(
	        texturePath,
	        "build/textures/%s",
	        textureFiles[i]
	    );

	    if (!textureManager.LoadPCX(i, texturePath))
	    {
	        printf("Error cargando %s\n", textureFiles[i]);
	        getch();
	        return 1;
	    }
	}

	if (!textureManager.BuildPalette())
	{
	    printf("Error construyendo la paleta compartida.\n");
	    printf("Compruebe que las texturas no superen 250 colores distintos.\n");
	    getch();
	    return 1;
	}
	/* Cargar modelo de losa */

	if (!OBJLoader::Load("build/slab.obj", slabModel))
	{
    	printf("Error cargando build/slab.obj\n");
    	getch();
    	return 1;
	}
    // --------------------------------------------------------
    // Menu principal MOTOR3D
    // --------------------------------------------------------

    worldReady = 0;
	int x;
	int z;

    while (!worldReady)
    {
        printf("\n");
        printf("================================\n");
        printf("             MOTOR3D\n");
        printf("================================\n\n");

        printf("1. Crear mundo\n");
        printf("2. Cargar mundo\n");
        printf("3. Listar mundos disponibles\n");
        printf("4. Listar bloques\n");
		printf("5. Eliminar mundo\n");
		printf("6. Salir\n\n");

        printf("Seleccionar opcion: ");

        menuOption = getch();
        printf("%c\n", menuOption);

        switch (menuOption)
        {
            case '1':

                printf("\nNombre del mundo: ");
                scanf("%63s", newWorldName);

                printf("Ancho: ");
                scanf("%d", &newWidth);

                printf("Alto: ");
                scanf("%d", &newHeight);

                printf("Profundidad: ");
                scanf("%d", &newDepth);

                if (newWidth < 2 || newWidth > 128 ||
                    newHeight < 2 || newHeight > 128 ||
                    newDepth < 2 || newDepth > 128 ||
                    (long)newWidth * newHeight * newDepth > 1000000L)
                {
                    printf("\nDimensiones invalidas.\n");
                    getch();
                    break;
                }

                if (!world.Resize(newWidth, newHeight, newDepth))
                {
                    printf("\nError creando el mundo.\n");
                    getch();
                    break;
                }

                strcpy(worldName, newWorldName);

				strncpy(
				    worldFileName,
				    newWorldName,
				    sizeof(worldFileName) - 1
				);

				worldFileName[sizeof(worldFileName) - 1] = '\0';
				strcat(worldFileName, ".wld");

                for (z = 0; z < newDepth; z++)
                {
                    for (x = 0; x < newWidth; x++)
                    {
                        world.SetBlock(x, 0, z, Block::GRASS);
                    }
                }

                cameraX = (float)newWidth / 2.0f;
                cameraY = 3.0f;
                cameraZ = (float)newDepth / 2.0f;

                worldReady = 1;

                printf("\nMundo creado correctamente.\n");
                getch();

                break;

            
			case '2':

                if (!SelectWorldFile(
                    worldFileName,
                    sizeof(worldFileName)))
                {
                    printf("\nCarga cancelada.\n");
                    getch();
                    break;
                }

                if (LoadWorld(
                    worldFileName,
                    worldName,
                    sizeof(worldName),
                    world,
                    cameraX,
                    cameraY,
                    cameraZ,
					hotbarSlots,
					creativeMode
					))
                {
                    worldReady = 1;
					coordinatesVisible = creativeMode;
					selectedBlock = hotbarSlots[selectedSlot];
                    printf("\nMundo cargado: %s\n", worldName);
                    printf("Archivo: %s\n", worldFileName);
                    getch();
                }
                else
                {
                    printf("\nNo se pudo cargar el mundo.\n");
                    worldFileName[0] = '\0';
                    getch();
                }

                break;


            case '3':

                ShowWorldList();
                break;

            case '4':

                ShowBlockList();
                break;

			case '5':
			    if (!SelectWorldFile(
    				worldFileName,
    				sizeof(worldFileName)))
				{
   					break;
				}
			    printf("\nArchivo encontrado: %s\n", worldFileName);
			    printf("Eliminar este mundo? (S/N): ");
			    fflush(stdout);

			    confirmDelete = getch();

			    printf("%c\n", confirmDelete);

			    if (confirmDelete == 's' || confirmDelete == 'S')
			    {
			        if (remove(worldFileName) == 0)
			            printf("\nMundo eliminado correctamente.\n");
			        else
			            printf("\nError eliminando el mundo.\n");
			    }
			    else if (confirmDelete == 'n' || confirmDelete == 'N')
			    {
	        		printf("\nOperacion cancelada.\n");
			    }		
			    else
			    {
			        printf("\nOpcion no valida.\n");
			    }

	    		worldFileName[0] = '\0';
			    getch();
			    break;
            case '6':

                return 0;

            default:

                printf("\nOpcion incorrecta.\n");
                getch();
                break;
        }
    }

    // --------------------------------------------------------
    // Generar malla del mundo seleccionado
    // --------------------------------------------------------

	printf("\nMundo preparado: %s\n", worldName);
	
	if (!world.BuildMesh(model, &slabModel))
    {
        printf("\nError generando la malla del mundo.\n");
        getch();
        return 1;
    }
	
	/* Guardar automaticamente el mundo al entrar */

	if (SaveWorld(
	    worldFileName,
	    worldName,
	    world,
	    cameraX,
	    cameraY,
	    cameraZ,
		hotbarSlots,
		creativeMode))
	{
	    printf("\nMundo guardado automaticamente: %s\n",
	           worldFileName);
	}
	else
	{
	    printf("\nERROR: No se pudo guardar el mundo.\n");
	}

	getch();
	
	
	
    
    printf("Vertices: %d\n", model.GetVertexCount());
    printf("Triangulos: %d\n", model.GetTriangleCount());

    printf("\nPresione una tecla para continuar.\n");
    getch();



    // --------------------------------------------------------
    // Inicializar VGA
    // --------------------------------------------------------

    if (!Video::Init())
    {
        printf("Error al inicializar VGA.\n");
        getch();
        return 1;
    }
	
	if (!Mouse::Init())
	{
    	printf("No se encontro un controlador de mouse.\n");

    	Video::Shutdown();
    	getch();
    	return 1;
	}	

	// --------------------------------------------------------
	// Configurar paleta compartida
	// --------------------------------------------------------

	textureManager.SetBackgroundColor(120, 169, 232);

	Video::SetPalette(textureManager.GetPalette());
	

	
    // --------------------------------------------------------
    // Inicializar contador FPS
    // --------------------------------------------------------

    running = 1;

    fps = 0;
    frames = 0;

    fpsStart = time(0);


    // --------------------------------------------------------
    // Bucle principal
    // --------------------------------------------------------
	mouseSensitivity = 0.003f;
	previousButtons = 0;
	selectedSlot = 5;
	selectedBlock = hotbarSlots[selectedSlot];
    inventoryMenuActive = 0;
	menuBlockIndex = 0;
	menuTargetSlot = selectedSlot;
	
	while (running)
    {
	worldChanged = 0;
	if (consoleMessage[0] != '\0' &&
    	time(0) >= messageUntil)
	{
    	consoleMessage[0] = '\0';
	}
	// Reiniciar movimiento
	moveX = 0.0f;
	moveY = 0.0f;
	moveZ = 0.0f;

	localMoveX = 0.0f;
	localMoveZ = 0.0f;

	// Leer mouse
	Mouse::Read(mouseDX, mouseDY, mouseButtons);

	// Girar camara
	if (!inventoryMenuActive)
	{
    	yaw += (float)mouseDX * mouseSensitivity;
    	pitch -= (float)mouseDY * mouseSensitivity;
	}
	// Limitar inclinacion
	if (pitch > 1.4f)
    	pitch = 1.4f;

	if (pitch < -1.4f)
    	pitch = -1.4f;

	
// Leer teclado
if (kbhit())
{
    key = getch();

    // ----------------------------------------
    // MODO CONSOLA
    // ----------------------------------------
    if (consoleActive)
	{
	    // TECLAS EXTENDIDAS: FLECHAS
	    if (key == 0 || key == 224)
	    {
	        key = getch();

	        consoleMessage[0] = '\0';

	        // FLECHA ARRIBA: comando anterior
	        if (key == 72 && historyCount > 0)
	        {
	            if (historyPosition > 0)
	                historyPosition--;

	            strcpy(
	                commandBuffer,
	                commandHistory[historyPosition]
	            );

    	        commandLength = strlen(commandBuffer);
	        }

	        // FLECHA ABAJO: comando siguiente
	        else if (key == 80)
	        {
	            if (historyPosition < historyCount)
	                historyPosition++;

	            if (historyPosition == historyCount)
	            {
	                commandLength = 0;
	                commandBuffer[0] = '\0';
	            }
	            else
	            {
	                strcpy(
	                    commandBuffer,
	                    commandHistory[historyPosition]
	                );

	                commandLength = strlen(commandBuffer);
	            }
	        }
	    }
	    else if (key == 27)
        {
            // ESC: cerrar consola
            consoleActive = 0;
        }
        else if (key == 8)
        {
			consoleMessage[0] = '\0';
            // BACKSPACE: borrar caracter
            if (commandLength > 0)
            {
                commandLength--;
                commandBuffer[commandLength] = '\0';
            }
        }
        else if (key == 13)
		{
		    // GUARDAR COMANDO EN HISTORIAL
    		if (commandLength > 0)
		    {
	        // Evitar duplicados consecutivos
	        if (historyCount == 0 ||
	            strcmp(commandBuffer,
	                   commandHistory[historyCount - 1]) != 0)
	        {
	            if (historyCount == 10)
	            {
	                for (historyIndex = 0;
	                     historyIndex < 9;
	                     historyIndex++)
	                {
	                    strcpy(
	                        commandHistory[historyIndex],
	                        commandHistory[historyIndex + 1]
	                    );
    	            }
	
    	            historyCount = 9;
    	        }

    	        strcpy(
    	            commandHistory[historyCount],
    	            commandBuffer
    	        );

    	        historyCount++;
    	    }
    	}

    	historyPosition = historyCount;
		    cmdX = 0;
		    cmdY = 0;
		    cmdZ = 0;
		    cmdBlock = Block::EMPTY;
		    cmdName[0] = '\0';
			
			if (sscanf(
    			commandBuffer,
    			"tp %f %f %f",
    			&tpX, &tpY, &tpZ
			) == 3)
			{
			    cameraX = tpX;
			    cameraY = tpY;
			    cameraZ = tpZ;

			    verticalVelocity = 0.0f;

			    strcpy(consoleMessage, "TELETRANSPORTE REALIZADO");
			}
			else if(sscanf(
		        commandBuffer,
		        "setblock %d %d %d %31s",
		        &cmdX, &cmdY, &cmdZ, cmdName
		    ) == 4)
		    {
		        cmdBlock = BlockFromName(cmdName);

				if (cmdBlock == -1)
		        {
		            strcpy(consoleMessage, "BLOQUE DESCONOCIDO");
		        }
		        else if (!world.IsInside(cmdX, cmdY, cmdZ))
		        {
		            strcpy(consoleMessage, "FUERA DE RANGO");
		        }
		        else if (world.SetBlock(cmdX, cmdY, cmdZ, cmdBlock))
		        {
		            worldChanged = 1;
		            strcpy(consoleMessage, "BLOQUE COLOCADO");
		        }
		        else
		        {
		            strcpy(consoleMessage, "NO SE PUDO COLOCAR");
        		}
		    }
		    else if (sscanf(
		        commandBuffer,
		        "delblock %d %d %d",
		        &cmdX, &cmdY, &cmdZ
		    ) == 3)
		    {
	        	if (!world.IsInside(cmdX, cmdY, cmdZ))
		        {
        		    strcpy(consoleMessage, "FUERA DE RANGO");
        		}
		        else if (world.SetBlock(
		            cmdX, cmdY, cmdZ, Block::EMPTY))
		        {
		            worldChanged = 1;
		            strcpy(consoleMessage, "BLOQUE ELIMINADO");
		        }
		        else
		        {
		            strcpy(consoleMessage, "NO SE PUDO ELIMINAR");
		        }
			}

			else if (sscanf(
			    commandBuffer,
			    "fill %d %d %d %d %d %d %31s",
			    &cmdX, &cmdY, &cmdZ,
			    &cmdX2, &cmdY2, &cmdZ2,
			    cmdName
			) == 7)
			{
			    cmdBlock = BlockFromName(cmdName);

			    if (cmdBlock == -1)
			    {
			        strcpy(consoleMessage, "BLOQUE DESCONOCIDO");
			    }
			    else if (
			        !world.IsInside(cmdX, cmdY, cmdZ) ||
			        !world.IsInside(cmdX2, cmdY2, cmdZ2)
			    )
			    {
			        strcpy(consoleMessage, "FUERA DE RANGO");
			    }
			    else
			    {
			        fillCount = 0;

			        for (fillX = cmdX < cmdX2 ? cmdX : cmdX2;
			             fillX <= (cmdX > cmdX2 ? cmdX : cmdX2);
			             fillX++)
			        {
			            for (fillY = cmdY < cmdY2 ? cmdY : cmdY2;
            			     fillY <= (cmdY > cmdY2 ? cmdY : cmdY2);
            			     fillY++)
            			{
            			    for (fillZ = cmdZ < cmdZ2 ? cmdZ : cmdZ2;
            			         fillZ <= (cmdZ > cmdZ2 ? cmdZ : cmdZ2);
            			         fillZ++)
            			    {
            			        if (world.SetBlock(
            			            fillX, fillY, fillZ, cmdBlock))
            			        {
            			            fillCount++;
            			        }
            			    }
            			}
        			}

                    if (fillCount > 0)
                    {
                        worldChanged = 1;
                        strcpy(consoleMessage, "REGION RELLENADA");
                    }
                    else
                    {
                        strcpy(consoleMessage, "SIN CAMBIOS");
                    }
                }
            }
		    else if (sscanf(
    			commandBuffer,
  				"saveworld %59s",
   				worldFileName
			) == 1)
			{
			    strcat(worldFileName, ".wld");

			    if (SaveWorld(
			        worldFileName,
			        worldName,
			        world,
			        cameraX,
			        cameraY,
			        cameraZ,
					hotbarSlots,
					creativeMode
			    ))
			    {
			        strcpy(consoleMessage, "MUNDO GUARDADO");
			    }
			    else
			    {
			        strcpy(consoleMessage, "ERROR AL GUARDAR");
			    }
		
			
			}
			else if (sscanf(
                commandBuffer,
                "loadworld %59s",
                worldFileName
            ) == 1)
            {
                strcat(worldFileName, ".wld");

                if (LoadWorld(
                    worldFileName,
                    worldName,
                    sizeof(worldName),
                    world,
                    cameraX,
                    cameraY,
                    cameraZ,
					hotbarSlots,
					creativeMode
                ))
                {
                    worldChanged = 1;
					coordinatesVisible = creativeMode;
                    strcpy(consoleMessage, "MUNDO CARGADO");
                }
                else
                {
                    strcpy(consoleMessage, "ERROR AL CARGAR");
                }
            }

			else
			{
			    strcpy(consoleMessage, "COMANDO INCORRECTO");
			}

		    messageUntil = time(0) + 1;
			selectedBlock = hotbarSlots[selectedSlot];
		    commandLength = 0;
		    commandBuffer[0] = '\0';
}
        else if (key >= 32 && key <= 126)
        {
			consoleMessage[0] = '\0';
            // Agregar caracter
            if (commandLength < 127)
            {
                commandBuffer[commandLength] = (char)key;
                commandLength++;
                commandBuffer[commandLength] = '\0';
            }
        }
    }
    else if (inventoryMenuActive)
    {
        // ------------------------------------
        // MENU DE BLOQUES
        // ------------------------------------

        if (key == 0 || key == 224)
        {
            key = getch();

            if (key == 72)
            {
                menuBlockIndex--;

                if (menuBlockIndex < 0)
                    menuBlockIndex = Block::GetAvailableCount() - 1;
            }
            else if (key == 80)
            {
                menuBlockIndex++;

                if (menuBlockIndex >= Block::GetAvailableCount())
                    menuBlockIndex = 0;
            }
            else if (key == 75)
            {
                menuTargetSlot--;

                if (menuTargetSlot < 0)
                    menuTargetSlot = 8;
            }
            else if (key == 77)
            {
                menuTargetSlot++;

                if (menuTargetSlot > 8)
                    menuTargetSlot = 0;
            }
        }
        else if (key == 13)
        {
            // Asignar bloque a la casilla
            hotbarSlots[menuTargetSlot] =
                Block::GetAvailableID(menuBlockIndex);

            selectedSlot = menuTargetSlot;
            selectedBlock = hotbarSlots[selectedSlot];
        }
        else if (key == 27 || key == 'e' || key == 'E')
        {
            inventoryMenuActive = 0;
        }
    }
    else
    {
        // ------------------------------------
        // MODO JUEGO
        // ------------------------------------
        switch (key)
        {
			case 'g':
            case 'G':
                coordinatesVisible = !coordinatesVisible;
				creativeMode = !creativeMode;
                verticalVelocity = 0.0f;
               
                break;

			case 'e':
            case 'E':
                inventoryMenuActive = 1;
                menuTargetSlot = selectedSlot;
                menuBlockIndex = 0;
                break;

			case 't':
            case 'T':
                consoleActive = 1;
                commandLength = 0;
                commandBuffer[0] = '\0';
				historyPosition = historyCount;
                break;

                        case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':

                selectedSlot = key - '1';
                selectedBlock = hotbarSlots[selectedSlot];

                break;

            case 27:
    			/* Guardar automaticamente antes de salir */
			    running = 0;
			    break;

            case 'w':
            case 'W':
                localMoveZ += 0.2f;
                break;

            case 's':
            case 'S':
                localMoveZ -= 0.2f;
                break;

            case 'a':
            case 'A':
                localMoveX -= 0.2f;
                break;

            case 'd':
            case 'D':
                localMoveX += 0.2f;
                break;

            case 'r':
			case 'R':
			    if (creativeMode)
        			moveY += 0.2f;
    			break;
			case 'f':
			case 'F':
			    if (creativeMode)
			        moveY -= 0.2f;
			    break;
			case 'q':
			case 'Q':
			    if (rayHit.hit)
			    {
			        if (world.GetBlock(
			                rayHit.x,
			                rayHit.y,
			                rayHit.z) != Block::EMPTY)
			        {
			            slabOrientation =
			                world.GetOrientation(
			                    rayHit.x,
			                    rayHit.y,
			                    rayHit.z
			                );
			
			            slabOrientation++;
			
			            if (Block::IsSlab(
			                    world.GetBlock(
			                        rayHit.x,
			                        rayHit.y,
			                        rayHit.z)))
			            {
			                if (slabOrientation > 7)
			                    slabOrientation = 0;
			            }
			            else
			            {
			                if (slabOrientation > 3)
			                    slabOrientation = 0;
			            }
			
			            if (world.SetOrientation(
			                    rayHit.x,
			                    rayHit.y,
			                    rayHit.z,
			                    slabOrientation))
			            {
			                worldChanged = 1;
			            }
			        }
			    }
			    break;
			case ' ':
    			if (!creativeMode && canJump)
    			{
        			verticalVelocity = 0.25f;
        			canJump = 0;
    			}
    			break;
                
        }
    }
}


	// Transformar movimiento segun yaw
	moveX =
    	localMoveX * (float)cos(yaw) +
    	localMoveZ * (float)sin(yaw);

	moveZ =
    	-localMoveX * (float)sin(yaw) +
    	localMoveZ * (float)cos(yaw);
	
	
	// Gravedad solamente fuera del modo creativo.
	if (!creativeMode)
	{
    	verticalVelocity -= gravity;

    	if (verticalVelocity < -0.5f)
    	    verticalVelocity = -0.5f;
	}
	else
	{
    	verticalVelocity = 0.0f;
	}

	       // Combinar movimiento manual y gravedad
        {
            canJump = 0;

            if (Collision::Move(
                world,
                cameraX,
                cameraY,
                cameraZ,
                moveX,
                moveY + verticalVelocity,
                moveZ
            ))
            {
                verticalVelocity = 0.0f;
                canJump = 1;
            }
        }

        // Actualizar cámara siempre
        camera.SetPosition(cameraX, cameraY, cameraZ);
        camera.SetRotation(yaw, pitch);

		// Actualizar cámara siempre
		camera.SetPosition(cameraX, cameraY, cameraZ);
		camera.SetRotation(yaw, pitch);
        
		// Calcular direccion de la camara
        dirX = (float)(cos(pitch) * sin(yaw));
        dirY = (float)sin(pitch);
        dirZ = (float)(cos(pitch) * cos(yaw));

        // Buscar bloque apuntado
        RaycastWorld(
            world,
            cameraX, cameraY, cameraZ,
            dirX, dirY, dirZ,
            5.0f,
            rayHit
        );

		if (!inventoryMenuActive)
		{

        // --------------------------------
        // Boton izquierdo: destruir bloque
        // --------------------------------
        if ((mouseButtons & 2) &&
            !(previousButtons & 2))
        {
            if (rayHit.hit)
            {
                if (world.SetBlock(
                    rayHit.x,
                    rayHit.y,
                    rayHit.z,
                    Block::EMPTY))
                {
                    worldChanged = 1;
                }
            }
        }

        // --------------------------------
        // Boton derecho: colocar bloque
        // --------------------------------
        if ((mouseButtons & 1) &&
            !(previousButtons & 1))
        {
            if (rayHit.hit)
            {
                int px = rayHit.previousX;
                int py = rayHit.previousY;
                int pz = rayHit.previousZ;

                if (world.IsInside(px, py, pz) &&
                    world.GetBlock(px, py, pz) == Block::EMPTY &&
                    !BlockIntersectsPlayer(
                        px, py, pz,
                        cameraX, cameraY, cameraZ))
                {
                    if (world.SetBlock(
                        px, py, pz, selectedBlock))
                    {
                        worldChanged = 1;
        	            }
        	        }
        	    }
        	}
		}
        // Reconstruir la malla si hubo modificaciones
        if (worldChanged)
        {
            world.BuildMesh(model, &slabModel);

            // Actualizar el bloque apuntado
            RaycastWorld(
                world,
                cameraX, cameraY, cameraZ,
                dirX, dirY, dirZ,
                5.0f,
                rayHit
            );
        }

        previousButtons = mouseButtons;
	
        // ----------------------------------------------------
        // Limpiar pantalla y ZBuffer
        // ----------------------------------------------------

		renderer.Clear(BACKGROUND_PALETTE_INDEX);

        zbuffer.Clear(1.0e30f);
		sceneStart = clock();

        // ----------------------------------------------------
        // Dibujar modelo con textura
        // ----------------------------------------------------

        modelRenderer.Draw(
    		model,
    		renderer,
   			zbuffer,
    		camera,
    		angleX,
    		angleY,
    		14,
    		&textureManager
		);
		sceneEnd = clock();

		sceneTime = (unsigned long)(
    		(sceneEnd - sceneStart) * 1000 / CLOCKS_PER_SEC
		);
		// Contorno del bloque apuntado
		if (rayHit.hit &&
		    world.IsInside(rayHit.x, rayHit.y, rayHit.z))
		{
		    DrawSelectionBox(
    			world,
		        renderer,
		        camera,
		        rayHit.x,
		        rayHit.y,
		        rayHit.z,
				world.GetBlock(rayHit.x, rayHit.y, rayHit.z)
		    );
		}
        // ----------------------------------------------------
        // Medir FPS
        // ----------------------------------------------------

        frames++;

        currentTime = time(0);

        if (currentTime != fpsStart)
        {
            fps = frames;
            frames = 0;
            fpsStart = currentTime;
        }

        if (coordinatesVisible)
        {
            sprintf(fpsText, "FPS: %d", fps);
            DrawText(renderer, 5, 5, fpsText, 15);

            sprintf(
                fpsText,
                "X:%d Y:%d Z:%d",
                (int)cameraX,
                (int)cameraY,
                (int)cameraZ
            );

            DrawText(renderer, 75, 5, fpsText, 15);
        }

		if (!consoleActive)
		{
    		DrawInventory(renderer, textureManager, selectedSlot);


    		if (inventoryMenuActive)
    		{
        		DrawBlockMenu(
    				renderer,
				    textureManager,
				    menuBlockIndex,
				    menuTargetSlot
				
        		);
    		}
		}
				

		DrawCommandLine(
		    renderer,
		    commandBuffer,
		    commandLength,
		    consoleActive,
		    consoleMessage
		);

        // ----------------------------------------------------
		// Presentar framebuffer
		// ----------------------------------------------------

		presentStart = clock();
	
		
		
		DrawCrosshair(renderer);

		Video::Present(renderer.GetBuffer());

		presentEnd = clock();

		presentTime = (unsigned long)(
		    (presentEnd - presentStart) * 1000 / CLOCKS_PER_SEC
		);
        // ----------------------------------------------------
        // Actualizar rotacion
        // ----------------------------------------------------

        //angleX += rotationSpeed;
        //angleY += rotationSpeed * 0.7f;

        delay(20);
    }


    // --------------------------------------------------------
    // Finalizar video
    // --------------------------------------------------------
	    Mouse::Shutdown();
    	Video::Shutdown();

	    /* Guardar mundo al salir */

	    if (worldFileName[0] != '\0')
	    {
	        if (SaveWorld(
	            worldFileName,
	            worldName,
	            world,
	            cameraX,
	            cameraY,
	            cameraZ,
	            hotbarSlots,
				creativeMode))
	        {
	            printf("\nMUNDO GUARDADO AL SALIR: %s\n",
	                worldFileName);
	        }
	        else
	        {
	            printf("\nERROR AL GUARDAR EL MUNDO: %s\n",
	                worldFileName);
	        }
	    }
	    else
	    {
	        printf("\nERROR: NOMBRE DE ARCHIVO VACIO.\n");
	    }

	    return 0;
}

