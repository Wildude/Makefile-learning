#pragma once
#include <MatrixFunctions.hpp>
#include <queue>
#include <algorithm>
namespace Matf = MatrixFunctions;
enum ObjType{
    OBJ_BASE,
    OBJ_CAMERA,
    OBJ_GEO,
    OBJ_MESH,
    OBJ_LIGHT
};
class Object3D{
    protected:
    MatrixfND transform;
    Object3D* parent;
    std::vector<Object3D*> children;
    ObjType type;   
    public:
    //
    void setType(ObjType tp);
    std::vector<Object3D*>& getChildren();
    ObjType getType() const;
    const char* getOBJType();
    //
    Object3D(ObjType otype = OBJ_BASE);
    const Object3D& operator=(const Object3D& other);
    Object3D(const Object3D& other);
    Object3D(const MatrixfND& transform_, Object3D* parent_ = NULL);
    //
    void setParent(Object3D& parent_);
    void setParent(Object3D* parent_);
    void add(Object3D& child);
    void add(Object3D* child);
    void remove(Object3D* child);
    void remove(Object3D& child);
    MatrixfND getWorldMatrix() const;
    MatrixfND getLocalMatrix() const;
    std::vector<Object3D*> getDescendentList();
    virtual void applyMatrix(const MatrixfND& mat, bool local);
    /*inline*/ void translate(float x, float y, float z, bool local);
    //
    /*inline*/ void rotateX(float angle, bool local);
    /*inline*/ void rotateY(float angle, bool local);
    /*inline*/ void rotateZ(float angle, bool local);
    //
    void setLocalPosition(const vfND& pos);
    /*inline*/ void scale(float s, bool local);
    /*inline*/ void lookAt(const vfND& target);
    /*inline*/ void setDirection(const vfND& direction);
    //
    vfND getLocalPosition() const;
    vfND getWorldPosition() const; 
    /*inline*/ MatrixfND getRotationMatrix() const; 
    /*inline*/ vfND getDirection() const;
    /*inline*/ const MatrixfND& getTransform() const;
    /*inline*/ MatrixfND& getTransform();
};
// since Scene and group classes donot add any functionality, 
// it's better if they are aliases instead of children of Object3D.
typedef Object3D Scene;
typedef Object3D Group;