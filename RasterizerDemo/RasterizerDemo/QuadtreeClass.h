#pragma once

#ifndef QUADTREE_HPP // Include guard start
#define QUADTREE_HPP

#include <memory> 
#include <iostream>
#include <DirectXCollision.h>
#include <vector>

#include "MeshD3D11.h"
#include "Box.h"

template<typename T>
class QuadTree
{
private:
    
	struct Node
	{
        //checking if there is leaf


        std::vector<T> element = {};
        std::unique_ptr<Node> children[4] = { nullptr, nullptr , nullptr , nullptr };
        Box box{};
        bool isleaf = true;
        //find exact position of each submesh 
       

        Node() = default;
        Node(const std::vector<T>& ele, Box& bx) : element(ele),/* isleaf(true),*/ box(bx) {}

	};

	std::unique_ptr<Node> root;

    Box bBox;

	int newElement = 0;

	MeshD3D11* meshForTree;

    int depth = 0;


private:
    void PrintTree(std::unique_ptr<Node>& nodeToProcess)
    {
        if (!nodeToProcess->children[0])
        {
            for (int x = 0; x < nodeToProcess->element.size(); x++)
            {
                std::cout << "element" << std::endl;
            }
        }
        //do i really need that?
        else
        {     
            for (int x = 0; x < 4; x++)
            {
                PrintTree(nodeToProcess->children[x]);
            } 
        }
    }
public:
    void PrintTree() // This driver function is called from outside of the tree to start the recursive process
    {
        PrintTree(root);
    }

    void AddElement(T* elementAddress, DirectX::BoundingBox& boundingBox)
    {
        if (!root)
        {
            newLeaf(root, elementAddress, boundingBox);
        }
        else
        {
            AddToNode(elementAddress, boundingBox, root, depth);
        }
        //root->element.clear();
    }

    void AddToNode(T* elementAddress, const DirectX::BoundingBox& boundingBox,
        std::unique_ptr<Node>& node, int depth)
    {
        //something is wrong here. i do not really know why. If needed to fix it
        //DO TO.

        bool collision = boundingBox.Intersects(node->box.GetBox());

        if (!collision) // No collision found, node and potential children not relevant
        {
            return;
        }

        if (!node->children[0])
        {
            if (node->element.size() < 4 || depth > 1)
            {
                node->element.push_back(*elementAddress);
                return;
            }
            else
            {
                for (int i = 0; i < 4; i++)
                {
                    node->children[i] = std::make_unique<Node>();

                    // Create the new bounding box
                    DirectX::BoundingBox parentBox = node->box.GetBox();
                    DirectX::XMFLOAT3 newCenter = parentBox.Center;
                    DirectX::XMFLOAT3 newExtents = parentBox.Extents;

                    // Reduce extents by half
                    newExtents.x /= 2;
                    newExtents.y /= 2;

                    switch (i)
                    {
                    case 0: // NW
                        newCenter.x -= newExtents.x;
                        newCenter.y += newExtents.y;
                        node->children[i]->box.SetExtendandCenter(newCenter, newExtents);
                        break;
                    case 1: // NE
                        newCenter.x += newExtents.x;
                        newCenter.y += newExtents.y;
                        node->children[i]->box.SetExtendandCenter(newCenter, newExtents);
                        break;
                    case 2: // SW
                        newCenter.x -= newExtents.x;
                        newCenter.y -= newExtents.y;
                        node->children[i]->box.SetExtendandCenter(newCenter, newExtents);
                        break;
                    case 3: // SE
                        newCenter.x += newExtents.x;
                        newCenter.y -= newExtents.y;
                        node->children[i]->box.SetExtendandCenter(newCenter, newExtents);
                        break;
                    }
                }
                for (int x = 0; x < node->element.size(); x++)
                {
                    for (int i = 0; i < 4; i++)
                    {
                        //node->children[i]->element.push_back(node->element[x]);
                        AddToNode(&node->element[x], node->box.GetBox(), node->children[i], depth + 1);

                    }
                }
            }
        }

        for (int x = 0; x < 4; x++)
        {
            AddToNode(elementAddress, boundingBox, node->children[x], depth + 1);
        }
    }

