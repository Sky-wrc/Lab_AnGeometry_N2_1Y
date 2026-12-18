#ifndef _MESH_HPP_
#define _MESH_HPP_

#include <iostream>
#include <cstddef>
#include "matrix.hpp"

template <typename T>
class Mesh {
private:
    Vertex<T>* vertices;
    size_t vertexAmount;
    size_t vertexCapacity;
    size_t** faces;
    size_t faceAmount;
    size_t faceCapacity;
    void destroy();
    void ensureVertexCapacity();
    void ensureFaceCapacity();
public:
    Mesh();
    Mesh(const Mesh<T>& other);
    Mesh<T>& operator=(const Mesh<T>& other);
    ~Mesh();

    size_t addVertex(const PointVector<T>& position, const PointVector<T>& normal);
    size_t addFace(size_t i0, size_t i1, size_t i2);
    size_t vertexCount() const;
    size_t faceCount() const;
    Vertex<T>& vertex(size_t index);
    void face(size_t index, size_t& i0, size_t& i1, size_t& i2) const;
    PointVector<T> faceNormal(size_t index) const;
    void computeVertexNormals();
};

template <typename T>
void Mesh<T>::destroy() {
    delete[] vertices;
    vertices = nullptr;
    vertexAmount = 0;
    vertexCapacity = 0;
    if (faces != nullptr) {
        for (size_t i = 0; i < faceAmount; i++)
            delete[] faces[i];
        delete[] faces;
        faces = nullptr;
    }
    faceAmount = 0;
    faceCapacity = 0;
}

template <typename T>
Mesh<T>::Mesh() : vertices(nullptr), vertexAmount(0), vertexCapacity(0), faces(nullptr), faceAmount(0), faceCapacity(0) {}

template <typename T>
Mesh<T>::Mesh(const Mesh<T>& other) : vertices(nullptr), vertexAmount(0), vertexCapacity(0), faces(nullptr), faceAmount(0), faceCapacity(0) {
    *this = other;
}

template <typename T>
Mesh<T>& Mesh<T>::operator=(const Mesh<T>& other) {
    if (this == &other)
        return *this;
    Vertex<T>* newVertices = nullptr;
    size_t newVertexCount = other.vertexAmount;
    if (newVertexCount > 0) {
        newVertices = new Vertex<T>[newVertexCount];
        for (size_t i = 0; i < newVertexCount; i++)
            newVertices[i] = other.vertices[i];
    }
    size_t** newFaces = nullptr;
    size_t newFaceCount = other.faceAmount;
    if (newFaceCount > 0) {
        newFaces = new size_t*[newFaceCount];
        for (size_t i = 0; i < newFaceCount; i++) {
            newFaces[i] = new size_t[3];
            newFaces[i][0] = other.faces[i][0];
            newFaces[i][1] = other.faces[i][1];
            newFaces[i][2] = other.faces[i][2];
        }
    }
    destroy();
    vertices = newVertices;
    vertexAmount = newVertexCount;
    vertexCapacity = newVertexCount;
    faces = newFaces;
    faceAmount = newFaceCount;
    faceCapacity = newFaceCount;
    return *this;
}

template <typename T>
Mesh<T>::~Mesh() {
    destroy();
}

template <typename T>
void Mesh<T>::ensureVertexCapacity() {
    if (vertexAmount < vertexCapacity)
        return;
    size_t newCapacity = vertexCapacity == 0 ? 4 : vertexCapacity * 2;
    Vertex<T>* increased = new Vertex<T>[newCapacity];
    for (size_t i = 0; i < vertexAmount; i++)
        increased[i] = vertices[i];
    delete[] vertices;
    vertices = increased;
    vertexCapacity = newCapacity;
}

template <typename T>
void Mesh<T>::ensureFaceCapacity() {
    if (faceAmount < faceCapacity)
        return;
    size_t newCapacity = faceCapacity == 0 ? 4 : faceCapacity * 2;
    size_t** increased = new size_t*[newCapacity];
    for (size_t i = 0; i < faceAmount; i++)
        increased[i] = faces[i];
    for (size_t i = faceAmount; i < newCapacity; i++)
        increased[i] = nullptr;
    delete[] faces;
    faces = increased;
    faceCapacity = newCapacity;
}

