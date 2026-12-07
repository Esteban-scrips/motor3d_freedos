
#ifndef MODELRENDERER_H
#define MODELRENDERER_H

#include "Model.h"
#include "Renderer.h"
#include "Camera.h"
#include "../graphics/ZBuffer.h"
#include "../graphics/Texture.h"
#include "../graphics/TextureManager.h"

struct ProjectedVertex
{
    int x;
    int y;
    float depth;
    Vector3 transformed;
    int visible;
};

class ModelRenderer
{
private:
    ProjectedVertex *projected;
    int capacity;

    int EnsureCapacity(int count);
	unsigned long culledTriangles;
	unsigned long rasterizedTriangles;
	unsigned long transformTime;
	unsigned long triangleTime;
	unsigned long rasterTime;

public:
    ModelRenderer();
    ~ModelRenderer();
	unsigned long GetCulledTriangles() const;
	unsigned long GetRasterizedTriangles() const;
	unsigned long GetTransformTime() const;
	unsigned long GetTriangleTime() const;
	unsigned long GetRasterTime() const;
    
	void Draw(
    	Model &model,
    	Renderer &renderer,
    	ZBuffer &zbuffer,
    	Camera &camera,
    	float angleX,
    	float angleY,
    	unsigned char color,
    	TextureManager *textureManager = 0
);
};

#endif

