//objek 2d gedung rektorat unesa

#include <stdlib.h>
#include <GL/glut.h>
#include <GL/freeglut_ext.h>
#include <math.h>

// Window and proyeksi
static int g_windowWidth = 700;
static int g_windowHeight = 400;
static float g_worldHeight = 400.0f;
static float g_worldWidth = 700.0f;  
static float g_zoom = 1.0f;           
static float g_panX = 0.0f;           
static float g_panY = 0.0f;           

static void applyOrtho() {
	float halfH = (g_worldHeight * 0.5f) / g_zoom;
	float halfW = (g_worldWidth * 0.5f) / g_zoom;
	gluOrtho2D(-halfW + g_panX, halfW + g_panX, -halfH + g_panY, halfH + g_panY);
}

void reshape(int width, int height) {
	g_windowWidth = (width > 0) ? width : 1;
	g_windowHeight = (height > 0) ? height : 1;

	float aspect = (float)g_windowWidth / (float)g_windowHeight;
	g_worldHeight = 400.0f; 
	g_worldWidth = g_worldHeight * aspect;

	glViewport(0, 0, g_windowWidth, g_windowHeight);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	applyOrtho();
	glMatrixMode(GL_MODELVIEW);
}
// fungsi dasar gambar 2d
void DrawQuad() {
	glBegin(GL_QUADS);
	glVertex2f(-72., -170.);
	glVertex2f(72., -170.0);
	glVertex2f(72.0, 50.0);
	glVertex2f(-72., 50.);
	glEnd();
}

void drawStrokeTextCenteredX(float y, const char* text, float targetHeight) {
	float baseHeight = glutStrokeHeight(GLUT_STROKE_ROMAN);
	if (baseHeight <= 0.f) baseHeight = 119.f;
	float scale = targetHeight / baseHeight;
	float baseWidth = glutStrokeLengthf(GLUT_STROKE_ROMAN, (const unsigned char*)text);
	float scaledWidth = baseWidth * scale;
	float x = -0.5f * scaledWidth;

	glPushMatrix();
	glTranslatef(x, y, 0.f);
	glScalef(scale, scale, 1.f);
	for (const char* p = text; *p != '\0'; ++p) {
		glutStrokeCharacter(GLUT_STROKE_ROMAN, *p);
	}
	glPopMatrix();
}

// likaran dan awan
void DrawCircle(float radius) {
	const int segments = 36;
	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.f, 0.f);
	for (int i = 0; i <= segments; ++i) {
		float theta = (3.1415926f * 2.f) * (float)i / (float)segments;
		float x = radius * cosf(theta);
		float y = radius * sinf(theta);
		glVertex2f(x, y);
	}
	glEnd();
}

// transformasi scalling
void DrawCloud(float scale) {
	glPushMatrix();
	glScalef(scale, scale, 1.f);

	glPushMatrix(); glTranslatef(-30.f, 0.f, 0.f); DrawCircle(18.f); glPopMatrix();
	glPushMatrix(); glTranslatef(-12.f, 10.f, 0.f); DrawCircle(22.f); glPopMatrix();
	glPushMatrix(); glTranslatef(10.f, 6.f, 0.f); DrawCircle(20.f); glPopMatrix();
	glPushMatrix(); glTranslatef(28.f, 0.f, 0.f); DrawCircle(16.f); glPopMatrix();
	
	glPushMatrix(); glTranslatef(-12.f, -6.f, 0.f); DrawCircle(14.f); glPopMatrix();
	glPushMatrix(); glTranslatef(10.f, -6.f, 0.f); DrawCircle(14.f); glPopMatrix();
	glPopMatrix();
}

// Simple V-shaped bird
void DrawBird(float scale) {
	glPushMatrix();
	glScalef(scale, scale, 1.f);
	glBegin(GL_LINE_STRIP);
	glVertex2f(-8.f, 0.f);
	glVertex2f(0.f, 6.f);
	glVertex2f(8.f, 0.f);
	glEnd();
	glPopMatrix();
}

void drawatap() {
	glBegin(GL_QUADS);
	glColor3f(0.65, 0.16, 0.16);
	glVertex2f(0., 0.);
	glVertex2f(100., 0.);
	glVertex2f(100., 35.);
	glVertex2f(0., 35.);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex2f(0., 35.);
	glVertex2f(50., 42.);
	glVertex2f(100., 35.);
	glEnd();
}

