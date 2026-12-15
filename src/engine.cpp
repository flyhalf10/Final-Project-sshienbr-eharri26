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

const float GRAVITY = 900.0f;
const int PHYSICS_STEPS = 8;
const float MAX_FRAME_TIME = 1.0f / 30.0f;

const float FLIPPER_BOUNCE = 0.5f;
const float TUNNEL_BOUNCE = 0.5f;
const float START_BLOCK_BOUNCE = 0.3f;

const float FLIPPER_ANGLE = 30.0f;
const float FLIPPER_THICKNESS = 13.0f;

const float LAUNCH_VELOCITY_X = 0.0f;
const float LAUNCH_VELOCITY_Y = 2000.0f;

const float GATE_SPEED = 80.0f;  // pixels per second

const float RAMP_BOUNCE = 0.8f;
const float RAMP_THICKNESS = 10.0f;

const float WALL_THICKNESS = 25.0f;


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

    launchTunnelLeft = make_unique<Rect>(shapeShader, vec2(width - 120, height / 2 - 70), vec2(20, height - 70), darkBlue);

    vec2 tunnelPos = launchTunnelLeft->getPos();
    float tunnelTop = tunnelPos.y + launchTunnelLeft->getSize().y / 2;
    float gateHeight = height - tunnelTop;

    // starts hidden inside the tunnel
    gate = make_unique<Rect>(shapeShader, vec2(tunnelPos.x, tunnelTop - gateHeight / 2),
                             vec2(20, gateHeight), darkBlue);
    gateStartPos = gate->getPos();

    startBlock = make_unique<Rect>(shapeShader, vec2((width - 60), 0), vec2(40, 20), darkBlue);
    ball = make_unique<Circle>(shapeShader, BALL_START_POS, 3, vec2(0,0), purple);

    vec2 a(width - 130, height);       // upper left
    vec2 b(width, height - 90);        // lower right
    vec2 mid = (a + b) * 0.5f;
    vec2 d = b - a;
    ramp = make_unique<Rect>(shapeShader, mid, vec2(glm::length(d), RAMP_THICKNESS), darkBlue);
    ramp->setPivot(mid);
    ramp->setRotation(glm::degrees(atan2(d.y, d.x)));

    leftWall = make_unique<Rect>(shapeShader, vec2(10, height / 2), vec2(WALL_THICKNESS, height), darkBlue);

    auto makeFunnel = [&](vec2 low, vec2 high) {
        vec2 center = (low + high) * 0.5f;
        vec2 f = high - low;
        auto r = make_unique<Rect>(shapeShader, center, vec2(WALL_THICKNESS, glm::length(f)), darkBlue);
        r->setPivot(center);
        r->setRotation(glm::degrees(atan2(-f.x, f.y)));
        return r;
    };
    leftFunnel = makeFunnel(vec2(width / 6 - 50, 58), vec2(10, 200));
    rightFunnel = makeFunnel(vec2(width / 6 + 250, 58), vec2(width - 130, 200));

    bumper = make_unique<Circle>(shapeShader, vec2(150, height / 2 + 100), 5, orange);
    bumper2 = make_unique<Circle>(shapeShader, vec2(500, height / 2), 5, grassGreen);

}


void Engine::checkBounds(unique_ptr<Circle> &ball) const {
    vec2 position = ball->getPos();
    vec2 velocity = ball->getVelocity();
    float ballRadius = ball->getRadius();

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
        ball->setVelocity(vec2(LAUNCH_VELOCITY_X, LAUNCH_VELOCITY_Y));
        screen = play;
    }

    if (screen == play && keys[GLFW_KEY_R]) {
        screen = start;
        ball->setVelocity(vec2(0,0));
        ball->setPos(BALL_START_POS);
        gateClosing = false;
        gate->setPos(gateStartPos);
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

}

// closest = the nearest point on an object to the ball
static void bounceAt(Circle &ball, vec2 closest, float e,
                   vec2 surfaceVel = vec2(0, 0), float thickness = 0.0f) {
    vec2 delta = ball.getPos() - closest;
    float dist = glm::length(delta);
    float r = ball.getRadius() + thickness;
    if (dist >= r || dist == 0.0f) return;

    vec2 n = delta / dist;
    ball.setPos(closest + n * r);

    float velAlongNormal = glm::dot(surfaceVel, n);

    vec2 v = ball.getVelocity() - surfaceVel;
    float vn = glm::dot(v, n);
    if (vn < 0.0f) {
        // Prevent micro-bouncing when sliding down angled ramps
        float effectiveE = (glm::abs(vn) < 15.0f) ? 0.0f : e;
        v -= (1.0f + effectiveE) * vn * n;
    }
    ball.setVelocity(v + surfaceVel);
}

static void bounceLine(Circle &ball, vec2 a, vec2 b, float e, float thickness) {
    vec2 ab = b - a;
    float t = glm::clamp(glm::dot(ball.getPos() - a, ab) / glm::dot(ab, ab), 0.0f, 1.0f);
    bounceAt(ball, a + ab * t, e, vec2(0, 0), thickness / 2);
}

static void bounceBox(Circle &ball, vec2 center, vec2 size, float e) {
    vec2 closest = glm::clamp(ball.getPos(), center - size * 0.5f, center + size * 0.5f);
    bounceAt(ball, closest, e);
}

