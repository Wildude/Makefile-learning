#include <iostream>
#include <fstream>
using namespace std;
const string filepath = "../Files/Data/";
const string event_path = "events.log";
const string window_path = "windows.log";
const string renderer_path = "renderer.log";
const string font_path = "fonts.log";
const string texture_path = "textures.log";
const string audio_path = "audio.log";
const string network_path = "network.log";
const string textbox_path = "textbox.log";
ofstream event_file(filepath + event_path);
ofstream window_file(filepath + window_path);
ofstream renderer_file(filepath + renderer_path);
ofstream font_file(filepath + font_path);
ofstream texture_file(filepath + texture_path);
ofstream audio_file(filepath + audio_path);
ofstream network_file(filepath + network_path);
ofstream textbox_file(filepath + textbox_path);