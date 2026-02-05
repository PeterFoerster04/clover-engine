#include "WorldGrid.h"


#include "ViewportCamera.h"
#include "BaseShader.h"

int WorldGrid::Init()
{
	Super::Init();


	SetupGrid();

	gridShader = std::make_unique<BaseShader>("shaders/ViewportGrid.vert", "shaders/ViewportGrid.frag");
	return 0;
}

void WorldGrid::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int WorldGrid::DeInit()
{
	Super::DeInit();
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	return 0;
}

void WorldGrid::Render()
{
	Super::Render();

    if (!GridActive) return;

    gridShader->use();
    gridShader->setMat4("view", TestCam.lock()->GetViewMatrix());
    gridShader->setMat4("projection", TestCam.lock()->GetProjectionMatrix());

   
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(gridVertices.size() / 3));
    glBindVertexArray(0);
}

void WorldGrid::SetupGrid()
{
    for (int i = -HalfSize; i <= HalfSize; ++i) {
        // Lines parallel to X
        gridVertices.push_back(-HalfSize * Spacing);
        gridVertices.push_back(0.0f);
        gridVertices.push_back(i * Spacing);

        gridVertices.push_back(HalfSize * Spacing);
        gridVertices.push_back(0.0f);
        gridVertices.push_back(i * Spacing);

        // Lines parallel to Z
        gridVertices.push_back(i * Spacing);
        gridVertices.push_back(0.0f);
        gridVertices.push_back(-HalfSize * Spacing);

        gridVertices.push_back(i * Spacing);
        gridVertices.push_back(0.0f);
        gridVertices.push_back(HalfSize * Spacing);
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, gridVertices.size() * sizeof(float), gridVertices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
}
