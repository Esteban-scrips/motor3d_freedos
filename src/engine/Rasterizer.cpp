
#include "Rasterizer.h"
#include <string.h>


static float Edge(
    float ax, float ay,
    float bx, float by,
    float px, float py
)
{
    return (px - ax) * (by - ay) -
           (py - ay) * (bx - ax);
}

// NUEVA FUNCION: colocar debajo de Edge().
static int ScanlineIntersection(
    float scanY,
    int x0, int y0,
    int x1, int y1,
    float *result
)
{
    float minY;
    float maxY;

    if (y0 == y1)
        return 0;

    minY = (float)(y0 < y1 ? y0 : y1);
    maxY = (float)(y0 > y1 ? y0 : y1);

    if (scanY < minY || scanY >= maxY)
        return 0;

    *result =
        (float)x0 +
        (scanY - (float)y0) *
        (float)(x1 - x0) /
        (float)(y1 - y0);

    return 1;
}

void Rasterizer::DrawTriangle(
    Renderer &renderer,
    ZBuffer &zbuffer,
    int x0, int y0, float z0,
    int x1, int y1, float z1,
    int x2, int y2, float z2,
    unsigned char color
)
{

    int minX, maxX;
    int minY, maxY;
    int x, y;
    int index;
    int width;

    float area;
    float invArea;
    float w0, w1, w2;
    float px, py;
    float z;

    unsigned char *pixels;
    float *depth;

    pixels = renderer.GetBuffer();
    depth = zbuffer.GetBuffer();

    if (!pixels || !depth)
        return;

    width = renderer.GetWidth();

    minX = x0;
    if (x1 < minX) minX = x1;
    if (x2 < minX) minX = x2;

    maxX = x0;
    if (x1 > maxX) maxX = x1;
    if (x2 > maxX) maxX = x2;

    minY = y0;
    if (y1 < minY) minY = y1;
    if (y2 < minY) minY = y2;

    maxY = y0;
    if (y1 > maxY) maxY = y1;
    if (y2 > maxY) maxY = y2;

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;

    if (maxX >= renderer.GetWidth())
        maxX = renderer.GetWidth() - 1;

    if (maxY >= renderer.GetHeight())
        maxY = renderer.GetHeight() - 1;

    if (minX > maxX || minY > maxY)
        return;

    area = Edge(
        (float)x0, (float)y0,
        (float)x1, (float)y1,
        (float)x2, (float)y2
    );

    if (area >= 0.0f)
        return;

    invArea = 1.0f / area;

    for (y = minY; y <= maxY; y++)
    {
        for (x = minX; x <= maxX; x++)
        {
            px = (float)x + 0.5f;
            py = (float)y + 0.5f;

            w0 = Edge(
                (float)x1, (float)y1,
                (float)x2, (float)y2,
                px, py
            ) * invArea;

            w1 = Edge(
                (float)x2, (float)y2,
                (float)x0, (float)y0,
                px, py
            ) * invArea;

            w2 = 1.0f - w0 - w1;

            if (w0 >= 0.0f &&
                w1 >= 0.0f &&
                w2 >= 0.0f)
            {
                z = w0 * z0 +
                    w1 * z1 +
                    w2 * z2;

                index = y * width + x;

                if (z < depth[index])
                {
                    depth[index] = z;
                    pixels[index] = color;
                }
            }
        }
    }
}


