#define _CRT_SECURE_NO_WARNINGS
#include <gl/glut.h>   
#include <stdio.h>
#include <math.h>
#include <iostream>
#include <string.h>
#include <vector>
using namespace std;

#define PI         3.1415926

//서브 윈도우
#define GAP         25 
GLuint window, world, screen, command;
GLuint sub_width = 250, sub_height = 250;

//카메라
GLdouble  g_playerPos[] = { 3.0, 3.0, 6.0 };
GLdouble  g_lookAt[] = { 3.0, 4.0, 3.0 };
GLfloat   g_viewAngle = 0.0;
GLfloat   g_elevationAngle = 0.0;
float   last_x, last_y, rotationX, rotationY, rad = 0;

//캐릭터 속도
const float   DEFAULT_SPEED = 0.4f;

//캐릭터 애니메이션
float   run, tog_run = -1.0, offset = 3.0;

//미로
#define MAZE_W		50
#define MAZE_H		54
vector<vector<int>>     makemiro;

#define ENDING_W    85
#define ENDING_H    24
vector<vector<int>>     clearmiro;
vector<vector<int>>     startmiro;

//스포트라이트
float   spotAngle = 20.0;
float   spotExponent = 2.0;

//텍스쳐 매핑
GLuint   texture;
BITMAPINFOHEADER   bitmapInfoHeader;
unsigned char* bitmapImage;

//Cube
#define N         50
#define M         50 
float   ver[N][M + 1][3];

//시작 끝 페이지
int gamestate = 0;
int endT = 0;
int endT1 = 0;
int Tpp = 0;
int startT = 0;

//충돌 페이지
int col = 0;
int Tt = 0;

GLfloat      colors[][3] = {
   { 1.0, 0.0, 0.0 },
   { 1.0, 1.0, 1.0 },
   { 1.0, 1.0, 0.0 },
   { 0.0, 1.0, 0.0 },
   { 0.0, 0.0, 1.0 },
   { 1.0, 0.7, 1.0 } };

GLfloat      vertices[][3] = {
   { -1.0, -1.0,  1.0 },
   { -1.0,  1.0,  1.0 },
   { 1.0,  1.0,  1.0 },
   { 1.0, -1.0,  1.0 },
   { -1.0, -1.0, -1.0 },
   { -1.0,  1.0, -1.0 },
   { 1.0,  1.0, -1.0 },
   { 1.0, -1.0, -1.0 } };

struct vector3 {
	vector3(float x1 = 0, float y1 = 0, float z1 = 0)
	{
		x = x1;
		y = y1;
		z = z1;
	}
	float	x;
	float	y;
	float	z;
};


// Vertex Data Structure
struct point3d {
	float		x;
	float		y;
	float		z;
	vector3	normal;
};
int v_no;

// Face Data Structure 
struct face3 {
	int			v1;
	int			v2;
	int			v3;
	vector3	normal;
};
int f_no;
int ki = 4;

struct temp_face {
	unsigned int veridx[3];
	unsigned int uvidx[3];
	unsigned int noridx[3];
};

vector<vector3> objT_vertices;
vector<vector3> objT_uvs;
vector<vector3> objT_normals;
vector<temp_face> objT;

//함수 정의
void init();
void cube();
void plane();
void trophy();
void run_ani();
bool Load_obj();
void collision();
void Load_miro();
void LightScene();
void multi_cube();
void start_cube();
void ending_cube();
void col_display();
void main_display();
void world_display();
void redisplay_all();
void update_camera();
void make_cube_man();
void screen_display();
void Timer(int value);
void material_display();
void AniTimer(int value);
void myGlutMotion(int x, int y);
void special(int key, int x, int y);
void polygon(int a, int b, int c, int d);
void main_reshape(int width, int height);
void world_reshape(int width, int height);
void screen_reshape(int width, int height);
void command_reshape(int width, int height);
void keyboard(unsigned char key, int x, int y);
void move_camera(int specialKey, char normalKey);
void myGlutMouse(int button, int button_state, int x, int y);
void drawText(const char* text, int length, int x, int y, int num);
unsigned char* LoadBitmapFile(const char* filename, BITMAPINFOHEADER* bitmapInfoHeader);



//함수 구현

