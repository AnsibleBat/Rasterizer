#include "QuadtreeClass.h"
template<typename T>
void QuadTree<T>::PrintTree() // This driver function is called from outside of the tree to start the recursive process
{
	PrintTree(root);
}

template<typename T>
void QuadTree<T>::PrintTree(std::unique_ptr<Node>& nodeToProcess)// This is a private member function that is called recursively
{
	// If all nodes, parent and child, contain information to be printed then do that here
	if (!nodeToProcess)
	{
		throw std::runtime_error("nodeToProcess is null");
	}

	// get the information from the parents only
	if (nodeToProcess->element != nullptr)
	{
		//print the current node. Translation this is the parents 
		std::cout << nodeToProcess->element << " information of the parents" << std::endl;
	}

	bool  leaf = true;
	// get the information from the all children only
	for (Node child : nodeToProcess)
	{
		//if chiled exist 
		if (child)
		{
			std::cout << child->element << " information of children" << std::endl;
			//there is no leaf. Child exist
			leaf = false;
		}
	}

	/*Check if node is a leaf node*/
	if (leaf)
	{
		// If leaf nodes are the only nodes to contain information to be printed then do so here
		//current node
		std::cout << nodeToProcess->element << " information of leaf" << std::endl;
	}
	// The node is not a leaf node, it has children
	else
	{
		for (Node child : nodeToProcess)
		{
			// For each child, call this function with the child node pointer as the argument
			if (child)
			{
				PrintTree(child);
			}
		}	
	}
}



template<typename T>
void QuadTree<T>::AddElement(const T* elementAddress, const DirectX::BoundingBox& boundingBox, ID3D11DeviceContext* context)
{
    AddToNode(elementAddress, boundingBox, root, context);
}

template<typename T>
void QuadTree<T>::AddToNode(const T* elementAddress, const DirectX::BoundingBox& boundingBox,
		std::unique_ptr<Node>& node, ID3D11DeviceContext* context)
{	
    //assert(node != nullptr);
    //assert(box->CheckBoxEmpty());

    //bool isLeaf = node.children[0];

}

template<typename T>
std::vector<const T*> QuadTree<T>::CheckTree(const DirectX::BoundingFrustum& frustum)
{
	std::vector<const T*> toReturn;

	CheckNode(frustum, root, toReturn);

	return toReturn;
}

template<typename T>
void QuadTree<T>::CheckNode(const DirectX::BoundingFrustum& frustum, const std::unique_ptr<Node>& node, std::vector<const T*>&
foundObjects)
{
	DirectX::BoundingBox nodeBoundingBox;
	/*Check if there is a collision between the frustum and the node's bounding volume*/
	bool collision = frustum.Intersects(nodeBoundingBox);
	if (!collision) // No collision found, node and potential children not relevant
	{
		throw std::runtime_error("nodeToProcess is null");
	}
	bool leaf = true;
	for (Node child : node)
	{
		//if chiled exist 
		if (child)
		{
			std::cout << child->element << " information of children" << std::endl;
			//there is no leaf. Child exist
			leaf = false;
		}

	}
	int size = sizeof(node) / sizeof(node[0]);

	/*Check if node is a leaf here*/
	if (leaf)
	{
		/*Each element in the node*/
		for (Node child : node)
		{	
			/*Check if there is a collision between the frustum and the object's bounding volume*/
			collision = frustum.Intersects(nodeBoundingBox);
			if (collision)
			{
				// Check if the object is already present in the return vector, add if not
				if (std::find(foundObjects.end(), foundObjects.start(), child->element) != foundObjects.end())
				{
					foundObjects.push_back(child->element);
				}
			}
		}
	}
	else
	{
		// Recursively run this function for each of the child nodes of this node

		CheckNode(frustum, node, foundObjects);
	}
}