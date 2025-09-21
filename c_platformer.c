#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.1415926535
#define P2 PI/2
#define P3 3*PI/2
#define DR 0.0174533

float px,py, pax, pay;

typedef struct
{
	int w,a,d,s;
}ButtonKeys; ButtonKeys Keys;

void drawPlayer()
{ //här ritar vi ut spelaren som just nu bara är en 8 pixels fyrkant
	glColor3f(1,1,0);
	glPointSize(8);
	glBegin(GL_POINTS);
	glVertex2i(px,py);
	glEnd();
	
}

int mapX=24,mapY=8,mapS=64;
//det följande är en karta för en bana utmapppad med nummer, just nu är det bara färger men senare är det tänkt att bytas ut med sprites
int map[]=
{
	1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
};
//en karta över backgrunden som kan användas för att göra parralax scrolling m.m.
int bg[]=
{
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,2,2,2,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,2,0,2,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,2,2,2,2,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1
};
float camx = 0;
void drawMap2D(int map[], int background)
{
	int x,y,xo,yo;
	for(y=0;y<mapY;y++)
	{
		for(x=0;x<mapX;x++)
		{
			//Vi använder koordinaten på mapen för att veta vilka färger som ska användas
			if(map[y*mapX+x]==1){glColor4f(1,1,1,1);} 
			if(map[y*mapX+x]==2){glColor4f(0,0.7,1,1);}
			if(map[y*mapX+x]==0 && background == 1){glColor4f(0,0,0,1);}
			//ifall det här inte är en bakgrund hoppar vi över. annars sparas den senaste använda färgen och allt blir en färg
			if(map[y*mapX+x]==0 && background != 1){continue;}
			xo=x*mapS-camx; yo=y*mapS;
			glBegin(GL_QUADS);
			glVertex2i(xo+1,yo+1);
			glVertex2i(xo+1,yo+mapS-1);
			glVertex2i(xo+mapS-1,yo+mapS-1);
			glVertex2i(xo+mapS-1,yo+1);
			glEnd();
		}
	}
	
}float frame1, frame2, fps;
int grounded= 0;
void display()
{
	if (pay<0.2){pay+=0.0002*fps;}
	if (grounded == 1){pay=0;}
	//delta time
	frame2=glutGet(GLUT_ELAPSED_TIME); fps=(frame2-frame1); frame1 = glutGet(GLUT_ELAPSED_TIME);
	//här tar vi upp olika inputs
	if (Keys.a==1){if (pax >= -0.5){pax -=0.01*fps;} }
	if (Keys.d==1){if (pax <= 0.5){pax +=0.01*fps;} }
	if (Keys.s==1){pay= 0.5;}
	if (Keys.w==1 && grounded==1){pay= -0.1; }
	
	
	int xo=1;
	int yo=1;
	//definerar offsets på x ledden
	int ipx=(px+camx)/64, ipx_add_xo=(px+camx+xo)/64.0, ipx_sub_xo=(px+camx-xo)/64.0;
	//definerar offsets på y ledden
	int ipy=py/64, ipy_add_yo=(py+yo)/64.0, ipy_sub_yo=(py-yo)/64.0;
	// tittar ifall objektet rör något annat och vänder accelerationen i så fall
	if (pax!=0)
	{
		if(map[ipy * mapX	+ ipx_add_xo]== 1 || map[ipy *mapX	+ ipx_sub_xo]== 1 ){	pax *= -1; }
	}
	// tittar ifall spelaren har fastnat
	if(map[ipy * mapX	+ ipx_add_xo]== 0 && map[ipy *mapX	+ ipx_sub_xo]== 1 ){	px += 1; }
	if(map[ipy * mapX	+ ipx_add_xo]== 1 && map[ipy *mapX	+ ipx_sub_xo]== 0 ){	px -= 1; }
	//checkar ifall något finns under spelaren när den faller
	if (pay>0)
	{
		if(map[ipy_add_yo*mapX	+ ipx]== 0){	py+=pay; grounded = 0;}
	}
	//tittar ifall det finns något över spelaren när den hoppar
	if (pay<=0)
	{
		if(map[ipy_sub_yo*mapX	+ ipx]== 0){	py+=pay; grounded = 0;}
		
	}
	//tittar ifall spelaren rör mark 
	if (pay>=0)
	{
		if(map[ipy_add_yo*mapX	+ ipx]== 1){	grounded= 1;}
		
	}

	//accelerering
	if (pax < 0){pax +=0.002*fps;} 
	if (pax > 0){pax -=0.002*fps;}
	if (pax >= -0.002 && pax <= 0.002){pax=0;	}
	if (pax!= 0) {px += pax*fps;}
	//kamera rörelser
	if (px<= 100 && pax < 0) {camx += pax*fps; px=100; }
	if (px>= 500 && pax > 0) {camx += pax*fps; px=500; }
	if (py>512) {py-= 512;}
	glutPostRedisplay();
	
 glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 drawMap2D(bg, 1);
 drawMap2D(map, 0);
 drawPlayer();
 glutSwapBuffers();
}

void ButtonDown(unsigned char key, int x, int y)
{
	if (key=='a'){Keys.a=1;	}
	if (key=='d'){Keys.d=1;	}
	if (key=='w'){Keys.w=1;	}
	if (key=='s'){Keys.s=1;	}
	glutPostRedisplay();
}

void ButtonUp(unsigned char key, int x, int y)
{
	if (key=='a'){Keys.a=0;	}
	if (key=='d'){Keys.d=0;	}
	if (key=='w'){Keys.w=0;	}
	if (key=='s'){Keys.s=0;	}
	glutPostRedisplay();
}
void resize(int w, int h)
{
	glutReshapeWindow(1024,512);
}
void init()
{
	glClearColor(0.3,0.3,0.3,0);
	gluOrtho2D(0,1024,512,0);
	px=256;py=256;pax=0; pay=0;
}
int main(int argc, char** argv)
{ 
 glutInit(&argc, argv);
 glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
 glutInitWindowSize(1024,512);
 glutInitWindowPosition(200,200);
 glutCreateWindow("merio");
 init();
 glutDisplayFunc(display);
 glutReshapeFunc(resize);
 glutKeyboardUpFunc(ButtonUp);
 glutKeyboardFunc(ButtonDown);
 glutMainLoop();
}