void tangga() {
	glBegin(GL_TRIANGLES);
	glVertex2f(144., -170.);
	glVertex2f(144., -200.);
	glVertex2f(800., -200.);

	glVertex2f(-144., -170.);
	glVertex2f(-144., -200.);
	glVertex2f(-800., -200.);
	glEnd();
}
void drawatapsamping() {

	glBegin(GL_TRIANGLES);
	glColor3f(0.65, 0.16, 0.16);
	glVertex2f(-72., 0.);
	glVertex2f(72., 0.);
	glVertex2f(0., 10.);
	glEnd();
}
void render() {
	glClearColor(0.8, 0.9, 1., 1.); 
	glClear(GL_COLOR_BUFFER_BIT);

	//(garis lengkung sederhana)
	glColor3f(1.f, 1.f, 1.f);
	glPushMatrix(); glTranslatef(-220.f, 160.f, 0.f); DrawCloud(1.3f); glPopMatrix();
	glPushMatrix(); glTranslatef(-40.f, 180.f, 0.f); DrawCloud(1.5f); glPopMatrix();
	glPushMatrix(); glTranslatef(140.f, 170.f, 0.f); DrawCloud(1.3f); glPopMatrix();
	glPushMatrix(); glTranslatef(260.f, 185.f, 0.f); DrawCloud(1.2f); glPopMatrix();


	glColor3f(0.1f, 0.1f, 0.1f);
	glPushMatrix(); glTranslatef(-160.f, 135.f, 0.f); DrawBird(1.0f); glPopMatrix();
	glPushMatrix(); glTranslatef(-130.f, 150.f, 0.f); DrawBird(0.9f); glPopMatrix();
	glPushMatrix(); glTranslatef(60.f, 165.f, 0.f); DrawBird(1.1f); glPopMatrix();
	glPushMatrix(); glTranslatef(200.f, 155.f, 0.f); DrawBird(1.0f); glPopMatrix();


	glPushMatrix();
	glTranslatef(0.f, 20.f, 0.f);
	//ATAP GEDUNG TENGAH
	glPushMatrix();
	glTranslatef(-50, 40, 0);
	drawatap();
	glPopMatrix();

	//GEDUNG KANAN  2
	//ATAP (penerapan  rotasi)
	glPushMatrix();
	glTranslatef(225., -45., 0);
	glRotatef(5., 0., 0., 1.);
	glScalef(1.3, 1., 1.);
	drawatapsamping();
	glPopMatrix();

	//KOTAK SAMPING KANAN 1
	glPushMatrix();
	glColor3f(0.8, 0.8, 0.8);
	glTranslatef(238., -100., 0);
	glScalef(1.3, 1., 1.);
	DrawQuad();
	glPopMatrix();

	// JENDELA PADA GEDUNG SAMPING KANAN (grid kaca)
	glPushMatrix();
	glTranslatef(238., -100., 0);
	glScalef(1.3, 1., 1.);
	glRotatef(5., 0., 0., 1.);
	glColor3f(0.1, 0.5, 1.);
	{
		// Grid 3 kolom x 4 baris di dalam area [-72..72] x [-170..50]
		const float colCenters[3] = { -48.f, 0.f, 48.f };
		const float rowCenters[4] = { -130.f, -70.f, -10.f, 50.f };
		for (int r = 0; r < 4; ++r) {
			for (int c = 0; c < 3; ++c) {
				glPushMatrix();
				glColor3f(0.1, 0.5, 1.);
				glTranslatef(colCenters[c], rowCenters[r], 0.f);
				glScalef(0.16f, 0.12f, 1.f);
				DrawQuad();
				glPopMatrix();
			}
		}
	}
	glPopMatrix();

	//KOTAK KACA TENGAH
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(238., -100., 0);
	glRotatef(5., 0., 0., 1.);
	glScalef(0.7, 0.5, 1.);
	DrawQuad();
	glPopMatrix();

	//KOTAK PINTU
	glPushMatrix();
	glColor3f(0.2, 0.2, 0.2);
	glTranslatef(240., -170., 0);
	glRotatef(5., 0., 0., 1.);
	glScalef(0.2, 0.5, 1.);
	DrawQuad();
	glPopMatrix();

	//BAYANG BAYANG
	glPushMatrix();
	glColor3f(0.7, 0.7, 0.7);
	glTranslatef(229., -90., 0.);
	glRotatef(4., 0., 0., 1.);
	glScalef(1.3, 0.03, 1);
	DrawQuad();
	glPopMatrix();

	//TIANG (diperpanjang hingga menyentuh area hitam bawah)
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(165., -110., 0);
	glRotatef(5., 0., 0., 1.);
	glScalef(0.1, 0.65, 1.);
	DrawQuad();
	glTranslatef(400., 0., 0);
	DrawQuad();
	glTranslatef(600., 0., 0);
	DrawQuad();
	glPopMatrix();

	//GARIS LURUS
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(229., -85., 0.);
	glRotatef(5., 0., 0., 1.);
	glScalef(1.3, 0.03, 1);
	DrawQuad();

	//KACA MIRING
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(0., 1050., 0.);
	glScalef(1., 6., 1);
	DrawQuad();

	//GARIS LURUS ATAS
	glColor3f(1., 1., 1.);
	glScalef(1., -0.2, 1);
	glTranslatef(0., -120., 0.);
	DrawQuad();
	glPopMatrix();

	//PENYANGGA
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(240., -125., 0.);
	glRotatef(5., 0., 0., 1.);
	glScalef(0.4, 0.05, 1);
	DrawQuad();
	glPopMatrix();

	//GEDUNG KIRI
	//ATAP
	glPushMatrix();
	glTranslatef(-225., -45., 0);
	glRotatef(-5., 0., 0., 1.);
	glScalef(1.3, 1., 1.);
	drawatapsamping();
	glPopMatrix();

	//KOTAK SAMPING KANAN
	glPushMatrix();
	glColor3f(0.8, 0.8, 0.8);
	glTranslatef(-238., -100., 0);
	glScalef(1.3, 1., 1.);
	DrawQuad();
	glPopMatrix();

	// JENDELA PADA GEDUNG SAMPING KIRI (grid kaca)
	glPushMatrix();
	glTranslatef(-238., -100., 0);
	glScalef(1.3, 1., 1.);
	glRotatef(-5., 0., 0., 1.);
	glColor3f(0.1, 0.5, 1.);
	{
		// Grid 3 kolom x 4 baris di dalam area [-72..72] x [-170..50]
		const float colCentersL[3] = { -48.f, 0.f, 48.f };
		const float rowCentersL[4] = { -130.f, -70.f, -10.f, 50.f };
		for (int r = 0; r < 4; ++r) {
			for (int c = 0; c < 3; ++c) {
				glPushMatrix();
				glColor3f(0.1, 0.5, 1.);
				glTranslatef(colCentersL[c], rowCentersL[r], 0.f);
				glScalef(0.16f, 0.12f, 1.f);
				DrawQuad();
				glPopMatrix();
			}
		}
	}
	glPopMatrix();

	//KOTAK KACA TENGAH
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(-238., -100., 0);
	glRotatef(-5., 0., 0., 1.);
	glScalef(0.7, 0.5, 1.);
	DrawQuad();
	glPopMatrix();

	//KOTAK PINTU
	glPushMatrix();
	glColor3f(0.2, 0.2, 0.2);
	glTranslatef(-240., -170., 0);
	glRotatef(-5., 0., 0., 1.);
	glScalef(0.2, 0.5, 1.);
	DrawQuad();
	glPopMatrix();

	//BAYANG BAYANG
	glPushMatrix();
	glColor3f(0.7, 0.7, 0.7);
	glTranslatef(-229., -90., 0.);
	glRotatef(-4., 0., 0., 1.);
	glScalef(1.3, 0.03, 1);
	DrawQuad();
	glPopMatrix();

	//TIANG (diperpanjang hingga menyentuh area hitam bawah)
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(-165., -110., 0);
	glRotatef(-5., 0., 0., 1.);
	glScalef(0.1, 0.65, 1.);
	DrawQuad();
	glTranslatef(-400., 0., 0);
	DrawQuad();
	glTranslatef(-600., 0., 0);
	DrawQuad();
	glPopMatrix();

	//GARIS LURUS
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(-229., -85., 0.);
	glRotatef(-5., 0., 0., 1.);
	glScalef(1.3, 0.03, 1);
	DrawQuad();

	//KACA MIRING
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(0., 1050., 0.);
	glScalef(1., 6., 1);
	DrawQuad();

	//GARIS LURUS ATAS
	glColor3f(1., 1., 1.);
	glScalef(1., -0.2, 1);
	glTranslatef(0., -120., 0.);
	DrawQuad();
	glPopMatrix();

	//PENYANGGA
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(-240., -125., 0.);
	glRotatef(-5., 0., 0., 1.);
	glScalef(0.4, 0.05, 1);
	DrawQuad();
	glPopMatrix();

	//SAMPING-SAMPING
	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(0., -102., 0);
	glScalef(2., 0.4, 1.);
	DrawQuad();
	glPopMatrix();

	//GEDUNG TENGAH KOTAK
	glColor3f(1., 1., 1.);
	DrawQuad();

	//PENYANGGA ABU KANAN KIRI
	glPushMatrix();
	glColor3f(0.6, 0.6, 0.6);
	glTranslatef(0., -102., 0);
	glScalef(1., 0.4, 1.);
	DrawQuad();
	glPopMatrix();

	//KOTAK BELAKANG SENDIRI
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(0, 17, 0);
	glScalef(0.65, 1.06, 1.);
	DrawQuad();
	glPopMatrix();

	//KACA BESAR
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(0, -8, 0);
	glScalef(0.8, 0.95, 1.);
	DrawQuad();
	glPopMatrix();

	//KOTAK TENGAH PUTIH
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glTranslatef(0., -129., 0.);
	glScalef(0.8, 0.24, 1.);
	DrawQuad();
	glPopMatrix();

	//KOTAK PUTIH TENGAH
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glScalef(0.47, 1.11, 1);
	glTranslatef(0, 16, 0);
	DrawQuad();
	glPopMatrix();

	//KOTAK MERAH
	glPushMatrix();
	glColor3f(0.85, 0.16, 0.16);
	glScalef(0.47, 0.26, 1);
	glTranslatef(0., -485., 0.);
	DrawQuad();
	glPopMatrix();

	//KOTAK KACA PALING TANGAH GEDUNG TENGAH
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glTranslatef(0, 5, 0);
	glScalef(0.25, 1.03, 1.);
	DrawQuad();

	glColor3f(1., 1., 1.);
	glTranslatef(0., -15., 0.);
	glScalef(0.7, 0.005, 1.);
	DrawQuad();
	glTranslatef(0., -4000., 0.);
	DrawQuad();
	glTranslatef(0., -4100., 0.);
	DrawQuad();
	glTranslatef(0., -4000., 0.);
	DrawQuad();
	glPopMatrix();

	//KOTAK PUTIH TENGAH DIANTARA TIANG MERAH
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glScalef(0.25, 0.26, 1);
	glTranslatef(0., -485., 0.);
	DrawQuad();
	//PINTU
	glColor3f(0.4, 0.4, 0.4);
	glScalef(0.7, 0.5, 1);
	glTranslatef(0., -175., 0.);
	DrawQuad();
	glScalef(0.5, 1., 1);
	glTranslatef(525., 0., 0.);
	DrawQuad();
	glColor3f(0.2, 0.2, 0.2);
	glScalef(1., 1., 1);
	glTranslatef(525., 0., 0.);
	DrawQuad();
	glTranslatef(325., 0., 0.);
	DrawQuad();

	glColor3f(0.4, 0.4, 0.4);
	glTranslatef(-1900., 0., 0.);
	DrawQuad();
	glColor3f(0.2, 0.2, 0.2);
	glTranslatef(-525., 0., 0.);
	DrawQuad();
	glTranslatef(-325., 0., 0.);
	DrawQuad();

	//JENDELA ATAS
	glTranslatef(0., 380., 0.);
	glScalef(0.5, 1., 1);
	DrawQuad();
	glTranslatef(650., 0., 0.);
	DrawQuad();
	glTranslatef(4200., 0., 0.);
	DrawQuad();
	glTranslatef(650., 0., 0.);
	DrawQuad();
	glPopMatrix();

	//LOGO
	glPushMatrix();
	glColor3f(1., 1., 1.);
	glScalef(0.17, 0.2, 1);
	glTranslatef(0, 200, 0);
	DrawQuad();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0., 0., 0.8);
	glScalef(0.13, 0.17, 1);
	glTranslatef(0, 225, 0);
	DrawQuad();

	glColor3f(1., 0.8, 0.);
	glScalef(0.75, 0.7, 1);
	glTranslatef(0., 1., 0.);
	DrawQuad();
	glPopMatrix();

	//KACA-KACA BAGIAN KIRI
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glScalef(0.06, 0.08, 1);
	glTranslatef(-425., 0., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glPopMatrix();
	//KACA-KACA BAGIAN KANAN
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glScalef(0.06, 0.08, 1);
	glTranslatef(425., 0., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glPopMatrix();

	//KACA PALING KIRI MENTOK
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glScalef(0.04, 0.08, 1);
	glTranslatef(-1630., 300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glPopMatrix();
	//KACA PALING KANAN MENTOK
	glPushMatrix();
	glColor3f(0.1, 0.5, 1.);
	glScalef(0.04, 0.08, 1);
	glTranslatef(1630., 300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glTranslatef(0., -300., 0.);
	DrawQuad();
	glPopMatrix();

	//PENYANGGA ABU-ABU
	glPushMatrix();
	glColor3f(0.7, 0.7, 0.7);
	glTranslatef(0., -130., 0.);
	glScalef(2., 0.03, 1);
	DrawQuad();
	glColor3f(1., 1., 1.);
	glTranslatef(0., 1600., 0.);
	DrawQuad();
	glPopMatrix();

	//TANGGA DAN TULISAN UNIV
	glPushMatrix();
	glColor3f(0.1, 0.1, 0.1);
	glTranslatef(0., -235, 0);
	glScalef(2., 1.5, 1.);
	DrawQuad();

	//TULISAN
	glColor3f(1., 0.8, 0.);
	glTranslatef(0., -20, 0);
	glScalef(0.3, 1., 1.);
	DrawQuad();
	glColor3f(0.1, 0.1, 0.1);
	glTranslatef(0., -5., 0);
	glScalef(0.9, 1., 1.);
	DrawQuad();
	glPopMatrix();

	// TEKS PADA AREA BAWAH (stroke font skala tetap, terpusat, tebal)
	glPushMatrix();
	glColor3f(1., 0.8, 0.);
	glLineWidth(3.f);
	drawStrokeTextCenteredX(-180.f, "State University Of Surabaya", 22.f);
	glLineWidth(1.f);
	glPopMatrix();


	glPopMatrix(); // penutup translasi global

	glPushMatrix();
	glColor3f(0.1, 0.1, 0.1);
	tangga();
	glPopMatrix();

	glFlush();

}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(100, 100);
	glutInitWindowSize(700, 400);
	glutCreateWindow("Rektorat Unesa - Bagus Dwi Cahya Putra");
	// Start in fullscreen mode
	glutFullScreen();
	// Setup initial projection via reshape to ensure aspect-correct world
	reshape(700, 400);
	glutDisplayFunc(render);
	glutReshapeFunc(reshape);
	// Keyboard handlers for zoom/pan
	glutKeyboardFunc([](unsigned char key, int, int) {
		switch (key) {
		case '+': case '=': g_zoom = (g_zoom < 10.f) ? g_zoom * 1.1f : g_zoom; break;
		case '-': case '_': g_zoom = (g_zoom > 0.2f) ? g_zoom / 1.1f : g_zoom; break;
		case '0': g_zoom = 1.f; g_panX = 0.f; g_panY = 0.f; break;
		case 27: /* ESC */ glutReshapeWindow(700, 400); glutPositionWindow(100, 100); break;
		default: return;
		}
		glMatrixMode(GL_PROJECTION); glLoadIdentity(); applyOrtho(); glMatrixMode(GL_MODELVIEW);
		glutPostRedisplay();
		});
	glutSpecialFunc([](int key, int, int) {
		float step = (g_worldWidth * 0.02f) / g_zoom; // pan step scales with zoom
		switch (key) {
		case GLUT_KEY_LEFT: g_panX -= step; break;
		case GLUT_KEY_RIGHT: g_panX += step; break;
		case GLUT_KEY_UP: g_panY += step; break;
		case GLUT_KEY_DOWN: g_panY -= step; break;
		default: return;
		}
		glMatrixMode(GL_PROJECTION); glLoadIdentity(); applyOrtho(); glMatrixMode(GL_MODELVIEW);
		glutPostRedisplay();
		});
	glutMainLoop();
	return 0;
}