bool Load_obj() {
	FILE* file;

	fopen_s(&file, "tro.obj", "r");
	if (file == NULL) {
		printf("Error\n");
		return false;
	}
	int v = 0;
	int t = 0;
	int n = 0;

	while (1) {
		char lineHeader[128];
		int res = fscanf_s(file, "%s", &lineHeader, sizeof(lineHeader));
		if (res == EOF)
			break;

		if (strcmp(lineHeader, "v") == 0) {
			vector3 vertex;
			fscanf_s(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
			vertex.x *= ki;
			vertex.y *= ki;
			vertex.z *= ki;
			objT_vertices.push_back(vertex);
		}
		else if (strcmp(lineHeader, "vt") == 0) {
			vector3 uv;
			fscanf_s(file, "%f %f %f\n", &uv.x, &uv.y, &uv.z);
			uv.y = -uv.y; // Invert V coordinate since we will only use DDS texture, which are inverted. Remove if you want to use TGA or BMP loaders.
			uv.x *= ki;
			uv.y *= ki;
			objT_uvs.push_back(uv);
		}
		else if (strcmp(lineHeader, "vn") == 0) {
			vector3 normal;
			fscanf_s(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
			normal.x *= ki;
			normal.y *= ki;
			normal.z *= ki;
			objT_normals.push_back(normal);
		}
		else if (strcmp(lineHeader, "f") == 0) {
			string vertex1, vertex2, vertex3;
			temp_face temp;
			int matches = fscanf_s(file, "%d/%d/%d %d/%d/%d %d/%d/%d\n", &temp.veridx[0], &temp.uvidx[0], &temp.noridx[0], &temp.veridx[1], &temp.uvidx[1], &temp.noridx[1], &temp.veridx[2], &temp.uvidx[2], &temp.noridx[2]);
			if (matches != 9) {
				printf("Error\n");
				return false;
			}
			objT.push_back(temp);
		}
	}
	fclose(file);
}

void trophy() {

	glColor3f(1, 1, 0);
	for (int i = 0; i < objT.size(); i++) {
		glBegin(GL_POLYGON);
		glNormal3f(objT_normals[objT[i].noridx[0] - 1].x, objT_normals[objT[i].noridx[0] - 1].y, objT_normals[objT[i].noridx[0] - 1].z);

		glVertex3f(objT_vertices[objT[i].veridx[0] - 1].x, objT_vertices[objT[i].veridx[0] - 1].y, objT_vertices[objT[i].veridx[0] - 1].z);

		glNormal3f(objT_normals[objT[i].noridx[1] - 1].x, objT_normals[objT[i].noridx[1] - 1].y, objT_normals[objT[i].noridx[1] - 1].z);

		glVertex3f(objT_vertices[objT[i].veridx[1] - 1].x, objT_vertices[objT[i].veridx[1] - 1].y, objT_vertices[objT[i].veridx[1] - 1].z);

		glNormal3f(objT_normals[objT[i].noridx[2] - 1].x, objT_normals[objT[i].noridx[2] - 1].y, objT_normals[objT[i].noridx[2] - 1].z);

		glVertex3f(objT_vertices[objT[i].veridx[2] - 1].x, objT_vertices[objT[i].veridx[2] - 1].y, objT_vertices[objT[i].veridx[2] - 1].z);
		glEnd();
	}
	glFlush();
}

unsigned char* LoadBitmapFile(const char* filename, BITMAPINFOHEADER* bitmapInfoHeader)
{
	FILE* filePtr;
	BITMAPFILEHEADER   bitmapFileHeader;
	unsigned char* bitmapImage;
	int               imageIdx = 0;
	unsigned char      tempRGB;

	filePtr = fopen(filename, "rb");
	if (filePtr == NULL)
		return NULL;

	// 비트맵 파일 헤드를 읽는다.
	fread(&bitmapFileHeader, sizeof(BITMAPFILEHEADER), 1, filePtr);

	// 윈도우즈 BMP 파일인지 확인한다. 
	if (bitmapFileHeader.bfType != 'MB') {
		fclose(filePtr);
		return   (NULL);
	}

	// 비트맵 정보 헤드를 읽는다.
	fread(bitmapInfoHeader, sizeof(BITMAPINFOHEADER), 1, filePtr);

	// 파일 포인터를 비트맵 데이터의 시작 위치로 옮긴다. 
	fseek(filePtr, bitmapFileHeader.bfOffBits, SEEK_SET);

	// 비트맵 이미지 데이터를 넣을 메모리를 할당한다. 
	bitmapImage = (unsigned char*)malloc(bitmapInfoHeader->biSizeImage);

	//메모리가 제대로 할당되었는지 확인 
	if (!bitmapImage) {
		free(bitmapImage);
		fclose(filePtr);
		return NULL;
	}

	// 메모리에 비트맵 데이트를 읽어드림 
	fread(bitmapImage, 1, bitmapInfoHeader->biSizeImage, filePtr);

	// 제대로 들어갔는지 확인 
	if (bitmapImage == NULL) {
		fclose(filePtr);
		return NULL;
	}

	//BMP는 BGR형식이므로 R과 B를 서로 교체해야 함
	for (imageIdx = 0; imageIdx < bitmapInfoHeader->biSizeImage; imageIdx += 3) {
		tempRGB = bitmapImage[imageIdx];
		bitmapImage[imageIdx] = bitmapImage[imageIdx + 2];
		bitmapImage[imageIdx + 2] = tempRGB;
	}

	// 파일을 닫고 비트맵 이미지 데이터 반환 
	fclose(filePtr);
	return   bitmapImage;
}

void drawText(const char* text, int length, int x, int y, int num) {
	glRasterPos2f(x, y);
	if (num == 1) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, (int)text[i]);
		}
	}
	if (num == 2) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, (int)text[i]);
		}
	}
	if (num == 3) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, (int)text[i]);
		}
	}
	if (num == 4) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_8_BY_13, (int)text[i]);
		}
	}
	if (num == 5) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_9_BY_15, (int)text[i]);
		}
	}
}

