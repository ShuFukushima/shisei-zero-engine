#include <iostream>
#include <filesystem>
#include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION	// この行がないとstb_image内のヘッダーだけ読まれる
#include "stb_image.h"
#include "Mat4.h"

using namespace std;

// 上下左右の角度
float yaw = 0.0f;		
float pitch = 0.0f;		
// 前に呼ばれた時のx,yの値
double lastX = 0.0;
double lastY = 0.0;
// まだ1回も呼ばれていないことを覚える変数
bool isFirstMove = true;

// カーソルが動くたびに GLFW が呼ぶ
void onCursorMove(GLFWwindow* window, double x, double y)
{
	// 最初の1回は急激な変化を防ぐために値更新のみ
	if (isFirstMove)
	{
		lastX = x;
		lastY = y;
		isFirstMove = false;
		return;
	}

	// x, y は、窓の左上を (0, 0) とした、カーソルの場所。y は下へ行くほど大きい
	// 縦横に動いた量
	double dx = x - lastX;
	double dy = y - lastY;

	lastX = x;
	lastY = y;

	yaw = yaw + (float)dx * 0.002f;
	pitch = pitch - (float)dy * 0.002f;
}

// キー入力のコールバックの定義
void callKey(GLFWwindow* window, int firstKeyNum, int num, int pressState, int secondKeyNum)
{
	cout << "key number : " << firstKeyNum << " press state : " << pressState << endl;

	// キーがEsc、かつ、押された場合
	if (firstKeyNum == GLFW_KEY_ESCAPE && pressState == GLFW_PRESS)
	{
		// ウィンドウを閉じる印を立てる
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

// OpenGLが呼ぶエラー時のコールバック関数
// APIENTRY：Windowsで「関数の呼び方の取り決め」を、呼ぶ側・呼ばれる側で合わせるための印
void APIENTRY onGlDebugMessage(GLenum source, GLenum type, GLuint id, GLenum severity,
	GLsizei length, const GLchar* message, const void* userParam)
{
	cerr << "OpenGL error : " << "source : " << source << " type : " << type << " id : " << id << " severity : " << severity << endl;
	cerr << "message : " << message << endl;
}

// エラーのコールバックの定義
void callError(int errorNum, const char* expSentence)
{
	cout << "GLFW error number : " << errorNum << " " << expSentence << endl;
}

// ウィンドウの大きさ変更時に呼ばれるコールバック関数
void changeWindowSize(GLFWwindow* window, int width, int height)
{
	// 受け取った幅と高さを出力
	cout << "window size  width : " << width << " height : " << height << endl;
	// ビューポートを設定し、描画する範囲を設定し直す
	glViewport(0, 0, width, height);
}

// 共通のシェーダーコードをまとめる関数
GLuint compileShader(GLenum type, const char* code, const char* label)
{
	// シェーダー1本分の入れ物を作成
	GLuint shaderID = glCreateShader(type);
	cout << label << " shader ID : " << shaderID << endl;

	// シェーダーオブジェクトにGLSLのコードを渡す
	glShaderSource(shaderID, 1, &code, nullptr);

	// シェーダーをコンパイルする
	glCompileShader(shaderID);

	// 正常にコンパイルできたかを尋ねる
	GLint successShaderCompile = 0;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &successShaderCompile);
	cout << label << " shader compile success? : " << successShaderCompile << endl;

	// 失敗した場合にログを受け取る
	if (successShaderCompile == 0)
	{
		// ログを受け取るための配列を作成
		char logArray[512];
		glGetShaderInfoLog(shaderID, 512, nullptr, logArray);
		cout << label << " shader compile false..." << endl;
		cout << logArray << endl;
	}
	else
	{
		cout << label << " shader compile success!" << endl;
	}

	return shaderID;
}

// シェーダーの作成とシェーダープログラムをまとめる関数
GLuint createProgram(const char* vertexCode, const char* fragmentCode)
{
	// 頂点シェーダー、フラグメントシェーダーを作成
	GLuint vertexShaderID = compileShader(GL_VERTEX_SHADER, vertexCode, "vertex");	// 頂点シェーダー
	GLuint fragmentShaderID = compileShader(GL_FRAGMENT_SHADER, fragmentCode, "fragment");	// フラグメントシェーダー

	// シェーダープログラムのIDを作成
	GLuint shaderProgramID = glCreateProgram();
	cout << "shader program ID : " << shaderProgramID << endl;
	// シェーダープログラムに取り付ける頂点シェーダーとフラグメントシェーダーを指定
	glAttachShader(shaderProgramID, vertexShaderID);
	glAttachShader(shaderProgramID, fragmentShaderID);

	// リンクするシェーダープログラムを指定
	glLinkProgram(shaderProgramID);

	// 正常にリンクできたかを尋ねる
	GLint successShaderProgramLink = 0;
	glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &successShaderProgramLink);
	cout << "shader program link success? : " << successShaderProgramLink << endl;

	// 失敗した場合にログを受け取る
	if (successShaderProgramLink == 0)
	{
		// ログを受け取るための配列を作成
		char logArray[512];
		glGetProgramInfoLog(shaderProgramID, 512, nullptr, logArray);
		cout << "shader program link false..." << endl;
		cout << logArray << endl;
	}
	else
	{
		cout << "shader program link success!" << endl;
	}

	// リンクが終了し不要になったシェーダーオブジェクトを破棄する
	glDeleteShader(vertexShaderID);
	glDeleteShader(fragmentShaderID);

	// プログラムIDを返す
	return shaderProgramID;

}