void Rasterizer::DrawTexturedTriangle(
    Renderer &renderer,
    ZBuffer &zbuffer,
    Texture &texture,
    int transparent,

    int x0, int y0, float z0, float u0, float v0,
    int x1, int y1, float z1, float u1, float v1,
    int x2, int y2, float z2, float u2, float v2
)
{
   	int src;
    int dst;

    int r, g, b;
    int pr, pg, pb;

    int bestIndex;
    int bestDistance;
    int distance;
    int i;

	int minX, maxX, minY, maxY;
    int x, y, index;
    int width, textureWidth, textureHeight;
    int tx, ty;
	
	float scanY;
	float intersection;
	float leftX, rightX;

	int xStart, xEnd;
	int found;
	int steps;

	
    float area, invArea;
	

	
    float rowE0, rowE1, rowE2;

    float de0dx, de1dx, de2dx;
    float de0dy, de1dy, de2dy;

    float reciprocalZ0;
    float reciprocalZ1;

	float u0Block, v0Block;
	float u1Block, v1Block;

	float stepU, stepV;


	int blockSize;
	int blockPixel;

    float iz0, iz1, iz2;
    float invZ;
    float u, v;

    float z, zRow, dzdx, dzdy;

    float invZRow, dinvZdx, dinvZdy;

    float uRow, vRow;
    float duDx, dvDx;
    float duDy, dvDy;

	float edgeSign;

    unsigned char *pixels;
    unsigned char *texturePixels;
	unsigned char *textureRow;
    float *depth;

    if (!texture.IsValid())
        return;

    pixels = renderer.GetBuffer();
    depth = zbuffer.GetBuffer();
    texturePixels = texture.GetPixels();

    if (!pixels || !depth || !texturePixels)
        return;

    width = renderer.GetWidth();

    textureWidth = texture.GetWidth();
    textureHeight = texture.GetHeight();

    if (textureWidth <= 0 || textureHeight <= 0)
        return;

    if (z0 <= 0.0f || z1 <= 0.0f || z2 <= 0.0f)
        return;

    iz0 = 1.0f / z0;
    iz1 = 1.0f / z1;
    iz2 = 1.0f / z2;

    minX = x0;
    if (x1 < minX) minX = x1;
    if (x2 < minX) minX = x2;

    maxX = x0;
    if (x1 > maxX) maxX = x1;
    if (x2 > maxX) maxX = x2;

    minY = y0;
    if (y1 < minY) minY = y1;
    if (y2 < minY) minY = y2;

    maxY = y0;
    if (y1 > maxY) maxY = y1;
    if (y2 > maxY) maxY = y2;

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;

    if (maxX >= renderer.GetWidth())
        maxX = renderer.GetWidth() - 1;

    if (maxY >= renderer.GetHeight())
        maxY = renderer.GetHeight() - 1;

    if (minX > maxX || minY > maxY)
        return;

    area = Edge(
    	(float)x0, (float)y0,
    	(float)x1, (float)y1,
    	(float)x2, (float)y2
	);

	if (area == 0.0f)
    	return;

	edgeSign = 1.0f;

	if (area < 0.0f)
	{
    	edgeSign = -1.0f;
    	area = -area;
	}

	invArea = 1.0f / area;

    // Incrementos de las funciones Edge.
    de0dx = (float)(y2 - y1);
    de0dy = (float)(x1 - x2);

    de1dx = (float)(y0 - y2);
    de1dy = (float)(x2 - x0);

    de2dx = (float)(y1 - y0);
    de2dy = (float)(x0 - x1);
	
	de0dx *= edgeSign;
	de0dy *= edgeSign;

	de1dx *= edgeSign;
	de1dy *= edgeSign;

	de2dx *= edgeSign;
	de2dy *= edgeSign;	
	
    // Valores iniciales en el primer pixel.
    rowE0 = Edge(
        (float)x1, (float)y1,
        (float)x2, (float)y2,
        (float)minX + 0.5f,
        (float)minY + 0.5f
    );

    rowE1 = Edge(
        (float)x2, (float)y2,
        (float)x0, (float)y0,
        (float)minX + 0.5f,
        (float)minY + 0.5f
    );

    rowE2 = Edge(
        (float)x0, (float)y0,
        (float)x1, (float)y1,
        (float)minX + 0.5f,
        (float)minY + 0.5f
    );
	
	rowE0 *= edgeSign;
	rowE1 *= edgeSign;
	rowE2 *= edgeSign;
    // Incrementos de profundidad.
    dzdx = (
        de0dx * z0 +
        de1dx * z1 +
        de2dx * z2
    ) * invArea;

    dzdy = (
        de0dy * z0 +
        de1dy * z1 +
        de2dy * z2
    ) * invArea;

    // Incrementos de 1/Z.
    dinvZdx = (
        de0dx * iz0 +
        de1dx * iz1 +
        de2dx * iz2
    ) * invArea;

    dinvZdy = (
        de0dy * iz0 +
        de1dy * iz1 +
        de2dy * iz2
    ) * invArea;

    // Incrementos de U/Z.
    duDx = (
        de0dx * u0 * iz0 +
        de1dx * u1 * iz1 +
        de2dx * u2 * iz2
    ) * invArea;

    duDy = (
        de0dy * u0 * iz0 +
        de1dy * u1 * iz1 +
        de2dy * u2 * iz2
    ) * invArea;

    // Incrementos de V/Z.
    dvDx = (
        de0dx * v0 * iz0 +
        de1dx * v1 * iz1 +
        de2dx * v2 * iz2
    ) * invArea;

    dvDy = (
        de0dy * v0 * iz0 +
        de1dy * v1 * iz1 +
        de2dy * v2 * iz2
    ) * invArea;

    // Recorrer filas.
    // Recorrer solamente los pixeles dentro del triangulo.
for (y = minY; y <= maxY; y++)
{
    scanY = (float)y + 0.5f;

    found = 0;
    leftX = 0.0f;
    rightX = 0.0f;

    // Interseccion con el primer lado.
    if (ScanlineIntersection(
        scanY, x0, y0, x1, y1, &intersection))
    {
        leftX = intersection;
        rightX = intersection;
        found++;
    }

    // Interseccion con el segundo lado.
    if (ScanlineIntersection(
        scanY, x1, y1, x2, y2, &intersection))
    {
        if (!found || intersection < leftX)
            leftX = intersection;

        if (!found || intersection > rightX)
            rightX = intersection;

        found++;
    }

    // Interseccion con el tercer lado.
    if (ScanlineIntersection(
        scanY, x2, y2, x0, y0, &intersection))
    {
        if (!found || intersection < leftX)
            leftX = intersection;

        if (!found || intersection > rightX)
            rightX = intersection;

        found++;
    }

    if (found < 2)
        continue;

    // Convertir los extremos a coordenadas de pixel.
    xStart = (int)(leftX - 0.5f);

    if ((float)xStart < leftX - 0.5f)
        xStart++;

    xEnd = (int)(rightX - 0.5f);

    if ((float)xEnd > rightX - 0.5f)
        xEnd--;

    if (xStart < minX)
        xStart = minX;

    if (xEnd > maxX)
        xEnd = maxX;

    if (xStart > xEnd)
        continue;

    // Valores iniciales de interpolacion.
    zRow = (
        rowE0 * z0 +
        rowE1 * z1 +
        rowE2 * z2
    ) * invArea;

    invZRow = (
        rowE0 * iz0 +
        rowE1 * iz1 +
        rowE2 * iz2
    ) * invArea;

    uRow = (
        rowE0 * u0 * iz0 +
        rowE1 * u1 * iz1 +
        rowE2 * u2 * iz2
    ) * invArea;

    vRow = (
        rowE0 * v0 * iz0 +
        rowE1 * v1 * iz1 +
        rowE2 * v2 * iz2
    ) * invArea;

    // Avanzar desde minX hasta el primer pixel del intervalo.
    steps = xStart - minX;

    z = zRow + dzdx * (float)steps;
    invZ = invZRow + dinvZdx * (float)steps;
    u = uRow + duDx * (float)steps;
    v = vRow + dvDx * (float)steps;

    index = y * width + xStart;

    // Dibujar solamente el intervalo horizontal.
    // Dibujar por bloques de 4 pixeles.
	x = xStart;

	while (x <= xEnd)
	{
    	blockSize = 8;

    	if (x + blockSize - 1 > xEnd)
    	    blockSize = xEnd - x + 1;

    	// Valores de perspectiva al comienzo del bloque.
    	reciprocalZ0 = 0.0f;

    	if (invZ > 0.0f)
    	    reciprocalZ0 = 1.0f / invZ;

    	u0Block = u * reciprocalZ0;
    	v0Block = v * reciprocalZ0;

    	// Valores al final del bloque.
    	reciprocalZ1 = 0.0f;

    	if (invZ + dinvZdx * (float)blockSize > 0.0f)
    	{
    	    reciprocalZ1 =
    	        1.0f / (invZ + dinvZdx * (float)blockSize);
    	}

    	u1Block =
    	    (u + duDx * (float)blockSize) * reciprocalZ1;

    	v1Block =
    	    (v + dvDx * (float)blockSize) * reciprocalZ1;

    	stepU = (u1Block - u0Block) / (float)blockSize;
    	stepV = (v1Block - v0Block) / (float)blockSize;

    	// Dibujar los pixeles del bloque.
    	for (blockPixel = 0; blockPixel < blockSize; blockPixel++)
    	{
    	    if (z < depth[index] && invZ > 0.0f)
    	    {
    	        tx = (int)(u0Block * textureWidth);
    	        ty = (int)((1.0f - v0Block) * textureHeight);
	
    	        if (tx < 0) tx = 0;
    	        if (tx >= textureWidth)
    	            tx = textureWidth - 1;

    	        if (ty < 0) ty = 0;
    	        if (ty >= textureHeight)
    	            ty = textureHeight - 1;



    	        textureRow = texturePixels + ty * textureWidth;

				src = textureRow[tx];

				if (transparent)
				{
	    			/* Dibujar solamente el borde de la textura. */
				    if (tx == 0 || tx == textureWidth - 1 ||
				        ty == 0 || ty == textureHeight - 1)
				    {
				     	pixels[index] = (unsigned char)src;
				    }
				}
				else
				{
				    depth[index] = z;
				    pixels[index] = (unsigned char)src;
				}
    	    }

    	    u0Block += stepU;
    	    v0Block += stepV;

    	    z += dzdx;
    	    invZ += dinvZdx;
    	    u += duDx;
    	    v += dvDx;

    	    index++;
    	    x++;
    	}
	}

    // Siguiente fila.
    rowE0 += de0dy;
    rowE1 += de1dy;
    rowE2 += de2dy;
}
}