template <typename T>
size_t Mesh<T>::addVertex(const PointVector<T>& position, const PointVector<T>& normal) {
    ensureVertexCapacity();
    vertices[vertexAmount].position = position;
    vertices[vertexAmount].normal = normal;
    size_t index = vertexAmount;
    vertexAmount++;
    return index;
}

template <typename T>
size_t Mesh<T>::addFace(size_t i0, size_t i1, size_t i2) {
    if (i0 >= vertexAmount || i1 >= vertexAmount || i2 >= vertexAmount) {
        std::cout << "vertex index out of mesh\n";
        return 0;
    }
    ensureFaceCapacity();
    size_t* row = new size_t[3];
    row[0] = i0;
    row[1] = i1;
    row[2] = i2;
    faces[faceAmount] = row;
    size_t index = faceAmount;
    faceAmount++;
    return index;
}

template <typename T>
size_t Mesh<T>::vertexCount() const {
    return vertexAmount;
}

template <typename T>
size_t Mesh<T>::faceCount() const {
    return faceAmount;
}

template <typename T>
Vertex<T>& Mesh<T>::vertex(size_t index) {
    static Vertex<T> missing;
    if (index >= vertexAmount) {
        std::cout << "vertex index out of mesh\n";
        return missing;
    }
    return vertices[index];
}

template <typename T>
void Mesh<T>::face(size_t index, size_t& i0, size_t& i1, size_t& i2) const {
    if (index >= faceAmount) {
        std::cout << "face index out of mesh\n";
        i0 = 0;
        i1 = 0;
        i2 = 0;
        return;
    }
    i0 = faces[index][0];
    i1 = faces[index][1];
    i2 = faces[index][2];
}

template <typename T>
PointVector<T> Mesh<T>::faceNormal(size_t index) const {
    if (index >= faceAmount) {
        std::cout << "face index out of mesh\n";
        return PointVector<T>(T(0), T(0), T(0), T(0));
    }
    Matrix<T> edge1 = Matrix<T>::fromPointVector(vertices[faces[index][1]].position) - Matrix<T>::fromPointVector(vertices[faces[index][0]].position);
    Matrix<T> edge2 = Matrix<T>::fromPointVector(vertices[faces[index][2]].position) - Matrix<T>::fromPointVector(vertices[faces[index][0]].position);
    Matrix<T> raw = crossProductV4(edge1, edge2);
    if (lengthVectorV4(raw) == T(0)) {
        std::cout << "degenerate triangle\n";
        return PointVector<T>(T(0), T(0), T(0), T(0));
    }
    return PointVector<T>::fromColumn(normalizedVectorV4(raw));
}

template <typename T>
void Mesh<T>::computeVertexNormals() {
    for (size_t i = 0; i < vertexAmount; i++)
        vertices[i].normal = PointVector<T>(T(0), T(0), T(0), T(0));
    for (size_t index = 0; index < faceAmount; index++) {
        Matrix<T> edge1 = Matrix<T>::fromPointVector(vertices[faces[index][1]].position) - Matrix<T>::fromPointVector(vertices[faces[index][0]].position);
        Matrix<T> edge2 = Matrix<T>::fromPointVector(vertices[faces[index][2]].position) - Matrix<T>::fromPointVector(vertices[faces[index][0]].position);
        Matrix<T> raw = crossProductV4(edge1, edge2);
        size_t i0 = faces[index][0];
        size_t i1 = faces[index][1];
        size_t i2 = faces[index][2];
        vertices[i0].normal = PointVector<T>::fromColumn(Matrix<T>::fromPointVector(vertices[i0].normal) + raw);
        vertices[i1].normal = PointVector<T>::fromColumn(Matrix<T>::fromPointVector(vertices[i1].normal) + raw);
        vertices[i2].normal = PointVector<T>::fromColumn(Matrix<T>::fromPointVector(vertices[i2].normal) + raw);
    }
    for (size_t i = 0; i < vertexAmount; i++) {
        Matrix<T> normal = Matrix<T>::fromPointVector(vertices[i].normal);
        if (lengthVectorV4(normal) == T(0))
            continue;
        vertices[i].normal = PointVector<T>::fromColumn(normalizedVectorV4(normal));
    }
}

#endif //_MESH_HPP_
