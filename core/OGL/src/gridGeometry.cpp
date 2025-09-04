#include <gridGeometry.hpp>
#include <Basic.hpp>
GeoGrid::GeoGrid(float size , int divisions , 
    vflt gridColor, 
    vflt centerColor
    ): Geometry(divisions * 4 + 4){
    float deltaSize = size / divisions;
    vflt values;
    for(int n = 0; n < divisions + 1; n++)
    values.push_back(-size/2 + n * deltaSize);
    std::vector<vflt> positionList, colorList;
    // add vertical lines
    for (float x : values)
    {
        positionList.push_back( vflt({x, -size/2, 0}) );
        positionList.push_back( vflt({x,  size/2, 0}) );
        if (x == 0)
        {
            colorList.push_back(centerColor);
            colorList.push_back(centerColor);
        }
        else
        {
            colorList.push_back(gridColor);
            colorList.push_back(gridColor);
        }
    }
    // add horizontal lines
    for (float y : values)
    {
        positionList.push_back( vflt({-size/2, y, 0}) );
        positionList.push_back( vflt({ size/2, y, 0}) );
        if (y == 0)
        {
            colorList.push_back(centerColor);
            colorList.push_back(centerColor);
        }
        else
        {
            colorList.push_back(gridColor);
            colorList.push_back(gridColor);
        }
    }
    vflt positionData = flatten(positionList), colorData = flatten(colorList);
    addAttribute("vec3", "vertexPosition", positionData);
    addAttribute("vec3", "vertexColor", colorData);
}
