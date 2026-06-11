#include "NodeMap.h"

NodeMap::~NodeMap()
{
    delete m_nodes;
    m_nodes = nullptr;
}

void NodeMap::Initialise(std::vector<std::string> asciiMap, int cellSize)
{
    m_cellSize = cellSize;
    const char emptySquare = '0';

    // assume all strings are the same length, so we'll size the map according
    // to the number of strings and the length of the first one
    m_height = asciiMap.size();
    m_width = asciiMap[0].size();

    m_nodes = new Node * [m_width * m_height];

    // loop over the strings, creating Node entries as we go
    for (int y = 0; y < m_height; y++)
    {
        std::string& line = asciiMap[y];
        // report to the user that you have a mis-matched string length
        if (line.size() != m_width)
            std::cout << "Mismatched line #" << y << " in ASCII map (" << line.size() << " instead of " << m_width << ")" << std::endl;

        for (int x = 0; x < m_width; x++)
        {
            // get the x-th character, or return an empty node if the string         
            // isn't long enough
            char tile = x < line.size() ? line[x] : emptySquare;

            // create a node for anything but a '.' character
            m_nodes[x + m_width * y] = tile == emptySquare ? nullptr
                : new Node(((float)x + 0.5f) * m_cellSize, ((float)y + 0.5f) * m_cellSize);

            // create collectable
            if (tile != emptySquare)
                m_collectables.push_back(Collectable(((float)x + 0.5f) * m_cellSize, ((float)y + 0.5f) * m_cellSize));
        }
    }
    // now loop over the nodes, creating connections between each node and its      
    // neighbour to the West and South on the grid. this will link up all nodes
    for (int y = 0; y < m_height; y++)
    {
        for (int x = 0; x < m_width; x++)
        {
            Node* node = GetNode(x, y);
            if (node)
            {
                // see if there's a node to our west, checking for array overruns      
                // first if we're on the west-most edge
                Node* nodeWest = x == 0 ? nullptr : GetNode(x - 1, y);
                if (nodeWest)
                {
                    node->ConnectTo(nodeWest, 1); // TODO weights
                    nodeWest->ConnectTo(node, 1);
                }

                // see if there's a node south of us, checking for array index
                // overruns again
                Node* nodeSouth = y == 0 ? nullptr : GetNode(x, y - 1);
                if (nodeSouth)
                {
                    node->ConnectTo(nodeSouth, 1);
                    nodeSouth->ConnectTo(node, 1);
                }
            }
        }
    }
}

Node* NodeMap::GetClosestNode(glm::vec2 worldPos)
{
    int i = (int)(worldPos.x / m_cellSize);
    if (i < 0 || i >= m_width) return nullptr;

    int j = (int)(worldPos.y / m_cellSize);
    if (j < 0 || j >= m_height) return nullptr; 

    return GetNode(i, j); 
}

Node* NodeMap::GetRandomNode()
{
    Node* node = nullptr;
    while (node == nullptr)
    {
        int x = rand() % m_width;
        int y = rand() % m_height;
        node = GetNode(x, y);
    }
    return node;
}

void NodeMap::Draw()
{
    for (int y = 0; y < m_height; y++)
    {
        for (int x = 0; x < m_width; x++)
        {
            Node* node = GetNode(x, y);
            if (node == nullptr)
            {
                // draw the walls
                DrawRectangle((int)(x * m_cellSize), (int)(y * m_cellSize),
                    (int)m_cellSize - 1, (int)m_cellSize - 1, m_wallColor);
            }
            else
            {
                // draw the cells that are pathable
                DrawRectangle((int)(x * m_cellSize), (int)(y * m_cellSize),
                    (int)m_cellSize - 1, (int)m_cellSize - 1, m_cellColor);

                // draw the connections between the node and its neighbours
                for (int i = 0; i < node->connections.size(); i++)
                {
                    Node* other = node->connections[i].target;
                    DrawLine((x + 0.5f) * m_cellSize, (y + 0.5f) * m_cellSize,
                        (int)other->position.x, (int)other->position.y,
                        m_connectionColor);
                }
            }
        }
    }
}

std::vector<Node*> NodeMap::AStarSearch(Node* startNode, Node* endNode)
{
    // Validate the input
    if (startNode == nullptr || endNode == nullptr)
    {
        std::cout << "Starting node or ending node are null" << std::endl;
        return std::vector<Node*>(); // returns empty path
    }
    if (startNode == endNode) return std::vector<Node*>();

    // Initialise the starting node
    startNode->gScore = 0;
    startNode->previous = nullptr;

    // Create our temporary lists for storing nodes we’re visiting/visited
    std::vector<Node*> openList; 
    std::vector<Node*> closedList;

    openList.push_back(startNode);

    while (!openList.empty())
    {
        // Sort openList by Node.fScore
        std::sort(openList.begin(), openList.end(), [](Node* a, Node* b) {return a->fScore < b->fScore; });
        Node* currentNode = openList[0];

        // If we visit the endNode, then we can exit early.
        // Sorting the openList above guarantees the shortest path is found,
        // given no negative costs (a prerequisite of the algorithm).
        // This is an optional optimisation that improves performance,
        // but doesn’t always guarantee the shortest path.
        if (currentNode == endNode) break;

        openList.erase(openList.begin());
        closedList.push_back(currentNode);

        // For each connection in currentNode
        for (std::vector<Edge>::iterator itr = currentNode->connections.begin(); itr != currentNode->connections.end(); itr++) {
            if (std::find(closedList.begin(), closedList.end(), itr->target) == closedList.end()) {
                float gScore = currentNode->gScore + itr->cost;
                float hScore = Heuristic(itr->target, endNode);        
                float fScore = gScore + hScore;

                // Have not yet visited the node.
                // So calculate the Score and update its parent.
                // Also add it to the openList for processing.
                if (std::find(openList.begin(), openList.end(), itr->target) == openList.end()) {
                    itr->target->gScore = gScore;
                    itr->target->fScore = fScore;
                    itr->target->previous = currentNode;
                    openList.push_back(itr->target);
                }

                // Node is already in the openList with a valid Score.
                // So compare the calculated Score with the existing
                // to find the shorter path.
                else if (gScore < itr->target->gScore) {
                    itr->target->gScore = gScore;
                    itr->target->fScore = fScore;
                    itr->target->previous = currentNode;
                }
            }
        }
    }

    // Create Path in reverse from endNode to startNode
    std::vector<Node*> Path;
    Node* currentNode = endNode; 
  
    while (currentNode != nullptr) 
    {
        Path.push_back(currentNode);
        currentNode = currentNode->previous; 
    }

    // Return the path for navigation between startNode/endNode
    return Path;
}

float NodeMap::Heuristic(Node* target, Node* endNode)        
{
    // hScore will store the distance from the target to the endNode
    float hScore;
    
    // Get vector to the endNode
    glm::vec2 direction = endNode->position - target->position;
    // Distance is the magnitude of the vector to the endNode
    hScore = sqrt(pow(direction.x, 2) + pow(direction.y, 2));

    return hScore;
}

void NodeMap::DrawPath(std::vector<Node*> path, Color pathColour)
{
    for (int i = 1; i < path.size(); i++) 
    {
        DrawLine(path[i - 1]->position.x, path[i - 1]->position.y, path[i]->position.x, path[i]->position.y, pathColour);
    }
}