void polygon(int a, int b, int c, int d) {
	glBegin(GL_POLYGON);
	glColor3fv(colors[a]);
	glVertex3fv(vertices[a]);
	glVertex3fv(vertices[b]);
	glVertex3fv(vertices[c]);
	glVertex3fv(vertices[d]);
	glEnd();
}

void cube() {
	polygon(0, 3, 2, 1);
	polygon(2, 3, 7, 6);
	polygon(3, 0, 4, 7);
	polygon(1, 2, 6, 5);
	polygon(4, 5, 6, 7);
	polygon(5, 4, 0, 1);
}

void plane() {
	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D);
	glColor3f(0.3, 0.3, 0.3);
	glBegin(GL_POLYGON);
	glTexCoord2f(0.0f, 16.0f); glVertex3f(-1.0, -2.0, -1.0);
	glTexCoord2f(16.0f, 16.0f); glVertex3f(-1.0, -2.0, MAZE_W * 2);
	glTexCoord2f(16.0f, 0.0f); glVertex3f(MAZE_H * 2 - 1, -2.0, MAZE_W * 2);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(MAZE_H * 2 - 1, -2.0, -1.0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_LIGHTING);
}

void Load_miro() {
	int num;
	FILE* fp = NULL;
	if (fopen_s(&fp, "newmaze.txt", "r") != NULL) {
		cout << " Can not open file \n";
		exit(1);
	}
	for (int i = 0; i < MAZE_H; i++) {
		vector<int> temp;
		for (int j = 0; j < MAZE_W; j++) {
			fscanf_s(fp, "%1d", &num);
			temp.push_back(num);
		}
		makemiro.push_back(temp);
	}
	fclose(fp);
}

void Load_ending() {
	int numnum;
	FILE* fpp = NULL;
	if (fopen_s(&fpp, "gameclear.txt", "r") != NULL) {
		cout << " Can not open file \n";
		exit(1);
	}
	for (int i = 0; i < ENDING_H; i++) {
		vector<int> temp;
		for (int j = 0; j < ENDING_W; j++) {
			fscanf_s(fpp, "%1d", &numnum);
			temp.push_back(numnum);
		}
		clearmiro.push_back(temp);
	}
	fclose(fpp);
}

void Load_start() {
	int numnum;
	FILE* fpp = NULL;
	if (fopen_s(&fpp, "gamestart.txt", "r") != NULL) {
		cout << " Can not open file \n";
		exit(1);
	}
	for (int i = 0; i < ENDING_H; i++) {
		vector<int> temp;
		for (int j = 0; j < ENDING_W; j++) {
			fscanf_s(fpp, "%1d", &numnum);
			temp.push_back(numnum);
		}
		startmiro.push_back(temp);
	}
	fclose(fpp);
}

