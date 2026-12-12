#include "ModelRenderer.h"

#include "Matrix.h"
#include "Rasterizer.h"
#include <time.h>
#include <stdlib.h>

struct ClipVertex
{
    Vector3 position;
    float u;
    float v;
};

static ClipVertex Interpolate(
    const ClipVertex &a,
    const ClipVertex &b,
    float t
)
{
    ClipVertex result;

    result.position.x =
        a.position.x + (b.position.x - a.position.x) * t;

    result.position.y =
        a.position.y + (b.position.y - a.position.y) * t;

    result.position.z =
        a.position.z + (b.position.z - a.position.z) * t;

    result.u = a.u + (b.u - a.u) * t;
    result.v = a.v + (b.v - a.v) * t;

    return result;
}

static int ClipNearPlane(
    const ClipVertex input[3],
    ClipVertex output[4],
    float nearPlane
)
{
    int count;
    int i;

    ClipVertex previous;
    ClipVertex current;

    int previousInside;
    int currentInside;

    float t;

    count = 0;

    previous = input[2];
    previousInside = previous.position.z >= nearPlane;

    for (i = 0; i < 3; i++)
    {
        current = input[i];
        currentInside = current.position.z >= nearPlane;

        if (currentInside)
        {
            if (!previousInside)
            {
                t = (nearPlane - previous.position.z) /
                    (current.position.z - previous.position.z);

                output[count++] = Interpolate(previous, current, t);
            }

            output[count++] = current;
        }
        else if (previousInside)
        {
            t = (nearPlane - previous.position.z) /
                (current.position.z - previous.position.z);

            output[count++] = Interpolate(previous, current, t);
        }

        previous = current;
        previousInside = currentInside;
    }

    return count;
}

static void DrawDepthLine(
    Renderer &renderer,
    ZBuffer &zbuffer,
    int x1, int y1, float z1,
    int x2, int y2, float z2,
    unsigned char color
)
{
    int dx, dy;
    int sx, sy;
    int error;
    int e2;
    int steps;
    int i;

    float z;
    float zStep;

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);

    sx = x1 < x2 ? 1 : -1;
    sy = y1 < y2 ? 1 : -1;

    steps = dx > dy ? dx : dy;

    if (steps == 0)
    {
        if (zbuffer.TestAndSet(x1, y1, z1))
            renderer.PutPixel(x1, y1, color);

        return;
    }

    z = z1;
    zStep = (z2 - z1) / (float)steps;

    error = dx - dy;

    for (i = 0; i <= steps; i++)
    {
        if (zbuffer.TestAndSet(x1, y1, z))
            renderer.PutPixel(x1, y1, color);

        e2 = error * 2;

        if (e2 > -dy)
        {
            error -= dy;
            x1 += sx;
        }

        if (e2 < dx)
        {
            error += dx;
            y1 += sy;
        }

        z += zStep;
    }
}

ModelRenderer::ModelRenderer()
{	
	culledTriangles = 0;
	rasterizedTriangles = 0;
    projected = 0;
    capacity = 0;
	transformTime = 0;
    triangleTime = 0;
    rasterTime = 0;
}

ModelRenderer::~ModelRenderer()
{
    if (projected)
        free(projected);
}

int ModelRenderer::EnsureCapacity(int count)
{
    ProjectedVertex *newBuffer;

    if (count <= capacity)
        return 1;

    newBuffer = (ProjectedVertex *)realloc(
        projected,
        sizeof(ProjectedVertex) * count
    );

    if (!newBuffer)
        return 0;

    projected = newBuffer;
    capacity = count;

    return 1;
}

