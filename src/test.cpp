#include <MCGL.hpp>
MCGL::GPU* gpu;
MCGL::GameObject* obj;
MCGL::Instance* instance;
void Update(){
	gpu->Flush();
	gpu->SetTransform(MCGL::mat4(1.0f), "transform");
	obj->Render();
	gpu->SetTransform2D(instance->windowSize, "transform");
	MCGL::UI::Print("Hello World!");
	MCGL::UI::Print("MORE TEXT!");

}
std::vector<float> vertices = {
	0.0,0.5,0.0,	0.5, 0.0,
	-0.5,-0.5,0.0,	0.0, 1.0,
	0.5,-0.5,0.0,	1.0, 1.0
};
int main() {
	instance=new MCGL::Instance(MCGL::ivec2(0,0), "MCGL test", false, false);
	instance->SetBackgroundColor(MCGL::vec3(0.4, 0.6, 1.0));
	gpu = new MCGL::GPU;
	gpu->CompileShaders();
	unsigned int id = gpu->RegisterTexture2D_S(0, MCGL::UI::bitmap, MCGL::UI::bitmapSize);
	gpu->UseTexture2D(0, "objectTexture");
	obj = new MCGL::GameObject(vertices, 3, 5);
	obj->SetUsage(0, 0, 3);
	obj->SetUsage(1, 3, 2);
	instance->Start(Update);
	gpu->DeleteTexture2D(id);
	delete obj;
	delete gpu;
	delete instance;
}