void make_cube_man() {
	//머리
	glPushMatrix();
	glTranslatef(0.0, offset, 0.0);
	cube();
	glPopMatrix();

	//몸통
	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.0);
	glScalef(1.0, 1.5, 1.5);
	cube();
	glPopMatrix();

	//팔
	glPushMatrix();
	glTranslatef(0.0, 1.0, 1.0 * offset - 0.75);
	glRotated(0.0 + run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.0, -1.0 * offset + 0.75);
	glTranslatef(0.0, 0.5, 1.0 * offset - 0.5);
	glScalef(1.0, 1.0, 0.5);
	cube();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0, 1.0, 1.0 * offset - 0.75);
	glRotated(0.0 + run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.0, -1.0 * offset + 0.75);
	glTranslatef(0.0, -0.5, 1.0 * offset - 0.25);
	glRotated(10, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 0.5, -1.0 * offset + 0.25);
	glTranslatef(0.0, -1.75, 1.0 * offset - 0.5);
	glScalef(1.0, 1.0, 0.5);
	cube();
	glPopMatrix();

	//팔
	glPushMatrix();
	glTranslatef(0.0, 1.0, -1.0 * offset + 0.75);
	glRotated(0.0 - run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.0, 1.0 * offset - 0.75);
	glTranslatef(0.0, 0.5, -1.0 * offset + 0.5);
	glScalef(1.0, 1.0, 0.5);
	cube();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0, 1.0, -1.0 * offset + 0.75);
	glRotated(0.0 - run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.0, 1.0 * offset - 0.75);
	glTranslatef(0.0, -0.5, -1.0 * offset + 0.25);
	glRotated(10.0, 0.0, 0.0, 1.0);
	glTranslatef(0.0, 0.5, 1.0 * offset - 0.25);
	glTranslatef(0.0, -1.75, -1.0 * offset + 0.5);
	glScalef(1.0, 1.0, 0.5);
	cube();
	glPopMatrix();


	//다리
	glPushMatrix();
	glRotated(0.0 - run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.25 * offset, 1.0);
	glScalef(1.0, 2.0, 0.5);
	cube();
	glPopMatrix();

	//다리
	glPushMatrix();
	glRotated(0.0 + run, 0.0, 0.0, 1.0);
	glTranslatef(0.0, -1.25 * offset, -1.0);
	glScalef(1.0, 2.0, 0.5);
	cube();
	glPopMatrix();
}

void run_ani() {
	if (run == -20.0) {
		tog_run *= -1.0;
	}
	if (run == 20.0) {
		tog_run *= -1.0;
	}
	if (tog_run == 1.0) {
		run -= 2.0;
	}
	else {
		run += 2.0;
	}
}

void init() {

	run = 0;
	endT = 0;
	endT1 = 0;
	startT = 0.0;
	if (gamestate != 1) {
		Tpp = -5;
	}
	else {
		Tpp = 0;
	}

	Load_miro();
	Load_start();
	Load_ending();
	Load_obj();
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_LIGHTING);
	float lightAmb[] = { 0.0, 0.0, 0.0, 1.0 };
	float light1[] = { 1.0, 1.0, 1.0, 1.0 };
	float lightDifAndSpec[] = { 1.0, 1.0, 1.0, 1.0 };
	float globAmb[] = { 0.1, 0.1, 0.1, 1.0 };

	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDifAndSpec);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightDifAndSpec);

	glEnable(GL_LIGHT0);

	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globAmb);
	glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

	float matSpec[] = { 1.0, 1.0, 1.0, 1.0 };
	float matShine[] = { 50.0 };

	glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
	glMaterialfv(GL_FRONT, GL_SHININESS, matShine);

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
	glEnable(GL_DEPTH_TEST);

	bitmapImage = LoadBitmapFile("floor.bmp", &bitmapInfoHeader);

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bitmapInfoHeader.biWidth,
		bitmapInfoHeader.biHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, bitmapImage);
}

void LightScene() {

	float lightPos[] = { 0.0, -1.0, 0.0, 1.0 };
	float spotDirection[] = { 0.1, 0.0, 0.0 };

	glPushMatrix();

	glTranslatef(g_playerPos[0], 3.0, g_playerPos[2]);
	glRotatef(-g_viewAngle, 0.0, 1.0, 0.0);

	glPushMatrix();
	glTranslatef(0.5, 0, 0);
	glDisable(GL_LIGHTING);
	glRotatef(-90, 0.0, 1.0, 0.0);
	glColor3f(1.0, 1.0, 1.0);
	//glutWireCone(2.0 * tan(spotAngle / 180.0 * PI), 1.0, 10, 10);
	glEnable(GL_LIGHTING);
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	glPopMatrix();

	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotAngle);
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDirection);
	glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
	glPopMatrix();
}

