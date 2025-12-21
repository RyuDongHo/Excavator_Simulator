#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <cmath>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <string>
#include <sstream>
#include <fstream>
#define CUSTOM_PI 3.141592f
using namespace glm;

// GLFW window
GLFWwindow* window;
// Cube Vertex
static const GLfloat cubeVertices[] = {
    -0.5f, -0.5f,  0.5f,    0.5f, -0.5f,  0.5f,    0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f,  0.5f,    0.5f,  0.5f,  0.5f,   -0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,   -0.5f,  0.5f, -0.5f,    0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,    0.5f,  0.5f, -0.5f,    0.5f, -0.5f, -0.5f,
    -0.5f,  0.5f, -0.5f,   -0.5f,  0.5f,  0.5f,    0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,    0.5f,  0.5f,  0.5f,    0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,    0.5f, -0.5f, -0.5f,    0.5f, -0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,    0.5f, -0.5f,  0.5f,   -0.5f, -0.5f,  0.5f,
     0.5f, -0.5f, -0.5f,    0.5f,  0.5f, -0.5f,    0.5f,  0.5f,  0.5f,
     0.5f, -0.5f, -0.5f,    0.5f,  0.5f,  0.5f,    0.5f, -0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,   -0.5f, -0.5f,  0.5f,   -0.5f,  0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f,   -0.5f,  0.5f,  0.5f,   -0.5f,  0.5f, -0.5f,
};
static const int cubeVertexCount = 36;
// Cube Normals
static const GLfloat cubeNormals[] = {
    0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,   0.0f,  0.0f,  1.0f,
    0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,   0.0f,  0.0f, -1.0f,
    0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,
    0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,   0.0f,  1.0f,  0.0f,
    0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,
    0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,   0.0f, -1.0f,  0.0f,
    1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,
    1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,   1.0f,  0.0f,  0.0f,
   -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,
   -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,  -1.0f,  0.0f,  0.0f,
};
// Cuve UV
static const GLfloat cubeUVs[] = {
    0.000059f, 0.000004f,
    0.000103f, 0.336048f,
    0.335973f, 0.335903f,
    0.000059f, 0.000004f,
    0.335973f, 0.335903f,
    0.336098f, 0.000071f,
    0.667979f, 0.335851f,
    0.336024f, 0.671877f,
    0.667969f, 0.671889f,
    0.667979f, 0.335851f,
    0.667969f, 0.671889f,
    0.668104f, 0.000013f,
    0.335973f, 0.335903f,
    0.000103f, 0.336048f,
    0.000004f, 0.671870f,
    0.335973f, 0.335903f,
    0.000004f, 0.671870f,
    0.336024f, 0.671877f,
    1.000004f, 0.671847f,
    0.999958f, 0.336064f,
    0.667979f, 0.335851f,
    1.000004f, 0.671847f,
    0.667979f, 0.335851f,
    0.668104f, 0.000013f,
    0.335973f, 0.335903f,
    0.336024f, 0.671877f,
    0.000103f, 0.336048f,
    0.335973f, 0.335903f,
    0.000103f, 0.336048f,
    0.000059f, 0.000004f,
    1.000023f, 0.000013f,
    0.667979f, 0.335851f,
    0.999958f, 0.336064f,
    1.000023f, 0.000013f,
    0.999958f, 0.336064f,
    0.668104f, 0.000013f,
};
// LoadShader & loadBmp
GLuint LoadShaders(const char* vertex_file_path, const char* fragment_file_path);
GLuint loadBMP_custom(const char* imagepath);

// Camera option & setting varibles
int cameraMode = 0; // 0: Orbit, 1: Driver View
float camYaw = 45.0f;
float camPitch = 30.0f;
float camDist = 10.0f;
double mouseX, mouseY, lastMouseX, lastMouseY;

// Object size option variables
const float GlobalScale = 1.0f;
const float trackWidth = 0.5f * GlobalScale;
const float trackLength = 2.8f * GlobalScale;
const float trackHeight = 0.4f * GlobalScale;
const float chassisGap = 0.3f * GlobalScale;
const float cabinWidth = 0.8f * GlobalScale;
const float armThickness = 0.25f * GlobalScale;
const float boomLen1 = 1.0f * GlobalScale;
const float boomLen2 = 0.8f * GlobalScale;
const float stickLen = 2.3f * GlobalScale;

