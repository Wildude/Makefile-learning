in vec3 passedcol;
out vec4 fragColor;
void main()
{
    fragColor = vec4(passedcol.r, passedcol.g, passedcol.b, 1.0);
}