void multi_cube() {

	float r = 2.0;
	for (int i = 0; i < MAZE_H; i++) {
		for (int j = 0; j < MAZE_W; j++) {
			if (makemiro[i][j] == 1) {
				glPushMatrix();
				glTranslatef(i * 2.0, -1.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(0.35, 0.35, 0.35);
				glutSolidSphere(r, 10.0, 16.0);
				//glutSolidCube(a);
				glPopMatrix();
				glPushMatrix();
				glTranslatef(i * 2.0, 1.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(0.35, 0.35, 0.35);
				glutSolidSphere(r, 10.0, 16.0);
				//glutSolidCube(a);
				glPopMatrix();
				glPushMatrix();
				glTranslatef(i * 2.0, 3.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(0.35, 0.35, 0.35);
				glutSolidSphere(r, 10.0, 16.0);
				//glutSolidCube(a);
				glPopMatrix();
			}
			if (makemiro[i][j] == 2) {
				glPushMatrix();
				glTranslatef(i * 2.0, 1.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(0.0, 0.7, 0.0);
				trophy();
				glPopMatrix();
			}
		}
	}
	glPopMatrix();
}

void ending_cube() {

	glDisable(GL_LIGHTING);
	glRotatef(180, 0, 1, 0);
	glScalef(0.5, 0.5, 0.5);
	for (int i = 0; i < ENDING_H; i++) {
		for (int j = 0; j < ENDING_W; j++) {
			if (clearmiro[i][j] == 3) {
				glPushMatrix();
				glRotatef(-180.0, 1.0, 0.0, 0.0);
				glTranslatef(i * 2.0, endT, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(1.0, 1.0, 1.0);
				glutSolidCube(2);
				glPopMatrix();
			}
			if (clearmiro[i][j] == 0) {
				glPushMatrix();
				glRotatef(-180.0, 1.0, 0.0, 0.0);
				if (j < ENDING_W / 2) {
					glTranslatef(i * 2.0, 40.0, j * 2.0 + endT1 * 2 - 80);
				}
				else {
					glTranslatef(i * 2.0, 40.0, j * 2.0 - endT1 * 2 + 80);
				}
				glScalef(1, 1, 1);
				glColor3f(0.0, 0.0, 0.0);
				glutSolidCube(2);
				glPopMatrix();
			}
		}
	}
	glEnable(GL_LIGHTING);
}

void start_cube() {
	glDisable(GL_LIGHTING);
	glRotatef(180, 0, 1, 0);
	glScalef(0.5, 0.5, 0.5);
	for (int i = 0; i < ENDING_H; i++) {
		for (int j = 0; j < ENDING_W; j++) {
			if (startmiro[i][j] == 3) {
				glPushMatrix();
				glRotatef(-180.0, 1.0, 0.0, 0.0);
				glTranslatef(i * (2.0 - startT * 1.5 + 15), 40.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(1.0, 1.0, 1.0);
				glutSolidCube(2);
				glPopMatrix();
			}
			if (startmiro[i][j] == 0) {
				glPushMatrix();
				glRotatef(-180.0, 1.0, 0.0, 0.0);
				glTranslatef(i * (2.0 - startT + 10), 40.0, j * 2.0);
				glScalef(1, 1, 1);
				glColor3f(0.0, 0.0, 0.0);
				glutSolidCube(2);
				glPopMatrix();
			}
		}
	}
	glEnable(GL_LIGHTING);
}

void collision() {
	int t = 2.98;
	for (int i = 0; i < MAZE_H; i++) {
		for (int j = 0; j < MAZE_W; j++) {
			if (makemiro[i][j] == 1 && g_playerPos[0] > i * 2.0 - t && g_playerPos[0] < i * 2.0 + t && g_playerPos[2] > j * 2.0 - t && g_playerPos[2] < j * 2.0 + t) {
				g_viewAngle = 0;
				g_elevationAngle = 0.0;
				g_playerPos[0] = 3.0;
				g_playerPos[1] = 3.0;
				g_playerPos[2] = 6.0;
				g_lookAt[0] = 3.0;
				g_lookAt[1] = 4.0;
				g_lookAt[2] = 3.0;
				rad = 0;
				col = 1;
			}
			if (makemiro[i][j] == 2 && g_playerPos[0] > i * 2.0 - t && g_playerPos[0] < i * 2.0 + t && g_playerPos[2] > j * 2.0 - t && g_playerPos[2] < j * 2.0 + t) {
				g_playerPos[0] = 4;
				g_playerPos[2] = 4;
				g_viewAngle = 0;
				gamestate = 2;
				init();
				glutPostRedisplay();
				glutTimerFunc(300, AniTimer, 0);
			}
		}
	}
}

void col_display() {

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glDisable(GL_LIGHTING);

	glPushMatrix();

	glColor3f(1, 1, 1);
	string Title, t1, t2, t3, t4, t5;
	Title = "Collision!!";
	t1 = "Press to Enter Restart Game";
	t2 = "Press ESC to Game Home";
	int w = 150;
	int h = 200;
	if (Tt % 7 != 0) {
		drawText(Title.data(), Title.size(), w + 75, 0 + h, 1);
	}

	drawText(t1.data(), t1.size(), w, 50 + h, 5);
	drawText(t2.data(), t2.size(), w, 100 + h, 5);

	glColor3f(0, 0, 0);
	glBegin(GL_POLYGON);
	glVertex2f(75, 125);
	glVertex2f(75, 375);
	glVertex2f(450, 375);
	glVertex2f(450, 125);
	glEnd();

	glPopMatrix();
}

void update_camera() {

	float rad = float(3.14159 * g_viewAngle / 180.0f);

	g_lookAt[0] = float(g_playerPos[0] + cos(rad));
	g_lookAt[2] = float(g_playerPos[2] + sin(rad));

	rad = float(3.13149 * g_elevationAngle / 180.0f);

	g_lookAt[1] = float(g_playerPos[1] + 100 * sin(rad));

	glLoadIdentity();

	gluLookAt(g_playerPos[0] + Tpp, g_playerPos[1], g_playerPos[2],
		g_lookAt[0], g_lookAt[1], g_lookAt[2],
		0.0, 1.0, 0.0);
}

void main_reshape(int width, int height)
{
	glViewport(0, 0, width, height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, width, height, 0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	sub_width = (width - GAP * 3) / 3;
	sub_height = (height - GAP * 3) / 2;

	glutSetWindow(screen);
	glutPositionWindow(GAP + sub_width * 2 + GAP, GAP);
	glutReshapeWindow(sub_width, sub_height);

	glutSetWindow(world);
	glutPositionWindow(GAP + sub_width * 2 + GAP, GAP + sub_height + GAP);
	glutReshapeWindow(sub_width, sub_height);

	glutSetWindow(command);
	glutPositionWindow(GAP, GAP);
	glutReshapeWindow(sub_width * 2, sub_height * 2 + GAP);


}

void main_display()
{

	glClearColor(0.8, 0.8, 0.8, 0.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glColor3ub(0, 0, 0);
	string t1, t2, t3;
	t1 = "Game";
	t2 = "Player";
	t3 = "Help";
	drawText(t1.data(), t1.size(), GAP, GAP - 5, 3);
	drawText(t2.data(), t2.size(), GAP * 2 + sub_width * 2, GAP - 5, 3);
	drawText(t3.data(), t3.size(), GAP * 2 + sub_width * 2, GAP * 2 - 5 + sub_height, 3);


	glutSwapBuffers();
}

void world_reshape(int width, int height)
{
	glViewport(0, 0, width, height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 0 + width, height, 0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glClearColor(0.0, 0.0, 0.0, 0.0);
}

void world_display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glDisable(GL_LIGHTING);
	glColor3f(1, 1, 1);
	string Title, t1, t2, t3, t4, t5, t6;
	Title = "Game Start : Space Bar";
	t1 = "Move : W A S D";
	t2 = "Light Range : Page UP & Down";
	t3 = "View Point move : Mouse Drag";
	t4 = "or";
	t5 = "View Point move : <- ->";
	t6 = "FPP : F TPP : T";
	int h = 30;
	drawText(Title.data(), Title.size(), 5, 0 + h, 5);
	drawText(t6.data(), t6.size(), 5, 40 + h, 5);
	drawText(t1.data(), t1.size(), 5, 80 + h, 5);
	drawText(t2.data(), t2.size(), 5, 120 + h, 5);
	drawText(t3.data(), t3.size(), 5, 160 + h, 5);
	drawText(t4.data(), t4.size(), 118, 180 + h, 5);
	drawText(t5.data(), t5.size(), 5, 200 + h, 5);

	glutSwapBuffers();
}

void screen_reshape(int width, int height) {
	glViewport(0, 0, width, height);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(100.0, 1, 1, 100.0);

	glTranslatef(0.0, 0.5, -6.0);
	glRotatef(90, 0, 1, 0);

	glEnable(GL_DEPTH_TEST);
	glClearColor(0.0, 0.8, 0.8, 0.0);

}

void screen_display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glRotatef(-g_viewAngle, 0.0, 1.0, 0.0);

	make_cube_man();

	glutSwapBuffers();
}

void command_reshape(int width, int height) {
	glViewport(0, 0, width, height);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	if (col == 0) {
		if (gamestate == 1) {
			gluPerspective(100.0, 1, 1, 20.0);
		}
		else {
			gluPerspective(100.0, 1, 1, 100.0);
		}
		glClearColor(0.3, 0.3, 0.5, 0.0);
	}
	if (col == 1) {
		gluOrtho2D(0, 0 + width, height, 0);
		glClearColor(0.3, 0.3, 0.3, 0.0);
	}
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void material_display() {
	if (col == 0) {
		collision();
		update_camera();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glEnable(GL_LIGHTING);
		LightScene();

		glPushMatrix();

		glTranslatef(g_playerPos[0], 1.0, g_playerPos[2]);
		glRotatef(-g_viewAngle, 0.0, 1.0, 0.0);
		glScalef(0.2, 0.2, 0.2);
		glDisable(GL_LIGHTING);
		make_cube_man();
		glEnable(GL_LIGHTING);

		glPopMatrix();
		if (gamestate == 1) {
			plane();
			glEnable(GL_CULL_FACE);
			glCullFace(GL_BACK);
			multi_cube();
		}
		glPushMatrix();
		if (gamestate == 0) {
			glRotatef(90, 0, 0, 1);
			glTranslatef(20, -20, -36);
			start_cube();
		}
		if (gamestate == 2) {
			glRotatef(90, 0, 0, 1);
			glTranslatef(20, -20, -36);
			ending_cube();
		}
		glPopMatrix();
	}
	if (col == 1) {
		col_display();
	}

	glutSwapBuffers();

}

void redisplay_all()
{
	glutSetWindow(command);
	command_reshape(sub_width * 2, sub_height * 2);
	glutPostRedisplay();

	glutSetWindow(world);
	world_reshape(sub_width, sub_height);
	glutPostRedisplay();

	glutSetWindow(screen);
	screen_reshape(sub_width, sub_height);
	glutPostRedisplay();
}

void myGlutMotion(int x, int y) {
	if (gamestate == 1 && col == 0) {
		g_viewAngle += (float)(x - last_x);

		last_x = x;
		last_y = y;
		rad = float(3.14159 * g_viewAngle / 180.0f);
		redisplay_all();
	}
}

void myGlutMouse(int button, int button_state, int x, int y) {
	if (gamestate == 1 && col == 0) {
		if (button == GLUT_LEFT_BUTTON && button_state == GLUT_DOWN) {
			last_x = x;
			last_y = y;
		}
		redisplay_all();
	}
}

void keyboard(unsigned char key, int x, int y) {
	int number = -1;
	switch (key)
	{
	case 13:
		if (gamestate == 1) {
			if (col == 0) {
				col = 1;
				glutPostRedisplay();
				break;
			}
			if (col == 1) {
				col = 0;
				glutPostRedisplay();
				break;
			}
		}
		break;
	case 27:
		if (gamestate == 1) {
			if (col == 1) {
				col = 0;
				gamestate = 0;
				init();
				glutPostRedisplay();
				glutTimerFunc(300, AniTimer, 0);
				break;
			}
		}
		break;
	case 32:
		if (gamestate == 2) {
			gamestate = 0;
			init();
			glutPostRedisplay();
			glutTimerFunc(300, AniTimer, 0);
			break;
		}
		if (gamestate == 0) {
			gamestate = 1;
			init();
			Tpp = 0;
			g_viewAngle = 0;
			g_playerPos[0] = 3.0;
			g_playerPos[1] = 3.0;
			g_playerPos[2] = 6.0;
			g_lookAt[0] = 3.0;
			g_lookAt[1] = 4.0;
			g_lookAt[2] = 3.0;
			rad = 0;
			break;
		}
		/*if (gamestate == 1) {
			gamestate = 2;
			Tpp = -5;
			g_viewAngle = 0;
			break;
		}*/
		glutPostRedisplay();
		break;
	default:   break;
	}
	move_camera(number, key);
	redisplay_all();
}

void move_camera(int specialKEY, char normalKEY)
{
	if (gamestate == 1 && col == 0) {
		switch (normalKEY)
		{
		case 'W':
		case 'w': g_playerPos[2] += sin(rad) * DEFAULT_SPEED;
			g_playerPos[0] += cos(rad) * DEFAULT_SPEED;
			run_ani();
			break;

		case 'S':
		case 's': g_playerPos[2] -= sin(rad) * DEFAULT_SPEED;
			g_playerPos[0] -= cos(rad) * DEFAULT_SPEED;
			run_ani();
			break;

		case 'A':
		case 'a': g_playerPos[2] -= sin(rad + (90 * 3.14159 / 180.0f)) * DEFAULT_SPEED;
			g_playerPos[0] -= cos(rad + (90 * 3.14159 / 180.0f)) * DEFAULT_SPEED;
			break;

		case 'D':
		case 'd': g_playerPos[2] += sin(rad + (90 * 3.14159 / 180.0f)) * DEFAULT_SPEED;
			g_playerPos[0] += cos(rad + (90 * 3.14159 / 180.0f)) * DEFAULT_SPEED;
			break;
		case 'F':
		case 'f':
			if (gamestate == 1) {
				if (g_elevationAngle >= 0) {
					break;
				}
				g_elevationAngle += 2.0;
				g_playerPos[1] -= 3;
			}
			break;
		case 'T':
		case 't':
			if (gamestate == 1) {
				if (g_elevationAngle <= -2) {
					break;
				}
				g_elevationAngle -= 2.0;
				g_playerPos[1] += 3;
			}
			break;

		}
		switch (specialKEY)
		{
		case GLUT_KEY_LEFT:

			g_viewAngle -= 2.0;

			rad = float(3.14159 * g_viewAngle / 180.0f);
			break;

		case GLUT_KEY_RIGHT:

			g_viewAngle += 2.0;

			rad = float(3.14159 * g_viewAngle / 180.0f);
			break;

		case GLUT_KEY_PAGE_UP:
			if (spotAngle >= 40) {
				break;
			}
			else {
				spotAngle += 1;
			}
			break;

		case GLUT_KEY_PAGE_DOWN:
			if (spotAngle <= 10) {
				break;
			}
			else {
				spotAngle -= 1;
			}
			break;

		default: break;
		}
		redisplay_all();
	}
}

void special(int key, int x, int y)
{
	char letter = ' ';

	move_camera(key, letter);
	redisplay_all();
}

void Timer(int value) {
	if (run > 0 && run <= 20) {
		if (run == 0) {
			return;
		}
		else run -= 2;
	}
	if (run < 0 && run >= -20) {
		if (run == 0) {
			return;
		}
		else run += 2;
	}
	Tt++;
	glutPostRedisplay();
	glutTimerFunc(100, Timer, 1);
}

void AniTimer(int value) {

	if (gamestate == 0) {
		if (startT >= 10) {
			return;
		}
		else {
			startT += 1;
		}
	}
	if (gamestate == 2) {
		if (endT >= 40 || endT1 >= 40) {
			return;
		}
		else {
			endT += 2;
			endT1 += 2;
		}
	}
	glutPostRedisplay();
	glutTimerFunc(300, AniTimer, 0);
}

void main(int argc, char** argv) {

	glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE);
	glutInitWindowSize((500 + GAP * 3) * 3 / 2, 500 + GAP * 3);
	glutInitWindowPosition(100, 100);
	glutInit(&argc, argv);

	window = glutCreateWindow("Maze Escape");
	glutReshapeFunc(main_reshape);
	glutDisplayFunc(main_display);
	glutIdleFunc(redisplay_all);
	init();

	world = glutCreateSubWindow(window, GAP, GAP, 250, 250);
	glutReshapeFunc(world_reshape);
	glutDisplayFunc(world_display);


	screen = glutCreateSubWindow(window, GAP + 250 + GAP, GAP, 250, 250);
	glutReshapeFunc(screen_reshape);
	glutDisplayFunc(screen_display);
	glutTimerFunc(100, Timer, 1);


	command = glutCreateSubWindow(window, GAP + 250 + GAP, GAP + 250 + GAP, 250, 250);

	glutReshapeFunc(command_reshape);
	glutDisplayFunc(material_display);
	glutMouseFunc(myGlutMouse);
	glutMotionFunc(myGlutMotion);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(special);
	init();
	glutTimerFunc(300, AniTimer, 0);

	glutMainLoop();
}

