// Only define this in one file
#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

// Include modules
#include "Application.h"
#include "Scene.h"
#include "Callbacks.h"
#include "SceneFactory.h"

// Include the standard C++ headers  
#include <stdio.h>
#include <stdexcept>

void Application::resizeFramebuffer(int width, int height)
{
	glViewport(0, 0, width, height);

	for (const auto& scene : scenes)
	{
		if (scene) {
			scene->resizeCamera(width, height);
		}
	}
}

void Application::initialization()
{
	registerErrorCallback();

	// Initialize GLFW
	if (!glfwInit())
	{
		throw std::runtime_error("GLFW initialization failed");
	}
	glfwinitialized = true;

	// Initialization of a specific version
	/*
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE,
	GLFW_OPENGL_CORE_PROFILE);  //*/

	glfwWindowHint(GLFW_STENCIL_BITS, 8);

	window = glfwCreateWindow(800, 600, "ZPG", nullptr, nullptr);
	if (!window)
	{
		throw std::runtime_error("Window creation failed");
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	// Initialize GLAD and load OpenGL function pointers
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		throw std::runtime_error("GLAD initialization failed");
	}
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

	// Get version info
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);

	// Associate this window with the application so callbacks can access it.
	glfwSetWindowUserPointer(window, this);

	// Register callbacks for the window
	registerWindowCallbacks(window);

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	resizeFramebuffer(width, height);
}

void Application::createScenes()
{
	scenes[0] = SceneFactory::createTriangle();
    scenes[1] = SceneFactory::createLightingTest();
    scenes[2] = SceneFactory::createForest();
    scenes[3] = SceneFactory::createSolarSystem();
    scenes[4] = SceneFactory::createLitSolarSystem();
    scenes[5] = SceneFactory::createNightForest();
	scenes[6] = SceneFactory::createFiona();
	scenes[7] = SceneFactory::createClassroom();
	scenes[8] = SceneFactory::createTerrain();
	scenes[9] = SceneFactory::createBezierTrack();
	scenes[10] = SceneFactory::createInstancedForest();

    signature = SceneFactory::createSignature();

    // New cameras did not exist during the initial framebuffer resize.
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    resizeFramebuffer(width, height);
}

void Application::switchScene(int index)
{
	if (index >= 0 && index < static_cast<int>(scenes.size()) && scenes[index])
	{
		activeScene = index;
		objectToMove = nullptr;
		pickPending = false;
		resetMouseTracking();
	}
}

void Application::run()
{
	const double startTime = glfwGetTime();
	double previousTime = startTime;

	while (!glfwWindowShouldClose(window))
	{
		const double currentTime = glfwGetTime();
		float deltaTime = static_cast<float>(currentTime - previousTime);
		previousTime = currentTime;

		if (deltaTime > 0.1f)
        {
            deltaTime = 0.1f;
        }

		float forwardInput = 0.0f;
		float rightInput = 0.0f;

		if (isKeyHeld(GLFW_KEY_W))
		{
			forwardInput += 1.0f;
		}
		if (isKeyHeld(GLFW_KEY_S))
		{
			forwardInput -= 1.0f;
		}
		if (isKeyHeld(GLFW_KEY_D))
		{
			rightInput += 1.0f;
		}
		if (isKeyHeld(GLFW_KEY_A))
		{
			rightInput -= 1.0f;
		}

		scenes[activeScene]->moveCamera(forwardInput, rightInput, deltaTime);

		const double timeSeconds = currentTime - startTime;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		scenes[activeScene]->draw(timeSeconds, pickPending);
		processPendingPick(timeSeconds);

		glDisable(GL_DEPTH_TEST);
		signature->draw(timeSeconds);
		glEnable(GL_DEPTH_TEST);

		// Display the rendered frame
		glfwSwapBuffers(window);
		// Process events
		glfwPollEvents();
	}
}

Application::~Application()
{
	if (window)
	{
		glfwMakeContextCurrent(window);
		for (auto& scene : scenes)
		{
			scene.reset();
		}

		signature.reset();

		glfwDestroyWindow(window);
	}

	if (glfwinitialized)
	{
		glfwTerminate();
	}
}