void ModelRenderer::Draw(
    Model &model,
    Renderer &renderer,
    ZBuffer &zbuffer,
    Camera &camera,
    float angleX,
    float angleY,
    unsigned char color,
    TextureManager *textureManager
)
{
    const Vector3 *vertices;
    const ModelTexCoord *texCoords;
    const ModelTriangle *triangles;
	const ModelLine *lines;
	int lineCount;

    Matrix4 rotationX;
    Matrix4 rotationY;
    Matrix4 rotation;

	clock_t startTime;
	clock_t endTime;
	clock_t rasterStart;
	clock_t rasterEnd;

	unsigned long rasterTicks;

	rasterTicks = 0;
	culledTriangles = 0;
	rasterizedTriangles = 0;

    int vertexCount;
    int texCoordCount;
    int triangleCount;

    int i;

        vertices = model.GetVertices();
    texCoords = model.GetTexCoords();
    triangles = model.GetTriangles();

	lines = model.GetLines();
	lineCount = model.GetLineCount();

    vertexCount = model.GetVertexCount();
    texCoordCount = model.GetTexCoordCount();
    triangleCount = model.GetTriangleCount();

    if (!vertices || vertexCount <= 0)
    	return;

	if (!triangles && !lines)
    	return;

    if (!EnsureCapacity(vertexCount))
        return;

    rotationX.RotateX(angleX);
    rotationY.RotateY(angleY);

    rotation = rotationY * rotationX;

    // Medir transformacion de vertices.
    startTime = clock();

    for (i = 0; i < vertexCount; i++)
    {
        Vector3 rotated;

        rotated = rotation.Transform(vertices[i]);

        projected[i].transformed =
            camera.WorldToCamera(rotated);
    }

	// Procesar lineas del modelo.
	for (i = 0; i < lineCount; i++)
	{
	    Vector3 p1;
	    Vector3 p2;
	    Vector3 temp;

	    float nearZ;
	    float t;

	    int x1, y1;
	    int x2, y2;

	    float z1, z2;

	    p1 = projected[lines[i].a].transformed;
	    p2 = projected[lines[i].b].transformed;

	    nearZ = camera.GetNearPlane() + 0.001f;

	    // Ambos extremos detras de la camara.
	    if (p1.z <= nearZ && p2.z <= nearZ)
	        continue;
	
	    // Recortar primer extremo.
	    if (p1.z <= nearZ)
	    {
	        t = (nearZ - p1.z) / (p2.z - p1.z);
	
	        temp.x = p1.x + (p2.x - p1.x) * t;
	        temp.y = p1.y + (p2.y - p1.y) * t;
	        temp.z = nearZ;
	
	        p1 = temp;
	    }
	
	    // Recortar segundo extremo.
	    if (p2.z <= nearZ)
	    {
	        t = (nearZ - p2.z) / (p1.z - p2.z);
	
	        temp.x = p2.x + (p1.x - p2.x) * t;
	        temp.y = p2.y + (p1.y - p2.y) * t;
	        temp.z = nearZ;
	
	        p2 = temp;
	    }

	    if (!camera.ProjectCamera(
	        p1,
	        renderer.GetWidth(),
	        renderer.GetHeight(),
	        x1, y1, z1))
	        continue;

	    if (!camera.ProjectCamera(
	        p2,
	        renderer.GetWidth(),
	        renderer.GetHeight(),
	        x2, y2, z2))
	        continue;
	
	    DrawDepthLine(
	        renderer,
	        zbuffer,
	        x1, y1, z1,
	        x2, y2, z2,
	        lines[i].color
		);
	}

    endTime = clock();

    transformTime = (unsigned long)(
        (endTime - startTime) * 1000 / CLOCKS_PER_SEC
    );

    // Medir procesamiento de triangulos.
    startTime = clock();
    // Procesar triangulos.
   	// Procesar triangulos en dos pasadas.
	int pass;

	for (pass = 0; pass < 2; pass++)
	{
    	for (i = 0; i < triangleCount; i++)
    	{
        // GLASS tiene textureID = 1.
        // GLASS y LGLAS usan transparencia.
		if (pass == 0 &&
		    (triangles[i].textureID == 1 ||
		     triangles[i].textureID == 71))
		    continue;

		if (pass == 1 &&
		    triangles[i].textureID != 1 &&
		    triangles[i].textureID != 71)
		    continue;

        int a, b, c;
        int ta, tb, tc;

        int polygonCount;
        int j;

        float area;

        int screenX[4];
        int screenY[4];

        float depth[4];

        ClipVertex input[3];
        ClipVertex polygon[4];

        Texture *texture;

        a = triangles[i].a;
        b = triangles[i].b;
        c = triangles[i].c;

        ta = triangles[i].ta;
        tb = triangles[i].tb;
        tc = triangles[i].tc;

        texture = 0;

        if (textureManager)
        {
            texture = textureManager->GetTexture(
                triangles[i].textureID
            );
        }

        // Obtener posiciones en espacio de camara.
        input[0].position = projected[a].transformed;
        input[1].position = projected[b].transformed;
        input[2].position = projected[c].transformed;

        // Obtener coordenadas UV.
        if (texture &&
            texCoords &&
            ta >= 0 && ta < texCoordCount &&
            tb >= 0 && tb < texCoordCount &&
            tc >= 0 && tc < texCoordCount)
        {
            input[0].u = texCoords[ta].u;
            input[0].v = texCoords[ta].v;

            input[1].u = texCoords[tb].u;
            input[1].v = texCoords[tb].v;

            input[2].u = texCoords[tc].u;
            input[2].v = texCoords[tc].v;
        }
        else
        {
            texture = 0;

            input[0].u = 0.0f;
            input[0].v = 0.0f;

            input[1].u = 0.0f;
            input[1].v = 0.0f;

            input[2].u = 0.0f;
            input[2].v = 0.0f;
        }

        // Recortar contra el plano cercano.
        polygonCount = ClipNearPlane(
            input,
            polygon,
			camera.GetNearPlane() + 0.001f
        );

        if (polygonCount < 3)
            continue;

        // Proyectar los vertices resultantes.
        for (j = 0; j < polygonCount; j++)
        {
            if (!camera.ProjectCamera(
                polygon[j].position,
                renderer.GetWidth(),
                renderer.GetHeight(),
                screenX[j],
                screenY[j],
                depth[j]))
            {
                break;
            }
        }

        if (j != polygonCount)
            continue;

        // Triangular el poligono recortado.
        for (j = 1; j < polygonCount - 1; j++)
        {
            int i0, i1, i2;

            i0 = 0;
            i1 = j;
            i2 = j + 1;

            area =
                (float)(screenX[i1] - screenX[i0]) *
                (float)(screenY[i2] - screenY[i0]) -
                (float)(screenY[i1] - screenY[i0]) *
                (float)(screenX[i2] - screenX[i0]);

            // Backface culling.
            // Backface culling: conservar las dos caras del vidrio.
			if (area <= 0.0f && pass == 0)
			{
			    culledTriangles++;
			    continue;
			}

			rasterizedTriangles++;
            if (texture)
            {

                rasterStart = clock();

				Rasterizer::DrawTexturedTriangle(
   					renderer,
				    zbuffer,
				    *texture,

				    pass == 1,

    				screenX[i0],
    				screenY[i0],
    				depth[i0],
    				polygon[i0].u,
    				polygon[i0].v,

    				screenX[i1],
    				screenY[i1],
    				depth[i1],
    				polygon[i1].u,
    				polygon[i1].v,

    				screenX[i2],
    				screenY[i2],
    				depth[i2],
    				polygon[i2].u,
    				polygon[i2].v
				);

				rasterEnd = clock();

				rasterTicks += (unsigned long)(
    				rasterEnd - rasterStart
				
                );
            }
            else
            {
                rasterStart = clock();

                Rasterizer::DrawTriangle(
                    renderer,
                    zbuffer,

                    screenX[i0],
                    screenY[i0],
                    depth[i0],

                    screenX[i1],
                    screenY[i1],
                    depth[i1],

                    screenX[i2],
                    screenY[i2],
                    depth[i2],

                    triangles[i].color
                );

                rasterEnd = clock();

                rasterTicks += (unsigned long)(
                    rasterEnd - rasterStart
                );
               } 
            }
        }
    }

    endTime = clock();

    triangleTime = (unsigned long)(
        (endTime - startTime) * 1000 / CLOCKS_PER_SEC
    );

    rasterTime = (unsigned long)(
        rasterTicks * 1000 / CLOCKS_PER_SEC
    );
}
unsigned long ModelRenderer::GetTransformTime() const
{
    return transformTime;
}

unsigned long ModelRenderer::GetTriangleTime() const
{
    return triangleTime;
}

unsigned long ModelRenderer::GetRasterTime() const
{
    return rasterTime;
}

unsigned long ModelRenderer::GetCulledTriangles() const
{
    return culledTriangles;
}

unsigned long ModelRenderer::GetRasterizedTriangles() const
{
    return rasterizedTriangles;
}
