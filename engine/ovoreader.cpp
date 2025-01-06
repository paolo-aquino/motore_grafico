#include "engine.h"

ENG_API Eng::OvoReader::OvoReader() {}

ENG_API Eng::OvoReader::~OvoReader() {
	m_materials.clear();
	m_tempVertices.clear();
}

std::string _path;
std::shared_ptr<Eng::Node> ENG_API Eng::OvoReader::readFile(const char* path) {

	// Open file:
	FILE* dat = fopen(path, "rb");
	if (dat == nullptr)
	{
		std::cout << "ERROR: unable to open file '" << path << "'" << std::endl;
		return nullptr;
	}

	_path = path;

	std::shared_ptr<Eng::Node> root = recursiveLoad(dat);
	fclose(dat);

	return root;
}

std::shared_ptr<Eng::Node> ENG_API Eng::OvoReader::recursiveLoad(FILE* dat)
{
    // 1) Read the chunk ID and size
    unsigned int chunkId = 0, chunkSize = 0;
    if (fread(&chunkId, sizeof(unsigned int), 1, dat) != 1 ||
        fread(&chunkSize, sizeof(unsigned int), 1, dat) != 1)
    {
        std::cerr << "ERROR: unable to read chunk ID or chunk size from file." << std::endl;
        fclose(dat);
        return nullptr;
    }

    // 2) Load the chunk data into memory
    std::vector<char> data(chunkSize);
    if (fread(data.data(), sizeof(char), chunkSize, dat) != chunkSize)
    {
        std::cerr << "ERROR: unable to read chunk data from file." << std::endl;
        fclose(dat);
        return nullptr;
    }

    // We'll use this as our 'read pointer' into data[]
    size_t position = 0;

    // ---------------------------------------------------------
    //  Handle O_OBJECT: just read version and skip to next
    // ---------------------------------------------------------
    if (static_cast<OvObject::Type>(chunkId) == OvObject::Type::O_OBJECT)
    {
        unsigned int versionId = 0;
        memcpy(&versionId, data.data() + position, sizeof(unsigned int));
        position += sizeof(unsigned int);

        // Recursively load the next chunk
        return recursiveLoad(dat);
    }

    // ---------------------------------------------------------
    //  Handle O_MATERIAL
    // ---------------------------------------------------------
    if (static_cast<OvObject::Type>(chunkId) == OvObject::Type::O_MATERIAL)
    {
        // 1) Material name:
        std::string materialName(data.data() + position);
        position += materialName.length() + 1;

        // 2) Emissive, Albedo, Roughness
        glm::vec3 emission, albedo;
        memcpy(&emission, data.data() + position, sizeof(glm::vec3));
        position += sizeof(glm::vec3);

        memcpy(&albedo, data.data() + position, sizeof(glm::vec3));
        position += sizeof(glm::vec3);

        float roughness = 0.0f;
        memcpy(&roughness, data.data() + position, sizeof(float));
        position += sizeof(float);

        // Skip metalness and transparency
        position += sizeof(float); // metalness
        position += sizeof(float); // transparency

        // 3) Texture name
        std::string textureName(data.data() + position);
        position += textureName.length() + 1;

        // Create the material
        auto material = std::make_shared<Material>(
            materialName,
            glm::vec4(emission, 1.0f),
            glm::vec4(albedo * 0.2f, 1.0f),
            glm::vec4(albedo * 0.6f, 1.0f),
            glm::vec4(albedo * 0.4f, 1.0f),
            (1.0f - std::sqrt(roughness)) * 128.0f
        );

        // If there is a texture associated (not [none]), assign it:
        if (textureName != "[none]")
        {
            // Here you may want to build a real path from your stored `_path`.
            // e.g. auto fullPath = _path.substr(0, _path.find_last_of(SEPARATOR)) + SEPARATOR + textureName;
            // For this example, let's assume we just store textureName:
            auto texture = std::make_shared<Texture>(textureName);
            texture->setTextureID(textureName);
            material->setTexture(texture);
        }

        // Save it in our materials map
        m_materials[material->getName()] = material;

        // Recursively load the next chunk
        return recursiveLoad(dat);
    }

    // ---------------------------------------------------------
    //  Now parse node name and transform, used by Node, Mesh, Light, etc.
    // ---------------------------------------------------------
    // 1) Node name
    std::string nodeName(data.data() + position);
    position += nodeName.length() + 1;

    // 2) Node matrix
    glm::mat4 matrix;
    memcpy(&matrix, data.data() + position, sizeof(glm::mat4));
    position += sizeof(glm::mat4);

    // 3) Number of children
    unsigned int nrOfChildren = 0;
    memcpy(&nrOfChildren, data.data() + position, sizeof(unsigned int));
    position += sizeof(unsigned int);

    // ---------------------------------------------------------
    //  Parse chunk by type
    // ---------------------------------------------------------
    switch (static_cast<Eng::OvObject::Type>(chunkId))
    {
        // -------------------------------------------------------
        // O_NODE
        // -------------------------------------------------------
    case Eng::OvObject::Type::O_NODE:
    {
        // Create a Node
        auto thisNode = std::make_shared<Eng::Node>(nodeName);
        thisNode->setLocalMatrix(matrix);

        // Recursively get children, if any
        for (unsigned int i = 0; i < nrOfChildren; ++i)
        {
            auto childNode = recursiveLoad(dat);
            if (childNode)
                thisNode->addChild(childNode);
        }
        return thisNode;
    }

    // -------------------------------------------------------
    // O_MESH
    // -------------------------------------------------------
    case Eng::OvObject::Type::O_MESH:
    {
        // Optional target node (or [none])
        std::string targetName(data.data() + position);
        position += targetName.length() + 1;

        // Read mesh subtype (we skip or store it for later usage)
        unsigned char subtype;
        memcpy(&subtype, data.data() + position, sizeof(unsigned char));
        position += sizeof(unsigned char);

        // Material name (or [none])
        std::string materialName(data.data() + position);
        position += materialName.length() + 1;

        // Create a mesh.  If a valid material is found, use it.
        std::shared_ptr<Eng::Mesh> thisMesh;
        if (materialName != "[none]" && m_materials.find(materialName) != m_materials.end())
        {
            auto& matRef = *(m_materials[materialName]);
            thisMesh = std::make_shared<Eng::Mesh>(nodeName, matRef);
        }
        else
        {
            thisMesh = std::make_shared<Eng::Mesh>(nodeName, Material());
        }

        // Set the local transform
        thisMesh->setLocalMatrix(matrix);

        // Read bounding sphere radius
        float radius;
        memcpy(&radius, data.data() + position, sizeof(float));
        position += sizeof(float);

        // Bounding box min
        glm::vec3 bBoxMin;
        memcpy(&bBoxMin, data.data() + position, sizeof(glm::vec3));
        position += sizeof(glm::vec3);

        // Bounding box max (we do not store it here, but skip it)
        position += sizeof(glm::vec3);

        // Check for physics
        unsigned char hasPhysics;
        memcpy(&hasPhysics, data.data() + position, sizeof(unsigned char));
        position += sizeof(unsigned char);

        if (hasPhysics)
        {
            // Read physics properties
            struct PhysProps
            {
                unsigned char type;
                unsigned char contCollisionDetection;
                unsigned char collideWithRBodies;
                unsigned char hullType;
                glm::vec3     massCenter;
                float         mass;
                float         staticFriction;
                float         dynamicFriction;
                float         bounciness;
                float         linearDamping;
                float         angularDamping;
                unsigned int  nrOfHulls;
                unsigned int  _pad;
                void* physObj;
                void* hull;
            } mp;

            memcpy(&mp, data.data() + position, sizeof(PhysProps));
            position += sizeof(PhysProps);

            // If custom hulls are present, skip them for now
            for (unsigned int h = 0; h < mp.nrOfHulls; ++h)
            {
                // Hull #vertices
                unsigned int nrOfVertices;
                memcpy(&nrOfVertices, data.data() + position, sizeof(unsigned int));
                position += sizeof(unsigned int);

                // Hull #faces
                unsigned int nrOfFaces;
                memcpy(&nrOfFaces, data.data() + position, sizeof(unsigned int));
                position += sizeof(unsigned int);

                // Skip centroid
                position += sizeof(glm::vec3);

                // Skip vertices
                position += nrOfVertices * sizeof(glm::vec3);

                // Skip faces
                position += nrOfFaces * (3 * sizeof(unsigned int));
            }
        }

        // Read number of LODs
        unsigned int LODs = 0;
        memcpy(&LODs, data.data() + position, sizeof(unsigned int));
        position += sizeof(unsigned int);

        // Read each LOD
        for (unsigned int l = 0; l < LODs; ++l)
        {
            unsigned int vertices = 0;
            unsigned int faces = 0;

            memcpy(&vertices, data.data() + position, sizeof(unsigned int));
            position += sizeof(unsigned int);

            memcpy(&faces, data.data() + position, sizeof(unsigned int));
            position += sizeof(unsigned int);

            // Interleaved vertex data
            m_tempVertices.reserve(vertices);
            for (unsigned int c = 0; c < vertices; c++)
            {
                glm::vec3 vertexPos;
                memcpy(&vertexPos, data.data() + position, sizeof(glm::vec3));
                position += sizeof(glm::vec3);

                unsigned int normalData;
                memcpy(&normalData, data.data() + position, sizeof(unsigned int));
                position += sizeof(unsigned int);

                unsigned int textureData;
                memcpy(&textureData, data.data() + position, sizeof(unsigned int));
                position += sizeof(unsigned int);

                unsigned int tangentData;
                memcpy(&tangentData, data.data() + position, sizeof(unsigned int));
                position += sizeof(unsigned int);

                // Unpack normal & uv using GLM helpers
                glm::vec4 normal = glm::unpackSnorm3x10_1x2(normalData);
                glm::vec2 uv = glm::unpackHalf2x16(textureData);

                // Create vertex
                auto newVertex = std::make_shared<Eng::Vertex>(
                    vertexPos,
                    glm::vec3(normal.x, normal.y, normal.z)
                );
                newVertex->setTextureCoordinates(uv);

                m_tempVertices.push_back(newVertex);
            }

            // Face indices
            for (unsigned int f = 0; f < faces; f++)
            {
                unsigned int face[3];
                memcpy(face, data.data() + position, 3 * sizeof(unsigned int));
                position += 3 * sizeof(unsigned int);

                for (int i = 0; i < 3; i++)
                {
                    thisMesh->addVertex(m_tempVertices.at(face[i]), l);
                }
            }

            // Example: if the mesh name starts with "Tree", attach a shadow object.
            // IMPORTANT: do NOT attach a pointer to a stack variable.
            // Use a shared pointer if needed.
            if (thisMesh->getName().compare(0, 4, "Tree") == 0)
            {
                std::cout << "Shadow of tree" << std::endl;
                // e.g. auto shadow = std::make_shared<Eng::Shadow>(thisMesh);
                // thisMesh->addChild(shadow);
            }

            m_tempVertices.clear();
        }

        // Recursively load children if any
        for (unsigned int i = 0; i < nrOfChildren; ++i)
        {
            auto childNode = recursiveLoad(dat);
            if (childNode)
                thisMesh->addChild(childNode);
        }
        return thisMesh;
    }

    // -------------------------------------------------------
    // O_LIGHT
    // -------------------------------------------------------
    case Eng::OvObject::Type::O_LIGHT:
    {
        // Optional target node name
        std::string targetName(data.data() + position);
        position += targetName.length() + 1;

        // Subtype
        unsigned char subtype;
        memcpy(&subtype, data.data() + position, sizeof(unsigned char));
        position += sizeof(unsigned char);

        // Light color
        glm::vec3 color;
        memcpy(&color, data.data() + position, sizeof(glm::vec3));
        position += sizeof(glm::vec3);

        // Radius
        float radius = 0.0f;
        memcpy(&radius, data.data() + position, sizeof(float));
        position += sizeof(float);

        // Direction
        glm::vec3 direction;
        memcpy(&direction, data.data() + position, sizeof(glm::vec3));
        position += sizeof(glm::vec3);

        // Cutoff
        float cutoff = 0.0f;
        memcpy(&cutoff, data.data() + position, sizeof(float));
        position += sizeof(float);

        // Exponent
        float spotExponent = 0.0f;
        memcpy(&spotExponent, data.data() + position, sizeof(float));
        position += sizeof(float);

        // Flags: castShadows, isVolumetric
        unsigned char castShadows;
        memcpy(&castShadows, data.data() + position, sizeof(unsigned char));
        position += sizeof(unsigned char);

        unsigned char isVolumetric;
        memcpy(&isVolumetric, data.data() + position, sizeof(unsigned char));
        position += sizeof(unsigned char);

        // Create the appropriate light
        auto nextLightIndex = Light::getNextLightNumber();
        std::shared_ptr<Eng::Light> thisLight;

        switch (static_cast<OvLight::Subtype>(subtype))
        {
        case OvLight::Subtype::DIRECTIONAL:
            thisLight = std::make_shared<Eng::DirectionalLight>(
                nodeName, nextLightIndex,
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f));
            break;

        case OvLight::Subtype::OMNI:
            thisLight = std::make_shared<Eng::PointLight>(
                nodeName, nextLightIndex,
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                cutoff);
            break;

        case OvLight::Subtype::SPOT:
            thisLight = std::make_shared<Eng::SpotLight>(
                nodeName, nextLightIndex,
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                cutoff, direction);
            break;

        default:
            thisLight = std::make_shared<Eng::Light>(
                nodeName, nextLightIndex,
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f),
                glm::vec4(color, 1.0f));
            break;
        }

        // Apply the node's local transform
        thisLight->setLocalMatrix(matrix);

        // Recursively load any child nodes
        for (unsigned int i = 0; i < nrOfChildren; ++i)
        {
            auto childNode = recursiveLoad(dat);
            if (childNode)
                thisLight->addChild(childNode);
        }
        return thisLight;
    }

    // -------------------------------------------------------
    // Default: unknown chunk
    // -------------------------------------------------------
    default:
        std::cerr << "ERROR: Unsupported chunk type: " << chunkId << std::endl;
        return nullptr;
    }
}