// Rotation State variables
vec3 gShoulderOri(0.0f);
vec3 gElbowOri(0.0f);
vec3 gWristOri(0.0f);

// Quat variables
quat gShoulderQuat = quat(1.0f, 0.0f, 0.0f, 0.0f);   // for fisrt handle 
quat gShoulder2Quat = quat(1.0f, 0.0f, 0.0f, 0.0f);  // for second handle
quat gElbowQuat = quat(1.0f, 0.0f, 0.0f, 0.0f);      // for third handle
quat gWristQuat = quat(1.0f, 0.0f, 0.0f, 0.0f);      // for bucket

// GL variables
GLuint vao, cubeVBO, cubeUVBO, cubeNormalBO;
GLuint programID, MatrixID, ModelMatrixID, ViewMatrixID, TextureID;
GLuint LightPosID, LightColorID, LightPowerID, AmbientColorID;
GLuint Texture;

// Common Functions
// rotation movement control function (make rotation smooth)
quat RotateTowards(quat q1, quat target, float maxAngle) {
    if (maxAngle < 0.001f) return q1;
    float cosTheta = dot(q1, target);
    if (cosTheta < 0.0f) {
        target = -target;
        cosTheta = -cosTheta;
    }
    if (cosTheta > 0.9995f) return normalize(mix(q1, target, maxAngle));
    float angle = acos(cosTheta);
    float t = min(maxAngle / angle, 1.0f);
    return normalize(slerp(q1, target, t));
}
// VAO VBO set up funtion
void setVAOVBO() {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &cubeVBO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glGenBuffers(1, &cubeUVBO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeUVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeUVs), cubeUVs, GL_STATIC_DRAW);
    glGenBuffers(1, &cubeNormalBO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeNormalBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeNormals), cubeNormals, GL_STATIC_DRAW);
}
// cube draw function
void drawCube(GLuint MatrixID, const mat4& MVP, const mat4& M) {
    glUniformMatrix4fv(MatrixID, 1, GL_FALSE, &MVP[0][0]);
    glUniformMatrix4fv(ModelMatrixID, 1, GL_FALSE, &M[0][0]);
    // Bind texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, Texture);
    glUniform1i(TextureID, 0);
    // Bind Buffers
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glBindBuffer(GL_ARRAY_BUFFER, cubeUVBO);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glBindBuffer(GL_ARRAY_BUFFER, cubeNormalBO);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);

    glDrawArrays(GL_TRIANGLES, 0, cubeVertexCount);

    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDisableVertexAttribArray(2);
}
// program init function. setup shaders & texture image
void initFunc() {
    // compile shader
    programID = LoadShaders("vertexShader.vertexshader", "fragmentShader.fragmentshader");
    MatrixID = glGetUniformLocation(programID, "MVP");
    ModelMatrixID = glGetUniformLocation(programID, "M");
    ViewMatrixID = glGetUniformLocation(programID, "V");
    // setup texture
    Texture = loadBMP_custom("gold.bmp");
    TextureID = glGetUniformLocation(programID, "myTextureSampler");
    LightPosID = glGetUniformLocation(programID, "LightPosition_worldspace");
    LightColorID = glGetUniformLocation(programID, "LightColor");
    LightPowerID = glGetUniformLocation(programID, "LightPower");
    AmbientColorID = glGetUniformLocation(programID, "AmbientColor");
    glUseProgram(programID);
}

