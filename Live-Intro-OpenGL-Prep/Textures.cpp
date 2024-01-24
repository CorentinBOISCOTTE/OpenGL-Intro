#include "Textures.h"

PPM::PPM(std::string _path) : path(_path)
{
	LoadTexture();
}

void PPM::LoadTexture()
{
	FillVectors();

    type = lines[0];
    maxValue = std::atoi(lines[2].c_str());
}

void PPM::FillVectors()
{
    int i = 0;
    int j = 0;
    int k = 0;
    int l = 0;
    bool isEmpty;

    std::string lineCurrent;
    std::ifstream file(path);
   
    //file.read(str,)
    std::string line;

    GLubyte currentPixel;
    GLubyte currentPixel1;
    GLubyte currentPixel2;
    while (std::getline(file, line))
    {
        std::string value;
        std::istringstream ss(line);
        isEmpty = true;
        while (ss >> value)
        {
            isEmpty = false;
            if (value == "#" || value == "\n")
            {
                isEmpty = true;
                break;
            }
            lineCurrent.append(value);

            if (l == 1)
                width = std::atoi(value.c_str());
            else if (l == 2)
                height = std::atoi(value.c_str());

            if (j >= 2)
            {
                switch (k)
                {
                case 0:
                    currentPixel = std::atoi(value.c_str());
                    pixelData.push_back(currentPixel);
                    k = 1;
                    break;

                case 1:
                    currentPixel1 = std::atoi(value.c_str());
                    pixelData.push_back(currentPixel1);
                    k = 2;
                    break;

                case 2:
                    currentPixel2 = std::atoi(value.c_str());
                    pixelData.push_back(currentPixel2);
                    k = 0;
                    break;
                }
            }
            if (i == 3)
            {
                i = 0;
                j++;
            }
            i++;
            l++;
        }
        if (!isEmpty && j < 2)
            lines.push_back(lineCurrent);
        lineCurrent.clear();
    }
}

BMP::BMP(std::string _path) : path(_path)
{
    LoadBMP();
}

void BMP::LoadBMP()
{
    std::ifstream file(path);

 
   //width
    //height
    //

    int DWordSize;
    file.read(reinterpret_cast<char*>(&DWordSize), sizeof(DWordSize)); //4offset


    int pixel0R;
    file.read(reinterpret_cast<char*>(&pixel0R), sizeof(pixel0R)); //4offset
    std::cout << "DWordSize : " << DWordSize << std::endl;
}
