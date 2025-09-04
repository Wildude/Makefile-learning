in vec3 position;
in vec3 color;
out vec3 passedcol;
uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
void main()
{
    gl_Position = projectionMatrix * modelMatrix *
    vec4(position, 1.0);
    passedcol = color;
}