int main()
{
	// -----ここから始まり-----
	// 作業ディレクトリを出力する
	cout << "cwd : " << filesystem::current_path() << endl;

	// GLFWのエラーコールバック関数に呼び出す関数を登録
	glfwSetErrorCallback(callError);

	// GLFWの初期化処理。戻り値はint。
	int init = glfwInit();
	// 初期化が失敗したら停止する
	if (init == GLFW_FALSE)
	{
		cout << "GLFW initialize false..." << endl;
		return 1;
	}
	else
	{
		// 初期化が成功したことを知らせる
		cout << "GLFW initialize done!" << endl;
	}

	// 作成するウィンドウの細かい指示（OpenGLのバージョンや機能）
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_CONTEXT_DEBUG, GLFW_TRUE);	// 間違いの報告を行う特別な机を使用する

	// ウィンドウを作成する。glfwCreateWindowはウィンドウがどのメモリにあるかを指すポインタが返り値。
	GLFWwindow* window = glfwCreateWindow(800, 600, "shisei-zero-engine", nullptr, nullptr);
	if (window == nullptr)
	{
		cout << "Window generate false..." << endl;
		// GLFWの終了処理
		glfwTerminate();
		return 1;
	}
	else
	{
		// ウィンドウ生成に成功したと表示
		cout << "Window generate done!" << endl;
	}

	// OpenGLがどのウィンドウに対してグラフィックス描画をするかを指定する（今回なら上で作成したウィンドウ）
	glfwMakeContextCurrent(window);

	// 画面が1秒間に決まった回数だけ書き変わる
	glfwSwapInterval(1);

	// GLADにOpenGLの関数の場所をいれる（失敗したら戻り値0）
	int openglVersion = gladLoadGL(glfwGetProcAddress);
	if (openglVersion == 0)
	{
		cout << "glad not get address..." << endl;
		glfwDestroyWindow(window);
		glfwTerminate();

		return 1;
	}
	else
	{
		cout << "glad get address! opengl version : " << GLAD_VERSION_MAJOR(openglVersion) << "." << GLAD_VERSION_MINOR(openglVersion) << endl;
	}

	// ウィンドウの初期状態の大きさをチェック
	int windowWidth = 0;
	int windowHeight = 0;
	glfwGetFramebufferSize(window, &windowWidth, &windowHeight);
	cout << "window size  width : " << windowWidth << " height : " << windowHeight << endl;

	// デバッグコンテキストがオンになっているかチェック
	GLint flags = 0;
	glGetIntegerv(GL_CONTEXT_FLAGS, &flags);	// このコンテキストにおけるデバッグコンテキストがオンになってるかを出力引数に渡す
	bool debugCtx = (flags & GL_CONTEXT_FLAG_DEBUG_BIT) != 0;	// フラグ情報から、デバッグビットのビットだけを取り出し、1か0かを判断する
	std::cout << "debug context: " << (debugCtx ? "yes" : "no") << "\n";
	cout << "flags : " << flags << endl;
	// デバッグコンテキストである　かつ　GL_KHR_debugが使用できるなら
	if (debugCtx && GLAD_GL_KHR_debug) {
		// OpenGLの機能を1ついれる関数
		// 報告機能そのもの
		glEnable(GL_DEBUG_OUTPUT);
		// 報告を、原因となった命令のその場で行わせる機能
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		// 報告を受け取るコールバックを登録する関数
		glDebugMessageCallback(onGlDebugMessage, nullptr);
	}

	// コールバック関数にキー入力時の処理を記述した関数を登録
	glfwSetKeyCallback(window, callKey);
	// コールバック関数にマウスカーソル移動時の処理を記述した関数を登録
	glfwSetCursorPosCallback(window, onCursorMove);
	// カーソルを隠し、窓の外へ出ないようにする
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	// コールバック関数にウィンドウサイズが変更されたときの処理を記述した関数を登録
	glfwSetFramebufferSizeCallback(window, changeWindowSize);

	// 頂点配列を格納する（位置が3つ、テクスチャ座標2つ）
	float vertexArray[] = {
		-0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
		-0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 0.0f, 0.0f,	// ここから背面
		-0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
		-0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.5f, 0.0f, 0.0f,	// ここから右面
		0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, 0.0f, 0.0f,	// ここから左面
		-0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		-0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
		-0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
		-0.5f, 0.5f, 0.5f, 0.0f, 0.0f,	// ここから上面
		0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
		0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
		-0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.5f, 0.0f, 0.0f,	// ここから底面
		-0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
		-0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
		0.5f, -0.5f, -0.5f, 0.0f, 1.0f
	};
	
	unsigned int triangleVer[36] = { 0, 1, 2, 0, 2, 3,
		4, 5, 6, 4, 6, 7,
		8, 9, 10, 8, 10, 11,
		12, 13, 14, 12, 14, 15,
		16, 17, 18, 16, 18, 19,
		20, 21, 22, 20, 22, 23};

	// 配列全体のバイト数を出力
	cout << "vertex array bytes : " << sizeof(vertexArray) << endl;

	// オブジェクト（データの置き場所）のIDを確保する
	GLuint vboID = 0;
	cout << "vboID befor : " << vboID << endl;
	// バッファオブジェクト用の使用されていないIDをもらう（個数、IDのいれる場所）
	glGenBuffers(1, &vboID);
	cout << "vboID after : " << vboID << endl;

	// 操作するバッファを示す（頂点バッファ用メモリ、メモリのID）
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	// 現在バインドされているバッファにデータを送る
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexArray), vertexArray, GL_STATIC_DRAW);
	// 今バインドされているバッファは何バイトかを出力
	GLint gpuBufferSize = 0;
	glGetBufferParameteriv(GL_ARRAY_BUFFER, GL_BUFFER_SIZE, &gpuBufferSize);
	cout << "now bind buffer size : " << gpuBufferSize << endl;

	// 頂点シェーダーを記述（GLSL この文字列をGPUのドライバがGLSLとして解釈する）
	const char* vertexShaderCode = R"(#version 330 core