    void newLeaf(std::unique_ptr<Node>& node, const T* elementAddress,
        DirectX::BoundingBox& boundingBox)
    {

        //node->element = *elementAddress;
        Node* NewNode = new Node;
        NewNode->box.SetExtendandCenter(boundingBox.Center, boundingBox.Extents);
        node = std::make_unique<Node>(NewNode->element, NewNode->box);

        bBox.SetExtendandCenter(boundingBox.Center, boundingBox.Extents);
        
        delete NewNode;
    }


    std::vector<T*> CheckTree(DirectX::BoundingFrustum& frustum)
    {
        std::vector<T*> toReturn;

        CheckNode(frustum, root, toReturn);

        return toReturn;
    }

    void CheckNode(DirectX::BoundingFrustum& frustum, std::unique_ptr<typename QuadTree<T>::Node>& node, std::vector< T*>&
        foundObjects)
    {

        bool collision = frustum.Intersects(node->box.GetBox());

        if (!collision) // No collision found, node and potential children not relevant
        {
            return;
        }
        if (!node->children[0])
        {
            for (int x = 0; x < node->element.size(); x++)
            {
                bool collision = frustum.Intersects(bBox.GetBox());

                if (collision) // No collision found, node and potential children not relevant
                {
                    T* ptr = &node->element[x];

                    if (std::find(foundObjects.begin(), foundObjects.end(), ptr) == foundObjects.end())
                    {
                        foundObjects.push_back(ptr);
                    }

                    return;
                }
            }
        }
        else
        {
            for (int x = 0; x < 4; x++)
            {
                CheckNode(frustum, node->children[x], foundObjects);
            }
        }
    }

    std::string ToGraphviz(const T* elementAddress, DirectX::BoundingBox& boundingBox, UINT INDEX) // Public function that drives the recursive chain
    {
        std::string toReturn = "digraph D{\n";

        size_t counter = 0;
        GenerateGraphvizLinks(toReturn, root, counter, elementAddress, boundingBox,
            INDEX);

        return toReturn + '}';
    }

    void GenerateGraphvizLinks(std::string& data, std::unique_ptr<Node>& node, size_t& nodeCounter,
        const T* elementAddress, DirectX::BoundingBox& boundingBox, UINT INDEX)
    {
        std::string nodeName = "Node_" + std::to_string(nodeCounter);
        data += BoundingBoxToGraphviz(node->box.GetBox(), nodeName, /*"",*/ "black");

        std::string elementName = nodeName + "_Element_" + std::to_string(INDEX);
        //std::string elementLabel = std::to_string(*elementAddress); // Only possible if the type is "to_stringable",
        // which many custom types are not. Either provide an overload
        // of to_string for your type, or change this line
        data += BoundingBoxToGraphviz(boundingBox, elementName, /*elementLabel,*/ "blue");


        if (node->children[0])
        {
            for (size_t i = 0; i < 4; ++i)
            {
                GenerateGraphvizLinks(data, node->children[i], ++nodeCounter, elementAddress, boundingBox, INDEX);
            }
        }
    }

    std::string BoundingBoxToGraphviz(const DirectX::BoundingBox& boundingBox,
        const std::string& nodeName, /*const std::string& label,*/ const std::string& color)
    {
        float width = boundingBox.Extents.x * 2;
        float height = boundingBox.Extents.z * 2;
        float centerX = boundingBox.Center.x;
        float centerY = boundingBox.Center.z;

        std::string toReturn = nodeName + /*" [label=\"" + label +*/ "\", color=\"" + color +
            "\", fixedsize=true, shape=box, width=" + std::to_string(width) +
            ", height=" + std::to_string(height) + ", pos=\"" +
            std::to_string(centerX) + ',' + std::to_string(centerY) + "!\"]\n";

        return toReturn;
    }
};

#endif
