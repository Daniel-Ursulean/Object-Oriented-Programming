#include "Canvas.h"
#include <iostream>

Canvas::Canvas(int width, int height)
{
	this->width = width;
	this->height = height;
	this->mat = new char* [height];
	for (int i = 0; i < height; i++)
		this->mat[i] = new char[width];
	this->Clear();
}

Canvas::~Canvas()
{
	for (int i = 0; i < this->height; i++)
		delete this->mat[i];
	delete mat;
}

void Canvas::DrawCircle(int xc, int yc, int ray, char ch)
{
	int x = 0, y = ray;
	int d = 3 - 2 * ray;
	this->mat[xc + x][yc + y]=ch;
	this->mat[xc - x][yc + y]=ch;
	this->mat[xc + x][yc - y]=ch;
	this->mat[xc - x][yc - y]=ch;
	this->mat[xc + y][yc + x]=ch;
	this->mat[xc - y][yc + x]=ch;
	this->mat[xc - y][yc - x]=ch;
	this->mat[xc + y][yc - x]=ch;
	while (y >= x) {

		if (d > 0) {
			y--;
			d = d + 4 * (x - y) + 10;
		}
		else
			d = d + 4 * x + 6;
		x++;
		this->mat[xc + x][yc + y] = ch;
		this->mat[xc - x][yc + y] = ch;
		this->mat[xc + x][yc - y] = ch;
		this->mat[xc - x][yc - y] = ch;
		this->mat[xc + y][yc + x] = ch;
		this->mat[xc - y][yc + x] = ch;
		this->mat[xc - y][yc - x] = ch;
		this->mat[xc + y][yc - x] = ch;
	}
}


void Canvas::DrawRect(int left, int top, int right, int bottom, char ch)
{
	this->DrawLine(top, left, top, right , ch);
	this->DrawLine(top, left, bottom, left , ch);
	this->DrawLine(bottom, left, bottom, right , ch);
	this->DrawLine(top, right, bottom, right , ch);
}

void Canvas::FillRect(int left, int top, int right, int bottom, char ch)
{
	for (int i = left; i < right + 1; i++)
		this->DrawLine(top, i, bottom, i, ch);
}

void Canvas::SetPoint(int x, int y, char ch)
{
	this->mat[x][y] = ch;
}

void Canvas::DrawLine(int x1, int y1, int x2, int y2, char ch)
{
	int aux;
	if (x1 > x2)
	{
		aux = x1, x1 = x2, x2 = aux;
	}
	if (y1 > y2)
	{
		aux = y1, y1 = y2, y2 = aux;
	}
	if (x1 == x2)
		for (int i = y1; i <= y2; i++)
			this->SetPoint(x1, i, ch);
	else
	{
		int dx, dy, x, y;
		dx = x2 - x1;
		dy = y2 - y1;
		int D = 2 * dy - dx;
		y = y1;
		for (x = x1; x <= x2; x++)
		{
			this->SetPoint(x, y, ch);
			if (D > 0)
			{
				y++;
				D += 2 * (dy - dx);
			}
			else
			{
				D += 2 * dy;
			}
		}
	}
}

void Canvas::Print()
{
	for (int i = 0; i < this->height; i++,printf("\n"))
		for (int j = 0; j < this->width; j++)
			printf("%c", this->mat[i][j]);
	return;
}

void Canvas::Clear()
{
	for (int i = 0; i < this->height; i++)
		for (int j = 0; j < this->width; j++)
		{
			if(i == 0 || i == this->height-1 || j == this->width-1 || j == 0)
				this->mat[i][j] = '0';
			else
				this->mat[i][j] = ' ';
		}
}