layout (location = 0) in vec3 vertexInput;
layout (location = 1) in vec2 texturePos;

out vec2 texturePosOut;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main()
{
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(vertexInput, 1.0);

	texturePosOut = texturePos;
}
)";
	// 記述できたか確認
	cout << "----------" << endl;
	cout << vertexShaderCode;
	cout << "----------" << endl;

	// フラグメントシェーダーを記述
	const char* fragmentShaderCode = R"(#version 330 core
in vec2 texturePosOut;
uniform sampler2D useTex;
out vec4 fragmentColor;

void main()
{
	fragmentColor = texture(useTex, texturePosOut);
}
)";

	// シェーダープログラム（頂点シェーダーとフラグメントシェーダーをリンクしたもの）を作成する
	// シェーダープログラムのIDを作成
	GLuint shaderProgramID = createProgram(vertexShaderCode, fragmentShaderCode);

	// シェーダープログラムのuniformに値を入れる
	GLint modelMatrixLocation = glGetUniformLocation(shaderProgramID, "modelMatrix");
	cout << "modelMatrix location : " << modelMatrixLocation << endl;
	GLint projectionMatrixLocation = glGetUniformLocation(shaderProgramID, "projectionMatrix");
	cout << "projectionMatrix location : " << projectionMatrixLocation << endl;
	GLint viewMatrixLocation = glGetUniformLocation(shaderProgramID, "viewMatrix");
	cout << "viewMatrix Location : " << viewMatrixLocation << endl;

	// VAO（VBOをどう読めばいいか）を作成し、バインドする
	GLuint vaoID = 0;
	glGenVertexArrays(1, &vaoID);
	cout << "vao ID : " << vaoID << endl;
	// VAOをバインドする
	glBindVertexArray(vaoID);
	// 読み方を教える
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)0);					// 頂点の位置
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(sizeof(float) * 3));	// 頂点の色
	// 0番と1番の入力を有効化する
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	// EBO(Element Buffer Object 番号をGPUに送る)
	// IDをもらう
	GLuint eboID = 0;
	glGenBuffers(1, &eboID);
	// EBOをGL_ELEMENT_ARRAY_BUFFERにバインド
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	// バインドした場所に番号の配列を送る
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(triangleVer), triangleVer, GL_STATIC_DRAW);
	cout << "eboID : " << eboID << endl;


	// シェーダープログラムのuniformに値を入れる
	//GLint fragmentVarNum = glGetUniformLocation(shaderProgramID, "uChangeColor");	// GLSLにおける変数の番号を受け取るこの時、フラグメントシェーダーではなくシェーダープログラムのIDをいれる点に注意
	//cout << "uChangeColor is " << fragmentVarNum << endl;

	// 画像データを読み込む
	int imageWidth = 0;
	int imageHeight = 0;
	int imageChannel = 0;
	// 配列の読む順番を反対にする
	stbi_set_flip_vertically_on_load(1);
	// 画像データを配列化する
	unsigned char* imageArray = stbi_load("assets/imageTest.png", &imageWidth, &imageHeight, &imageChannel, 4);
	if (imageArray == nullptr)
	{
		cout << "image load failed..." << endl;
		cout << "fail reason : " << stbi_failure_reason() << endl;
		glfwTerminate();
		return 1;
	}
	else
	{
		cout << "image  width : " << imageWidth << " height : " << imageHeight << " channel : " << imageChannel << endl;
	}

	for (int i = 0; i < 3; i++)
	{
		cout << "imageArray[" << i << "] : " << (int)imageArray[i] << endl;
	}

	// 画像の配列情報をGPU側に送る
	GLuint imageTexID = 0;
	glGenTextures(1, &imageTexID);
	glBindTexture(GL_TEXTURE_2D, imageTexID);
	cout << "image texture ID : " << imageTexID << endl;
	// テクスチャの使われ方を設定する
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// 色の並びをGPUに送る
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imageWidth, imageHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageArray);
	// 縮小版の絵（ミップマップ）を作らせる
	glGenerateMipmap(GL_TEXTURE_2D);
	// stbi_loadが返したポインタを受け取り、指す色の並びを開放する
	stbi_image_free(imageArray);

	// GLFW初期化からどれぐらい経ったかの秒数を出す
	cout << "init time : " << glfwGetTime() << endl;

	// メインループ（glfwWindowShouldClose()が0ならループ）
	int frameCount = 0;	// ループ回数を数える変数
	float redValue = 0.0f;	// 赤色の強さ（0～1）
	float aspect = 1.0f;	// フレームごとのウィンドウサイズ

	// 深度によって捨てるという処理を始める
	glEnable(GL_DEPTH_TEST);

	// カメラをWASDで移動させる
	Vec3 cameraPos = Vec3(0.0f, 1.0f, 2.0f);	// カメラの場所
	Vec3 forward = Vec3(0.0f, 0.0f, -1.0f);		// 前の向き
	Vec3 up = Vec3(0.0f, 1.0f, 0.0f);			// 上の向き

	// カメラの進む距離を一定にする
	float speed = 2.0f;				// 1秒に進む距離
	double lastTime = glfwGetTime();// 前のフレームの時刻

	// カメラの視野角
	float fovY = PI / 3.0f;
	float fovSpeed = 0.5f;

	// -----ここから毎フレーム-----

	while (!glfwWindowShouldClose(window))
	{
		// ----- poll input -----
		// たまっているイベントをOS側から取得する関数（マウス操作など）
		glfwPollEvents();

		// ----- update -----
		// ループ回数を増やす
		frameCount++;
		// ウィンドウの大きさを調査する
		glfwGetFramebufferSize(window, &windowWidth, &windowHeight);
		// 高さが0の時に割らないようにする
		if (windowHeight != 0)
		{
			aspect = (float)windowWidth / (float)windowHeight;
		}
		// 時間に応じて赤の強さを変える
		double loopTime = glfwGetTime();
		double sinValue = (sin(loopTime) * 0.5) + 0.5;
		redValue = (float)sinValue;
		// 時間に応じて行き来するfloat
		float blueValue = (float)sinValue;
		// 時間に応じて行き来するxの値（行列作成時用）
		float xValue = (float)sinValue + -0.5f;

		// 前のフレームからの経過時間を求める
		float deltaTime = (float)(loopTime - lastTime);	// 前のフレームから何秒経ったか
		lastTime = loopTime;							// 次フレームのために、現在時刻を記録

		// 矢印キーで角度を変える
		float limit = 89.0f * PI / 180.0f;	// 89度をラジアンにしたモノ
		if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) yaw = yaw + 1.0f * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  yaw = yaw - 1.0f * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    pitch = pitch + 1.0f * deltaTime;
		if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  pitch = pitch - 1.0f * deltaTime;
		// 天地がひっくり返らないようにする
		if (pitch > limit)
		{
			pitch = limit;
		}
		else if(pitch < -limit)
		{
			pitch = -limit;
		}

		// 前の向きを作り直す
		forward = directionFromAngles(yaw, pitch);

		// 右の向きを調べる
		Vec3 right = normalize(cross(forward, up));

		// 床の上を歩くようにする
		Vec3 walkForward = normalize(Vec3(forward.x, 0.0f, forward.z));

		// 移動方向をまとめるための変数
		Vec3 moveDir;

		// キーが押されているかを調べる
		// 左 Shift が押されている間速度を3倍にする
		if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		{
			speed = 6.0f;
		}
		else
		{
			speed = 2.0f;
		}

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		{
			moveDir = moveDir + walkForward;
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		{
			moveDir = moveDir - walkForward;
		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			moveDir = moveDir + right;
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			moveDir = moveDir - right;
		}
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		{
			moveDir = moveDir + up;
		}
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		{
			moveDir = moveDir - up;
		}
		// Zキーが押されている間、視野角が狭くなる
		if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
		{
			fovY -= fovSpeed * deltaTime;
		}
		else
		{
			fovY += fovSpeed * deltaTime;	
		}
		if (fovY < PI / 9.0f)
		{
			fovY = PI / 9.0f;
		}
		else if (fovY > PI / 3.0f)
		{
			fovY = PI / 3.0f;
		}

		// yawとpitchを0にして、カメラ位置を初期位置に
		if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		{
			yaw = 0.0f;
			pitch = 0.0f;
			forward = directionFromAngles(yaw, pitch);
			cameraPos = Vec3(0.0f, 1.0f, 2.0f);	// 初期位置
		}

		moveDir = normalize(moveDir);							// 斜め入力時に大きさが1以上にならないようにする
		cameraPos = cameraPos + moveDir * speed * deltaTime;	// カメラを移動させる
		
		// 使用するシェーダープログラムに送るための射影行列を作成
		Mat4 projectionMatrix = Mat4::perspective(fovY, aspect, 0.1f, 100.0f);

		// ----- render -----
		// 塗りつぶす色を設定する
		glClearColor(redValue, 0.5f, 0.5f, 1.0f);

		// ウィンドウの色の表と深度情報の両方を消す
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// | →これは2つの印を1つにまとめる書き方

		// 念のためもう一度使用するテクスチャをバインドする
		glBindTexture(GL_TEXTURE_2D, imageTexID);

		// 使用するシェーダープログラムを指定する
		glUseProgram(shaderProgramID);

		// 使用するシェーダープログラムに射影変換するための行列を送る
		glUniformMatrix4fv(projectionMatrixLocation, 1, GL_FALSE, projectionMatrix.m);

		// カメラの向く方向を決定する
		Mat4 viewMatrix = lookAt(cameraPos, cameraPos + forward, up);

		// 使用するシェーダープログラムにビュー行列を送る
		glUniformMatrix4fv(viewMatrixLocation, 1, GL_FALSE, viewMatrix.m);

		// 箱を床のように描画する
		int n = 10;
		for (int i = 0; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				float leftX = -(n - 1) * 1.5f / 2.0f;  
				float x = leftX + j * 1.5f;              
				Mat4 modelMatrix = Mat4::translate(Vec3(0.0f ,0.3 * sin(loopTime + x), 0.0f)) * Mat4::translate(Vec3(x, -1.0f, -3.0f + i * -1.5f)) * Mat4::rotateY(loopTime + (float)i + (float)j);

				// 使用するシェーダープログラムに回転させるための行列を送る
				glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, modelMatrix.m);

				// 箱を描画する
				// EBOに入っている番号を前から読み、その順で頂点を使って三角形を出す
				glDrawElements(GL_TRIANGLES, sizeof(triangleVer) / sizeof(int), GL_UNSIGNED_INT, (void*)0);
			}
		}

		// ----- present -----
		// 描く絵を切り替える（ダブルバッファ。OpenGLはバックバッファに描く）
		glfwSwapBuffers(window);
	}

	// ------ここから終わり------

	// ループした回数を出力
	cout << "Loop Count : " << frameCount << endl;

	// ループ終了時点で何秒か？
	double loopEndTime = glfwGetTime();
	cout << "Loop End Time : " << loopEndTime << endl;
	cout << "1 sec loop : " << frameCount / loopEndTime << endl;

	// テクスチャの終了処理
	glDeleteTextures(1, &imageTexID);
	cout << "texture deleted!" << endl;

	// EBOの終了処理
	glDeleteBuffers(1, &eboID);
	cout << "EBO deleted!" << endl;

	// VAOの終了処理
	glDeleteVertexArrays(1, &vaoID);
	cout << "VAO deleted!" << endl;

	// シェーダープログラムの終了処理
	glDeleteProgram(shaderProgramID);
	cout << "shader program deleted!" << endl;

	// VBOの終了処理
	glDeleteBuffers(1, &vboID);
	cout << "VBO deleted!" << endl;

	// ウィンドウの終了処理
	glfwDestroyWindow(window);
	cout << "Window format." << endl;

	// GLFWの終了処理。（GLFWは準備でOSから様々なものを借りるため、それを返す）
	glfwTerminate();
	cout << "GLFW format." << endl;

	return 0;
}