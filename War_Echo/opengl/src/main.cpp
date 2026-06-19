#include <cstddef>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>


using namespace std;
void t(){
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

}
void rederer(){
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); 
    glClear(GL_COLOR_BUFFER_BIT);
  
}
int main(int argc, char **argv) {
  glfwInit();
  t();
  glewInit();
  int w;
  GLFWwindow* window=glfwCreateWindow(600,500,"janela opengl ",NULL,NULL);
 
      glfwMakeContextCurrent(window);
  while (!glfwWindowShouldClose(window)) {
  
   if(window==NULL){
    cout<<"erro";
   }
    rederer();
      //cout<<"entrou";
      glfwSwapBuffers(window);
  
    glfwPollEvents();

  
  }
  glfwTerminate();
    return 0;
}
