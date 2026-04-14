export module FileManager;

import <string>;
import <filesystem>;
import <regex>;
import <thread>;
import <fstream>;
import <iostream>;
import <SFML/Graphics.hpp>;
import "Canvas.h";

#include "tinyfiledialogs.h"

/**
 * @class FileManager
 * Klasa do obslugi zapisu canvasu do pliku.
 * 
 * Umozliwia zapisanie zawartosci canvasu do pliku graficznego z uzyciem dialogow systemowych.
 * Obsluguje zapisywanie asynchroniczne, sprawdzanie nazw plikow oraz zapisywanie przy zamknieciu aplikacji.
 */
export class FileManager {
public:
    /**
     * Konstruktor FileManager.
     * 
     * @param canvas - referencja do canvasu, ktorego zawartosc ma byc zapisywana.
     */
    FileManager(Canvas& canvas);

    /**
     * Pokazuje dialog "Zapisz jako" i zapisuje canvas do wybranego pliku.
     * 
     */
    void promptSaveAsDialog();
    /**
     * Pokzuje pytanie o zapis przy zamykaniu programu.
     * 
     * @return true jesli uzytkownik potwierdzil lub zrezygnowal z zapisu.
     */
    bool promptSaveOnExit();

    /**
     * Ustawia flage oznaczajaca zmiany.
     * 
     * @param changed - flaga oznaczajaca zmiany
     */
    void setUnsavedChanges(bool changed);

    /**
     * Sprawdza czy sa niezapisane zmiany.
     * 
     * @return true jesli sa niezapisane zmiany
     */
    bool hasUnsavedChanges() const;

private:
    /**
     * Referencja do canvasu.
     */
    Canvas& canvas_;
    /**
     * Flaga informujaca o niezapisanych zmianach.
     */
    bool unsavedChanges = true;

    /**
     * Zapisuje canvas do pliku w osobnym watku.
     * 
     * @param fullPath
     */
    void saveCanvasAsync(const std::filesystem::path& path);
    /**
     * Sprawdza poprawnosc nazwy pliku graficznego.
     * 
     * @param filename
     * @return 
     */
    static bool isValidImageFilename(const std::string& filename);
};

// ----------IMPLEMENTACJA----------
FileManager::FileManager(Canvas& canvas)
    : canvas_(canvas) {
    std::filesystem::create_directory("exports");
    //std::filesystem::create_directory("projects");
}

bool FileManager::isValidImageFilename(const std::string& filename) {
    std::regex pattern(R"(^[a-zA-Z0-9_\-\./:\\ ]+\.(png|jpg|jpeg)$)", std::regex::icase);
    return std::regex_match(filename, pattern);
}


void FileManager::saveCanvasAsync(const std::filesystem::path& path) {

    std::thread([=,&canvas=canvas_,this](){
    try {
        sf::RenderTexture texture;
        sf::Vector2u size = canvas.getSize();
        if (!texture.create(size.x, size.y)) {
            std::cerr << "Failed to create render texture\n";
            return;
        }
        texture.clear(sf::Color::White);
        canvas.draw(texture);
        texture.display();

        sf::Image image = texture.getTexture().copyToImage();
        if (image.saveToFile(path.string())) {
            std::cout << "Saved Image: " << path << "\n";
            this->unsavedChanges = false;
        }
        else {
            std::cerr << "Image saving error\n";
            tinyfd_messageBox(
                "Saving Error",
                "Failed to save image to file. Please chceck the file path and permissions.",
                "ok",
                "error",
                1
            );
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Exception during save: " << e.what() << "\n";
    }
    }).detach();
}

void FileManager::promptSaveAsDialog() {
    const char* filters[] = { "*.png", "*.jpg", "*.jpeg"};

    const char* rawPath = tinyfd_saveFileDialog(
        "Save as...",
        "image.png",
        3,
        filters,
        "Image files (*.png, *.jpg, *jpeg)"
    );

    if (!rawPath) return;

    std::filesystem::path path(rawPath);

    if (!path.parent_path().empty() && !std::filesystem::exists(path.parent_path())) {
        tinyfd_messageBox(
            "Invalid Path",
            "The folder you specified does not exist.",
            "ok",
            "error",
            1
        );
        return;
    }

    if (path.extension().empty()) {
        path += ".png";
    }

    if (path.parent_path().empty()) {
        path = std::filesystem::path("exports")/path;
    }


    if (!isValidImageFilename(path.string())) {
        std::cerr << "Invalid filename: " << path << "\n";
        tinyfd_messageBox(
            "Invalid Filename",
            "The file name is not valid. Alllowed extensions: .png, .jpg, .jpeg",
            "ok",
            "error",
            1
        );
        return;
    }

    if (std::filesystem::exists(path)) {
        int overwrite = tinyfd_messageBox(
        "File already exists",
        "This file already exists. Do you want to overwrite it?",
        "yesno",
        "warning",
        1
        );
        if (overwrite == 0) return;
    }

    saveCanvasAsync(path);
}

bool FileManager::promptSaveOnExit() {
    if (!unsavedChanges) return true;

    int result = tinyfd_messageBox(
        "Exit the application?",
        "You have unsaved changes. Do you want to save before exiting?",
        "yesnocancel", "question", 1
    );
    if (result == 0) {
        return false;
    }

    if (result == 1) {
        promptSaveAsDialog();
        if (hasUnsavedChanges()) {
            return false;
        }
    }

    return true;
}

void FileManager::setUnsavedChanges(bool changed){
    unsavedChanges = changed;
}

bool FileManager::hasUnsavedChanges() const {
    return unsavedChanges;
}
