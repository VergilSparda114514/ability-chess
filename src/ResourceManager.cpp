#include "ResourceManager.h"
#include "raylib.h"
#include <filesystem>
#include <iostream>

#define NANOSVG_IMPLEMENTATION
#include <nanosvg.h>

#define NANOSVGRAST_IMPLEMENTATION
#include <nanosvgrast.h>

static Image LoadImageSVG(const char *fileName, int width, int height)
{
    Image image = { 0 };

    if ((strcmp(GetFileExtension(fileName), ".svg") == 0) ||
        (strcmp(GetFileExtension(fileName), ".SVG") == 0))
    {
        int dataSize = 0;
        unsigned char *fileData = NULL;

        fileData = LoadFileData(fileName, &dataSize);

        // Make sure the file data contains an EOL character: '\0'
        if ((dataSize > 0) && (fileData[dataSize - 1] != '\0'))
        {
            fileData = reinterpret_cast<unsigned char*>(RL_REALLOC(fileData, dataSize + 1));
            fileData[dataSize] = '\0';
            dataSize += 1;
        }

        // Parse SVG data, nanosvg will skip XML declarations, comments and DOCTYPE for us
        struct NSVGimage *svgImage = NULL;
        if (fileData != NULL) svgImage = nsvgParse((char *)fileData, "px", 96.0f);

        // Validate parsed data as valid SVG image (non-SVG data results in zero width/height)
        if ((svgImage != NULL) && 
            (svgImage->width > 0) && 
            (svgImage->height > 0))
        {
            // NOTE: If required width or height is 0, using default SVG internal value
            if (width == 0) width = svgImage->width;
            if (height == 0) height = svgImage->height;
            
            unsigned char *imgData = reinterpret_cast<unsigned char*>(RL_MALLOC(width*height*4));

            // Calculate scales for both the width and the height
            float scaleWidth = width/svgImage->width;
            float scaleHeight = height/svgImage->height;

            // Set the largest of the 2 scales to be the scale to use
            float scale = (scaleHeight > scaleWidth)? scaleWidth : scaleHeight;

            int offsetX = 0;
            int offsetY = 0;

            if (scaleHeight > scaleWidth) offsetY = (height - svgImage->height*scale)/2;
            else offsetX = (width - svgImage->width*scale)/2;

            // Rasterize
            struct NSVGrasterizer *rast = nsvgCreateRasterizer();
            nsvgRasterize(rast, svgImage, offsetX, offsetY, scale, imgData, width, height, width*4);

            // Populate image struct with all data
            image.data = imgData;
            image.width = width;
            image.height = height;
            image.mipmaps = 1;
            image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

            nsvgDeleteRasterizer(rast);
        }

        if (svgImage != NULL) nsvgDelete(svgImage);
        UnloadFileData(fileData);
    }

    return image;
}

void ResourceManager::LoadAll(const std::filesystem::path& root)
{
    for (const std::filesystem::directory_entry& entry : std::filesystem::recursive_directory_iterator(root))
    {
        if (entry.is_regular_file())
        {
            std::filesystem::path path = entry.path();

            if (path.extension() == ".svg")
            {
                Image img = LoadImageSVG(path.string().c_str(), 135, 135);
                
                path.replace_extension();
                m_Textures[path.filename().string()] = LoadTextureFromImage(img);
            }
        }
    }
}