int main(void)
{
    // setup glfw
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(1600, 900, "Realistic Excavator - 2 Stage Boom", NULL, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glewExperimental = true;
    if (glewInit() != GLEW_OK) return -1;

    int fbw, fbh;
    glfwGetFramebufferSize(window, &fbw, &fbh);
    glViewport(0, 0, fbw, fbh);

    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);
    glClearColor(0.6f, 0.75f, 0.85f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    setVAOVBO();
    initFunc();

    // Simulation Control variables
    vec3 excavatorPos = vec3(0.0f, 0.0f, 0.0f);
    float moveSpeed = 6.0f;
    bool animPlaying = false;
    double animStartTime = 0.0;
    double animDuration = 3.0;
    double lastTime = glfwGetTime();
    glfwGetCursorPos(window, &lastMouseX, &lastMouseY);

    // Main Loop
    do {
        double currentTime = glfwGetTime();
        float dt = float(currentTime - lastTime);
        lastTime = currentTime;

        // Camera mode setup
        static int lastSpace = GLFW_RELEASE;
        int curSpace = glfwGetKey(window, GLFW_KEY_SPACE);
        // Cannot conver camera mode while animation playing
        if (curSpace == GLFW_PRESS && lastSpace == GLFW_RELEASE && !animPlaying) cameraMode = 1 - cameraMode;
        lastSpace = curSpace;

        // Camera Controller
        glfwGetCursorPos(window, &mouseX, &mouseY);
        if (cameraMode == 0 && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
            float sens = 0.3f;
            camYaw += (float)(mouseX - lastMouseX) * sens;
            camPitch += (float)(mouseY - lastMouseY) * sens;
            if (camPitch > 89.0f) camPitch = 89.0f;
            if (camPitch < -10.0f) camPitch = -10.0f;
        }
        lastMouseX = mouseX;
        lastMouseY = mouseY;

        // Excavator movement setup
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) excavatorPos.z -= moveSpeed * dt;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) excavatorPos.z += moveSpeed * dt;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) excavatorPos.x -= moveSpeed * dt;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) excavatorPos.x += moveSpeed * dt;

        // Animation setup
        static int lastEnter = GLFW_RELEASE;
        int curEnter = glfwGetKey(window, GLFW_KEY_ENTER);
        if (curEnter == GLFW_PRESS && lastEnter == GLFW_RELEASE && !animPlaying && cameraMode == 0) {
            animPlaying = true;
            animStartTime = currentTime;
        }
        lastEnter = curEnter;

        // Animation logic
        float t = 0.0f;
        if (animPlaying) {
            double e = currentTime - animStartTime;
            if (e >= animDuration) animPlaying = false;
            else t = float(e / animDuration);
        }

        // Boom1 (Shoulder), Boom2 (Shoulder2), Stick (Elbow), Bucket (Wrist)
        float b0 = -30.0f, b0_2 = -10.0f, b1 = -40.0f, b2 = -30.0f; // base angle
        float t0 = -20.0f, t0_2 = -30.0f, t1 = -60.0f, t2 = -70.0f; // animation angle

        // Update angle
        float phase = sin(t * CUSTOM_PI);
        float currBoom1 = radians(b0 + t0 * phase);
        float currBoom2 = radians(b0_2 + t0_2 * phase);
        float currStick = radians(b1 + t1 * phase);
        float currBucket = radians(b2 + t2 * phase);
        float interpSpeed = 5.0f;
        gShoulderQuat = RotateTowards(gShoulderQuat, angleAxis(currBoom1, vec3(-1, 0, 0)), interpSpeed * dt);
        gShoulder2Quat = RotateTowards(gShoulder2Quat, angleAxis(currBoom2, vec3(-1, 0, 0)), interpSpeed * dt);
        gElbowQuat = RotateTowards(gElbowQuat, angleAxis(currStick, vec3(-1, 0, 0)), interpSpeed * dt);
        gWristQuat = RotateTowards(gWristQuat, angleAxis(currBucket, vec3(-1, 0, 0)), interpSpeed * dt);

        // 1. Base
        mat4 ModelBase = translate(mat4(1.0f), excavatorPos);
        ModelBase = rotate(ModelBase, radians(180.0f), vec3(0, 1, 0));

        // 2. Joints Hierarchy - Setup 3 Handles
        vec3 shoulderPos = vec3(0.0f, trackHeight + 0.8f, 0.5f);
        // (1) Shoulder - first handle
        mat4 ShoulderMat = translate(ModelBase, shoulderPos) * mat4_cast(gShoulderQuat);
        // (2) Shoulder 2 - second handle
        mat4 Shoulder2Mat = translate(ShoulderMat, vec3(0.0f, boomLen1, 0.0f)) * mat4_cast(gShoulder2Quat);
        // (3) Elbow - third handle
        mat4 ElbowMat = translate(Shoulder2Mat, vec3(0.0f, boomLen2, 0.0f)) * mat4_cast(gElbowQuat);
        // (4) Wrist - bucket
        mat4 WristMat = translate(ElbowMat, vec3(0.0f, stickLen, 0.0f)) * mat4_cast(gWristQuat);


        // Camera details
        float aspect = (float)fbw / (float)fbh;
        mat4 P, V;
        // third view
        if (cameraMode == 0) {
            float radYaw = radians(camYaw);
            float radPitch = radians(camPitch);
            vec3 camOffset(
                camDist * cos(radPitch) * cos(radYaw),
                camDist * sin(radPitch),
                camDist * cos(radPitch) * sin(radYaw)
            );
            V = lookAt(excavatorPos + vec3(0, 1, 0) + camOffset, excavatorPos + vec3(0, 1, 0), vec3(0, 1, 0));
            P = perspective(radians(45.0f), aspect, 0.1f, 500.0f);
        }
        else {
            // first view
            vec4 localEyePos = vec4(-0.3f, trackHeight + 1.2f, 0.8f, 1.0f);
            vec4 localTarget = vec4(-0.3f, trackHeight + 1.2f, 50.0f, 1.0f);
            vec3 eyePos = vec3(ModelBase * localEyePos);
            vec3 target = vec3(ModelBase * localTarget);
            V = lookAt(eyePos, target, vec3(0, 1, 0));
            P = perspective(radians(80.0f), aspect, 0.1f, 300.0f);
        }

        // Lighting Setup
        vec3 lightPos0 = vec3(20.0f, 30.0f, 10.0f);
        vec3 lightColor0 = vec3(1.0f, 1.0f, 0.95f);
        float lightPower0 = 500.0f;
        vec4 localHeadlightPos = vec4(0.f, trackHeight + 1.0f, 3.5f, 1.0f);
        vec3 lightPos1 = vec3(ModelBase * localHeadlightPos);
        vec3 lightColor1 = vec3(1.0f, 1.0f, 0.9f);
        float lightPower1 = 5.0f;

        vec3 ambientColor = vec3(0.3f, 0.3f, 0.35f);

        glUniformMatrix4fv(ViewMatrixID, 1, GL_FALSE, &V[0][0]);
        glUniform3f(glGetUniformLocation(programID, "LightPosition_worldspace[0]"), lightPos0.x, lightPos0.y, lightPos0.z);
        glUniform3f(glGetUniformLocation(programID, "LightPosition_worldspace[1]"), lightPos1.x, lightPos1.y, lightPos1.z);
        glUniform3f(glGetUniformLocation(programID, "LightColor[0]"), lightColor0.r, lightColor0.g, lightColor0.b);
        glUniform3f(glGetUniformLocation(programID, "LightColor[1]"), lightColor1.r, lightColor1.g, lightColor1.b);
        glUniform1f(glGetUniformLocation(programID, "LightPower[0]"), lightPower0);
        glUniform1f(glGetUniformLocation(programID, "LightPower[1]"), lightPower1);
        glUniform3f(AmbientColorID, ambientColor.r, ambientColor.g, ambientColor.b);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        /////////////////////////////////////////////////// Render Objects ///////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        // 1. Ground(Road)
        mat4 RoadBase = translate(mat4(1.0f), vec3(0.0f, -0.06f, 0.0f));
        RoadBase = scale(RoadBase, vec3(30.0f, 0.1f, 400.0f));
        drawCube(MatrixID, P * V * RoadBase, RoadBase);
        int range = 40;
        float spacing = 8.0f;
        for (int k = -range; k < range; k++) {
            float zPos = k * spacing;
            mat4 LineCenter = translate(mat4(1.0f), vec3(0.0f, -0.05f, zPos));
            LineCenter = scale(LineCenter, vec3(0.4f, 0.12f, 4.0f));
            drawCube(MatrixID, P * V * LineCenter, LineCenter);

            for (int side = -1; side <= 1; side += 2) {
                mat4 Stripe = translate(mat4(1.0f), vec3(side * 8.0f, -0.05f, zPos));
                Stripe = scale(Stripe, vec3(3.0f, 0.11f, 1.0f));
                drawCube(MatrixID, P * V * Stripe, Stripe);
            }
        }
        // 2. Tracks
        for (int i = -1; i <= 1; i += 2) {
            mat4 Track = translate(ModelBase, vec3(i * (chassisGap + trackWidth * 0.5f), trackHeight * 0.5f, 0));
            Track = scale(Track, vec3(trackWidth, trackHeight, trackLength));
            drawCube(MatrixID, P * V * Track, Track);
        }
        mat4 Axle = translate(ModelBase, vec3(0, trackHeight * 0.5f, 0));
        Axle = scale(Axle, vec3(chassisGap * 2.5f, trackHeight * 0.5f, trackWidth * 2.0f));
        drawCube(MatrixID, P * V * Axle, Axle);
        // 3. House
        mat4 House = translate(ModelBase, vec3(0, trackHeight + 0.2f, -0.2f));
        House = scale(House, vec3(2.0f, 0.4f, 2.5f));
        drawCube(MatrixID, P * V * House, House);

        mat4 Engine = translate(ModelBase, vec3(0, trackHeight + 0.8f, -1.0f));
        Engine = scale(Engine, vec3(2.0f, 1.0f, 1.0f));
        drawCube(MatrixID, P * V * Engine, Engine);

        mat4 Vent = translate(ModelBase, vec3(0, trackHeight + 0.9f, -1.51f));
        Vent = scale(Vent, vec3(1.5f, 0.5f, 0.1f));
        drawCube(MatrixID, P * V * Vent, Vent);

        mat4 CabFrame = translate(ModelBase, vec3(-0.5f, trackHeight + 0.9f, 0.2f));
        mat4 CabGlass = CabFrame;
        CabFrame = scale(CabFrame, vec3(0.8f, 1.1f, 1.0f));
        drawCube(MatrixID, P * V * CabFrame, CabFrame);
        CabGlass = scale(CabGlass, vec3(0.75f, 0.9f, 0.95f));
        drawCube(MatrixID, P * V * CabGlass, CabGlass);


        // 4-1. Boom Part 1
        mat4 BoomPart1 = translate(ShoulderMat, vec3(0, boomLen1 * 0.5f, 0));
        BoomPart1 = scale(BoomPart1, vec3(armThickness, boomLen1, armThickness));
        drawCube(MatrixID, P * V * BoomPart1, BoomPart1);

        mat4 Piston1 = translate(ShoulderMat, vec3(0, boomLen1 * 0.3f, -0.25f));
        Piston1 = rotate(Piston1, radians(15.0f), vec3(1, 0, 0));
        Piston1 = scale(Piston1, vec3(0.1f, boomLen1 * 0.4f, 0.1f));
        drawCube(MatrixID, P * V * Piston1, Piston1);

        // 4-2. Boom Part 2
        mat4 BoomPart2 = translate(Shoulder2Mat, vec3(0, boomLen2 * 0.5f, 0));
        BoomPart2 = scale(BoomPart2, vec3(armThickness * 0.9f, boomLen2, armThickness * 0.9f));
        drawCube(MatrixID, P * V * BoomPart2, BoomPart2);

        // 5. Stick
        mat4 Stick1 = translate(ElbowMat, vec3(0, stickLen * 0.5f, 0));
        Stick1 = scale(Stick1, vec3(armThickness * 0.8f, stickLen, armThickness * 0.8f));
        drawCube(MatrixID, P * V * Stick1, Stick1);

        mat4 Piston2 = translate(ElbowMat, vec3(0, stickLen * 0.2f, 0.2f));
        Piston2 = rotate(Piston2, radians(-10.0f), vec3(1, 0, 0));
        Piston2 = scale(Piston2, vec3(0.1f, stickLen * 0.3f, 0.1f));
        drawCube(MatrixID, P * V * Piston2, Piston2);

        // 6. Bucket (Wrist)
        mat4 B_Back = translate(WristMat, vec3(0, 0.3f, -0.15f));
        B_Back = scale(B_Back, vec3(0.5f, 0.4f, 0.05f));
        drawCube(MatrixID, P * V * B_Back, B_Back);

        mat4 B_Bot = translate(WristMat, vec3(0, 0.1f, 0.05f));
        B_Bot = rotate(B_Bot, radians(45.0f), vec3(1, 0, 0));
        B_Bot = scale(B_Bot, vec3(0.5f, 0.05f, 0.4f));
        drawCube(MatrixID, P * V * B_Bot, B_Bot);

        for (int s = -1; s <= 1; s += 2) {
            mat4 B_Side = translate(WristMat, vec3(s * 0.225f, 0.25f, 0.0f));
            B_Side = rotate(B_Side, radians(90.0f), vec3(0, 1, 0));
            B_Side = scale(B_Side, vec3(0.4f, 0.3f, 0.05f));
            drawCube(MatrixID, P * V * B_Side, B_Side);
        }

        mat4 Piston3 = translate(WristMat, vec3(0, 0.2f, 0.2f));
        Piston3 = scale(Piston3, vec3(0.08f, 0.3f, 0.08f));
        drawCube(MatrixID, P * V * Piston3, Piston3);

        glfwSwapBuffers(window);
        glfwPollEvents();

    } while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && glfwWindowShouldClose(window) == 0);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeUVBO);
    glDeleteBuffers(1, &cubeNormalBO);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(programID);
    glDeleteTextures(1, &Texture);
    glfwTerminate();
    return 0;
}

