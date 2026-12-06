#include "Graphics.h"
//#include <gl/GL.h>

#include <GLFW/glfw3.h>
#include <cmath>
#include "Application.h"

#include <iostream>

#include "Vox/Vox.h"

#define GLM_ENABLE_EXPERIMENTAL // Often required for GTX extensions
#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>


struct MyVoxel : Vox::Voxel
{
	int8_t my_stuff;
};

int main()
{
	Application* app = new Application();
	int stat = app->Run();
	delete app;
	return stat;

	//Vox::Grid<MyVoxel> voxel_grid;
	//voxel_grid.Init(1024, 1024, 1024, 128);

	//auto& chunk = voxel_grid.GetChunkAtChunkCoordinate(0, 0, 0);

	//chunk.SetDensityAtCoordinate(127/2, 10, 10, 10);
	//chunk.SetDensityAtCoordinate(127/2, 11, 10, 10);
	//chunk.SetDensityAtCoordinate(127/2, 12, 10, 10);

	//chunk.SetDensityAtCoordinate(127, 10, 10, 11);
	//chunk.SetDensityAtCoordinate(127, 11, 10, 11);
	//chunk.SetDensityAtCoordinate(127, 12, 10, 11);
	//
	//chunk.SetDensityAtCoordinate(127, 10, 10, 12);
	//chunk.SetDensityAtCoordinate(127, 11, 10, 12);
	//chunk.SetDensityAtCoordinate(127, 12, 10, 12);

	//chunk.SetDensityAtCoordinate(127, 10, 11, 10);
	//chunk.SetDensityAtCoordinate(127, 11, 11, 10);
	//chunk.SetDensityAtCoordinate(127, 12, 11, 10);
	//										
	//chunk.SetDensityAtCoordinate(127, 10, 11, 11);
	//chunk.SetDensityAtCoordinate(127, 11, 11, 11);
	//chunk.SetDensityAtCoordinate(127, 12, 11, 11);
	//										
	//chunk.SetDensityAtCoordinate(127, 10, 11, 12);
	//chunk.SetDensityAtCoordinate(127, 11, 11, 12);
	//chunk.SetDensityAtCoordinate(127, 12, 11, 12);

	//glm::vec3 normal = chunk.GetNormalOfVoxel(11, 10, 11);

	//std::cout << "normal is " << glm::to_string(normal) << '\n';

	//return 10;
}