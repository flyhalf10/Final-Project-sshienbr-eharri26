#include "engine.h"
#include <iostream>

const color skyBlue(77/255.0, 213/255.0, 240/255.0);
const color grassGreen(26/255.0, 176/255.0, 56/255.0);
const color darkGreen(27/255.0, 81/255.0, 45/255.0);
const color white(1, 1, 1);
const color brickRed(201/255.0, 20/255.0, 20/255.0);
const color darkBlue(1/255.0, 110/255.0, 214/255.0);
const color purple(119/255.0, 11/255.0, 224/255.0);
const color black(0, 0, 0);
const color magenta(1, 0, 1);
const color orange(1, 163/255.0, 22/255.0);
const color cyan (0, 1, 1);

enum state {start, play, over};
state screen = start;

Engine::Engine() : keys() {
    this->initWindow();
    this->initShaders();
    this->initShapes();
}

Engine::~Engine() {}

unsigned int Engine::initWindow(bool debug) {
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, false);

    window = glfwCreateWindow(width, height, "engine", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    // OpenGL configuration
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glfwSwapInterval(1);

    return 0;
}

void Engine::initShaders() {
    // load shader manager
    shaderManager = make_unique<ShaderManager>();

    // Load shader into shader manager and retrieve it
    shapeShader = this->shaderManager->loadShader("../res/shaders/shape.vert", "../res/shaders/shape.frag",  nullptr, "shape");

    // Set uniforms that never change
    shapeShader.use();
    shapeShader.setMatrix4("projection", this->PROJECTION);
}

void Engine::initShapes() {
    leftFlipper = make_unique<FlipperLeft>(shapeShader, vec2(width / 6, 50));
    rightFlipper = make_unique<FlipperRight>(shapeShader, vec2(width / 6 + 200, 50));
    // ball = make_unique<Circle>(shapeShader, vec2(400, 500), 3.0f, purple);
    float radius = 3;
    vec2 velocity(50, -100);


    float startBlockWidth = width / 2 + (width / 3);
    vec2 startBlockPos = vec2(startBlockWidth, 0);
    vec2 startBallPos = vec2(startBlockWidth, 28);

    launchTunnelLeft = make_unique<Rect>(shapeShader, vec2(width / 2 + 120, height / 2 - 70), vec2(20, height - 70), brickRed);
    startBlock = make_unique<Rect>(shapeShader, startBlockPos, vec2(40, 20), brickRed);

    ball = make_unique<Circle>(shapeShader, startBallPos, radius, vec2(0,0), purple);

    // TODO: Initialize shapes
}


void Engine::checkBounds(unique_ptr<Circle> &ball) const {
    vec2 position = ball->getPos();
    vec2 velocity = ball->getVelocity();
    float ballRadius = ball->getRadius();

    position += velocity * deltaTime;

    // If any bubble hits the edges of the screen, bounce it in the other direction
    if (position.x - ballRadius <= 0) {
        position.x = ballRadius;
        velocity.x = -velocity.x;
    }
    if (position.x + ballRadius >= width) {
        position.x = width - ballRadius;
        velocity.x = -velocity.x;
    }
    if (position.y - ballRadius <= 0) {
        position.y = ballRadius;
        velocity.y = -velocity.y;
    }
    if (position.y + ballRadius >= height) {
        position.y = height - ballRadius;
        velocity.y = -velocity.y;
    }

    ball->setPos(position);
    ball->setVelocity(velocity);
}

void Engine::processInput() {
    glfwPollEvents();

    if (screen == start && keys[GLFW_KEY_SPACE]) {
        ball->setVelocity(vec2(30,400));
        screen = play;
    }

    // Set keys to true if pressed, false if released
    for (int key = 0; key < 1024; ++key) {
        if (glfwGetKey(window, key) == GLFW_PRESS)
            keys[key] = true;
        else if (glfwGetKey(window, key) == GLFW_RELEASE)
            keys[key] = false;
    }

    // Close window if escape key is pressed
    if (keys[GLFW_KEY_ESCAPE])
        glfwSetWindowShouldClose(window, true);

    bool leftFlipped = glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS;
    bool rightFlipped = glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS;


    if (keys[GLFW_KEY_LEFT]) {
            leftFlipper->rotate(30.0f);
    }

    if (leftFlippedLastFrame && glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_RELEASE) {
        leftFlipper->rotate(0.0f);
    }

    if (keys[GLFW_KEY_RIGHT]) {
        rightFlipper->rotate(-30.0f);
    }

    if (rightFlippedLastFrame && glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_RELEASE) {
        rightFlipper->rotate(0.0f);
    }

    leftFlippedLastFrame = leftFlipped;
    rightFlippedLastFrame = rightFlipped;
}

void Engine::update() {
    // Calculate delta time
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    float yPosThisFrame = ball->getPosY();
    vec2 velocity = ball->getVelocity();

    if (yPosThisFrame > yPosLastFrame) {
        
    }

    if (leftFlipper->isOverlapping(*ball)) {
            velocity.y = -velocity.y;
            ball->setVelocity(velocity);
    }

    if (rightFlipper->isOverlapping(*ball)) {
        velocity.y = -velocity.y;
        ball->setVelocity(velocity);
    }

    if (launchTunnelLeft->isOverlapping(*ball)) {
        velocity.x = -velocity.x;
        ball->setVelocity(velocity);
    }

    checkBounds(ball);

    ball->move(ball->getVelocity() * deltaTime);

    yPosLastFrame = yPosThisFrame;

    // TODO: Implement collision-based physics between the pinball board and ball
}

void Engine::render() {
    // TODO: Draw and set uniforms of shapes in proper order
    glClearColor(skyBlue.red,skyBlue.green, skyBlue.blue, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    leftFlipper->setUniformsAndDraw();
    rightFlipper->setUniformsAndDraw();
    startBlock->setUniforms();
    startBlock->draw();
    launchTunnelLeft->setUniforms();
    launchTunnelLeft->draw();
    ball->setUniforms();
    ball->draw();

    glfwSwapBuffers(window);



}

bool Engine::shouldClose() {
    return glfwWindowShouldClose(window);
}