static void bounceFlipper(Circle &ball, vec2 pivot, vec2 tip, float w) {
    vec2 ab = tip - pivot;
    float t = glm::clamp(glm::dot(ball.getPos() - pivot, ab) / glm::dot(ab, ab), 0.0f, 1.0f);
    vec2 r = ab * t;
    bounceAt(ball, pivot + r, FLIPPER_BOUNCE, vec2(-w * r.y, w * r.x), FLIPPER_THICKNESS);
}

void Engine::update() {
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    float dt = std::min(deltaTime, MAX_FRAME_TIME) / PHYSICS_STEPS;

    for (int i = 0; i < PHYSICS_STEPS; i++) {
        // has the ball made it left of the tunnel?
        if (screen == play && ball->getPos().x < gate->getPos().x - 15) {
            gateClosing = true;
        }

        if (gateClosing) {
            vec2 p = gate->getPos();
            float closedY = height - gate->getSize().y / 2;
            p.y = std::min(p.y + GATE_SPEED * dt, closedY);
            gate->setPos(p);
        }
        float funRad = glm::radians(rightFunnel->getRotation());
        vec2 funDir = vec2(-glm::sin(funRad), glm::cos(funRad));

        vec2 funA = rightFunnel->getPos() - (funDir * (rightFunnel->getSize().y / 2));
        vec2 funB = rightFunnel->getPos() + (funDir * (rightFunnel->getSize().y / 2));

        bounceLine(*ball, vec2(width / 6 - 50, 58), vec2(10, 200), TUNNEL_BOUNCE, WALL_THICKNESS);
        bounceLine(*ball, vec2(width - 130, height), vec2(width, height - 90), RAMP_BOUNCE, RAMP_THICKNESS);
        bounceLine(*ball, funA, funB, TUNNEL_BOUNCE, rightFunnel->getSize().x);
        

        bounceBox(*ball, gate->getPos(), gate->getSize(), TUNNEL_BOUNCE);
        bounceBox(*ball, leftWall->getPos(), leftWall->getSize(), TUNNEL_BOUNCE);
        bounceBox(*ball, launchTunnelLeft->getPos(), launchTunnelLeft->getSize(), TUNNEL_BOUNCE);        leftFlipper->update(keys[GLFW_KEY_LEFT] ? FLIPPER_ANGLE : 0.0f, dt);
        rightFlipper->update(keys[GLFW_KEY_RIGHT] ? -FLIPPER_ANGLE : 0.0f, dt);

        vec2 v = ball->getVelocity();
        v.y -= GRAVITY * dt;
        ball->setVelocity(v);
        ball->setPos(ball->getPos() + v * dt);

        bounceBox(*ball, startBlock->getPos(), startBlock->getSize(), START_BLOCK_BOUNCE);
        bounceFlipper(*ball, leftFlipper->getPivot(), leftFlipper->getTip(), leftFlipper->getAngularVelocity());
        bounceFlipper(*ball, rightFlipper->getPivot(), rightFlipper->getTip(), rightFlipper->getAngularVelocity());
        float ballDrawn = ball->getRadius() * ball->getSize().x;
        for (Circle* b : {bumper.get(), bumper2.get()}) {
            float reach = b->getRadius() * b->getSize().x + ballDrawn - ball->getRadius();
            bounceAt(*ball, b->getPos(), 1.5f, vec2(0, 0), reach);
        }

        if (ball->getPosY() - ball->getRadius() <= 0) {
            screen = start;
            ball->setVelocity(vec2(0,0));
            ball->setPos(BALL_START_POS);
            gateClosing = false;
            gate->setPos(gateStartPos);
        }

        checkBounds(ball);
    }
}

void Engine::render() {
    // TODO: Draw and set uniforms of shapes in proper order
    glClearColor(skyBlue.red,skyBlue.green, skyBlue.blue, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    leftFlipper->setUniformsAndDraw();
    rightFlipper->setUniformsAndDraw();
    leftWall->setUniforms();
    leftWall->draw();
    rightFunnel->setUniforms();
    rightFunnel->draw();
    startBlock->setUniforms();
    startBlock->draw();
    gate->setUniforms();
    gate->draw();
    launchTunnelLeft->setUniforms();
    launchTunnelLeft->draw();
    bumper->setUniforms();
    bumper->draw();
    bumper2->setUniforms();
    bumper2->draw();
    ball->setUniforms();
    ball->draw();
    ramp->setUniforms();
    ramp->draw();
    leftFunnel->setUniforms();
    leftFunnel->draw();

    // switch (screen) {
    //     case start: {
    //         leftFlipper->setUniformsAndDraw();
    //         rightFlipper->setUniformsAndDraw();
    //         startBlock->setUniforms();
    //         startBlock->draw();
    //         launchTunnelLeft->setUniforms();
    //         launchTunnelLeft->draw();
    //         ball->setUniforms();
    //         ball->draw();
    //         gate->setPos(gate->getPos() - vec2(0, gate->getSize().y));
    //     }
    //     case play: {
    //         leftFlipper->setUniformsAndDraw();
    //         rightFlipper->setUniformsAndDraw();
    //         startBlock->setUniforms();
    //         startBlock->draw();
    //         launchTunnelLeft->setUniforms();
    //         launchTunnelLeft->draw();
    //         ball->setUniforms();
    //         ball->draw();
    //         gate->setUniforms();
    //         gate->draw();
    //
    //     }
    // }


    glfwSwapBuffers(window);



}

bool Engine::shouldClose() {
    return glfwWindowShouldClose(window);
}
