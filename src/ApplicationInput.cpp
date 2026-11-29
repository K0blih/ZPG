#include "Application.h"
#include "transformations/TransformationFactory.h"

#include <stdio.h>

void Application::handleMouseMove(double x, double y)
{
	if (!mouseLookActive || !scenes[activeScene])
	{
		return;
	}

	if (firstMouse)
	{
		lastMouseX = x;
		lastMouseY = y;
		firstMouse = false;
		return;
	}

	const float deltaX = static_cast<float>(x - lastMouseX);
	const float deltaY = static_cast<float>(y - lastMouseY);

	lastMouseX = x;
	lastMouseY = y;

	scenes[activeScene]->rotateCamera(deltaX, deltaY);
}

void Application::setMouseLookActive(bool active)
{
	if (mouseLookActive == active)
	{
		return;
	}

	mouseLookActive = active;
	resetMouseTracking();
}

void Application::resetMouseTracking()
{
	firstMouse = true;
}

void Application::handleKey(int key, int action)
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return;
	}

	if (action == GLFW_PRESS)
	{
		heldKeys[key] = true;

		if (key == GLFW_KEY_L) {
			scenes[activeScene]->toggleFlashlight();
		}

		if (key == GLFW_KEY_C || key == GLFW_KEY_F || (key == GLFW_KEY_V && scenes[activeScene]->hasPlaceableModel()))
		{
			selectedObjectId = 0;
			pickPending = false;

			if (key == GLFW_KEY_C)
			{
				clickMode = (clickMode == ClickMode::SelectPlaceable) ? ClickMode::Identify : ClickMode::SelectPlaceable;
			}
			else if (key == GLFW_KEY_V)
			{
				clickMode = ClickMode::Place;
			}
			else
			{
				const bool selectingPath = clickMode == ClickMode::SelectObject || clickMode == ClickMode::SelectEnd;

				clickMode = selectingPath ? ClickMode::Identify : ClickMode::SelectObject;
			}

			if (clickMode == ClickMode::SelectPlaceable)
			{
				printf("Click the model you want to copy.\n");
			}
			else if (clickMode == ClickMode::Place)
			{
				printf("Place mode: click a surface.\n");
			}
			else if (clickMode == ClickMode::SelectObject)
			{
				printf("Click the object you want to move.\n");
			}
			else
			{
				printf("Identify mode.\n");
			}
		}
	}
	else if (action == GLFW_RELEASE)
	{
		heldKeys[key] = false;
	}
}

bool Application::isKeyHeld(int key) const
{
	if (key < 0 || key > GLFW_KEY_LAST)
	{
		return false;
	}

	return heldKeys[key];
}

void Application::resetHeldKeys()
{
	heldKeys.fill(false);
}

void Application::requestPick()
{
	glfwGetCursorPos(window, &pickX, &pickY);
	pickPending = true;
}

void Application::handleSceneClick(GLint id, int x, int y, int width, int height, double timeSeconds)
{
	Scene& scene = *scenes[activeScene];
	DrawableObject* hit = scene.findObject(id);
	if (!hit)
	{
		if (clickMode == ClickMode::Place)
		{
			printf("Click a visible surface to place the copy.\n");
		}
		return;
	}

	if (clickMode == ClickMode::SelectPlaceable)
	{
		if (!hit->isSelectable())
		{
			printf("Object %d is fixed. Click a selectable model.\n", id);
			return;
		}

		scene.selectPlaceable(*hit, timeSeconds);
		clickMode = ClickMode::Identify;
		printf("Object %d selected. Press V to place a copy.\n", id);
		return;
	}

	if (clickMode == ClickMode::Identify)
	{
		hit->onIdentifyClick(timeSeconds);
		return;
	}

	if (clickMode == ClickMode::SelectObject)
	{
		if (!hit->isSelectable())
		{
			printf("Object %d is fixed. Click a movable object.\n", id);
			return;
		}

		const glm::mat4 pose = hit->modelMatrixAt(timeSeconds);
		hit->setTransformation(TransformationFactory::makeStatic(pose));
		pathStart = glm::vec3(pose[3]);
		selectedObjectId = id;
		clickMode = ClickMode::SelectEnd;
		printf("Object %d selected. Click its destination.\n", id);
		return;
	}

	GLfloat depth;
	glReadPixels(x, y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

	const glm::vec3 pixel(x + 0.5f, y + 0.5f, depth);
	const glm::vec4 viewport(0, 0, width, height);
	const glm::vec3 world = scene.unProject(pixel, viewport);

	printf("World: (%.3f, %.3f, %.3f)\n", world.x, world.y, world.z);

	if (clickMode == ClickMode::Place)
	{
		if (scene.placeModel(world))
		{
			printf("Copy placed. Press V to place another.\n");
		}
		else
		{
			printf("Cannot place another copy: no stencil IDs available.\n");
		}
		clickMode = ClickMode::Identify;
		return;
	}

	if (glm::distance(pathStart, world) < 0.01f)
	{
		printf("Choose an end position different from the start.\n");
		return;
	}

	if (DrawableObject* object = scene.findObject(selectedObjectId))
	{
		const glm::mat4 pose = object->modelMatrixAt(timeSeconds);
		object->setTransformation(TransformationFactory::makeLinePath(pose, pathStart, world, timeSeconds));

		printf("Object %d is moving. Click it to stop.\n", selectedObjectId);
	}

	selectedObjectId = 0;
	clickMode = ClickMode::Identify;
}

void Application::processPendingPick(double timeSeconds)
{
	if (!pickPending)
	{
		return;
	}
	pickPending = false;

	int windowW, windowH, framebufferW, framebufferH;
	glfwGetWindowSize(window, &windowW, &windowH);
	glfwGetFramebufferSize(window, &framebufferW, &framebufferH);

	if (framebufferW <= 0 || framebufferH <= 0 || pickX < 0 || pickX >= windowW || pickY < 0 || pickY >= windowH)
	{
		return;
	}

	const int x = static_cast<int>(pickX * framebufferW / windowW);
	const int rowFromTop = static_cast<int>(pickY * framebufferH / windowH);
	const int y = framebufferH - 1 - rowFromTop;

	GLuint id = 0;
	glReadPixels(x, y, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &id);
	printf("Object ID: %u\n", id);

	handleSceneClick(static_cast<GLint>(id), x, y, framebufferW, framebufferH, timeSeconds);
}