// shader compile function
GLuint LoadShaders(const char* vertex_file_path, const char* fragment_file_path) {

    // Create the shaders
    GLuint VertexShaderID = glCreateShader(GL_VERTEX_SHADER);
    GLuint FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

    // Read the Vertex Shader code from the file
    std::string VertexShaderCode;
    std::ifstream VertexShaderStream(vertex_file_path, std::ios::in);
    if (VertexShaderStream.is_open()) {
        std::stringstream sstr;
        sstr << VertexShaderStream.rdbuf();
        VertexShaderCode = sstr.str();
        VertexShaderStream.close();
        // Remove UTF-8 BOM if present
        if (VertexShaderCode.size() >= 3 &&
            (unsigned char)VertexShaderCode[0] == 0xEF &&
            (unsigned char)VertexShaderCode[1] == 0xBB &&
            (unsigned char)VertexShaderCode[2] == 0xBF) {
            VertexShaderCode = VertexShaderCode.substr(3);
        }
    }
    else {
        printf("Impossible to open %s. Are you in the right directory ? Don't forget to read the FAQ !\n", vertex_file_path);
        getchar();
        return 0;
    }

    // Read the Fragment Shader code from the file
    std::string FragmentShaderCode;
    std::ifstream FragmentShaderStream(fragment_file_path, std::ios::in);
    if (FragmentShaderStream.is_open()) {
        std::stringstream sstr;
        sstr << FragmentShaderStream.rdbuf();
        FragmentShaderCode = sstr.str();
        FragmentShaderStream.close();
        // Remove UTF-8 BOM if present
        if (FragmentShaderCode.size() >= 3 &&
            (unsigned char)FragmentShaderCode[0] == 0xEF &&
            (unsigned char)FragmentShaderCode[1] == 0xBB &&
            (unsigned char)FragmentShaderCode[2] == 0xBF) {
            FragmentShaderCode = FragmentShaderCode.substr(3);
        }
    }

    GLint Result = GL_FALSE;
    int InfoLogLength;


    // Compile Vertex Shader
    printf("Compiling shader : %s\n", vertex_file_path);
    char const* VertexSourcePointer = VertexShaderCode.c_str();
    glShaderSource(VertexShaderID, 1, &VertexSourcePointer, NULL);
    glCompileShader(VertexShaderID);

    // Check Vertex Shader
    glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &Result);
    glGetShaderiv(VertexShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if (InfoLogLength > 0) {
        std::vector<char> VertexShaderErrorMessage(InfoLogLength + 1);
        glGetShaderInfoLog(VertexShaderID, InfoLogLength, NULL, &VertexShaderErrorMessage[0]);
        printf("%s\n", &VertexShaderErrorMessage[0]);
    }



    // Compile Fragment Shader
    printf("Compiling shader : %s\n", fragment_file_path);
    char const* FragmentSourcePointer = FragmentShaderCode.c_str();
    glShaderSource(FragmentShaderID, 1, &FragmentSourcePointer, NULL);
    glCompileShader(FragmentShaderID);

    // Check Fragment Shader
    glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &Result);
    glGetShaderiv(FragmentShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if (InfoLogLength > 0) {
        std::vector<char> FragmentShaderErrorMessage(InfoLogLength + 1);
        glGetShaderInfoLog(FragmentShaderID, InfoLogLength, NULL, &FragmentShaderErrorMessage[0]);
        printf("%s\n", &FragmentShaderErrorMessage[0]);
    }



    // Link the program
    printf("Linking program\n");
    GLuint ProgramID = glCreateProgram();
    glAttachShader(ProgramID, VertexShaderID);
    glAttachShader(ProgramID, FragmentShaderID);
    glLinkProgram(ProgramID);

    // Check the program
    glGetProgramiv(ProgramID, GL_LINK_STATUS, &Result);
    glGetProgramiv(ProgramID, GL_INFO_LOG_LENGTH, &InfoLogLength);
    if (InfoLogLength > 0) {
        std::vector<char> ProgramErrorMessage(InfoLogLength + 1);
        glGetProgramInfoLog(ProgramID, InfoLogLength, NULL, &ProgramErrorMessage[0]);
        printf("%s\n", &ProgramErrorMessage[0]);
    }


    glDetachShader(ProgramID, VertexShaderID);
    glDetachShader(ProgramID, FragmentShaderID);

    glDeleteShader(VertexShaderID);
    glDeleteShader(FragmentShaderID);

    return ProgramID;
}
// bmp loader function
GLuint loadBMP_custom(const char* imagepath) {

    printf("Reading image %s\n", imagepath);

    // Data read from the header of the BMP file
    unsigned char header[54];
    unsigned int dataPos;
    unsigned int imageSize;
    unsigned int width, height;
    // Actual RGB data
    unsigned char* data;

    // Open the file
    FILE* file = nullptr;
#ifdef _WIN32
    fopen_s(&file, imagepath, "rb");
#else
    file = fopen(imagepath, "rb");
#endif
    if (!file) {
        printf("%s could not be opened. Are you in the right directory ? Don't forget to read the FAQ !\n", imagepath);
        getchar();
        return 0;
    }

    // Read the header, i.e. the 54 first bytes

    // If less than 54 bytes are read, problem
    if (fread(header, 1, 54, file) != 54) {
        printf("Not a correct BMP file\n");
        fclose(file);
        return 0;
    }
    // A BMP files always begins with "BM"
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Not a correct BMP file\n");
        fclose(file);
        return 0;
    }
    // Make sure this is a 24bpp file
    if (*(int*)&(header[0x1E]) != 0) { printf("Not a correct BMP file\n");    fclose(file); return 0; }
    if (*(int*)&(header[0x1C]) != 24) { printf("Not a correct BMP file\n");    fclose(file); return 0; }

    // Read the information about the image
    dataPos = *(int*)&(header[0x0A]);
    imageSize = *(int*)&(header[0x22]);
    width = *(int*)&(header[0x12]);
    height = *(int*)&(header[0x16]);

    // Some BMP files are misformatted, guess missing information
    if (imageSize == 0)    imageSize = width * height * 3; // 3 : one byte for each Red, Green and Blue component
    if (dataPos == 0)      dataPos = 54; // The BMP header is done that way

    // Create a buffer
    data = new unsigned char[imageSize];

    // Read the actual data from the file into the buffer
    fread(data, 1, imageSize, file);

    // Everything is in memory now, the file can be closed.
    fclose(file);

    // Create one OpenGL texture
    GLuint textureID;
    glGenTextures(1, &textureID);

    // "Bind" the newly created texture : all future texture functions will modify this texture
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Give the image to OpenGL
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR, GL_UNSIGNED_BYTE, data);

    // OpenGL has now copied the data. Free our own version
    delete[] data;

    // Poor filtering, or ...
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); 

    // ... nice trilinear filtering ...
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    // ... which requires mipmaps. Generate them automatically.
    glGenerateMipmap(GL_TEXTURE_2D);

    // Return the ID of the texture we just created
    return textureID;
}
