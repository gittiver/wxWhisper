# wxWhisper
an wxWidgets based UI for Whisper.cpp

It should get a similar functionality to https://llama.app but in a cross platform way.

Would like to add wxWhisper.cpp to for speech to text with small models.

## Architecture

the wxWidgets app starts llama.cpp (and whisper.cpp) as subprocesses.
the app has a tray Icon
the settings dialog will combine a native dialog and a webview for the llama.cpp internal settings
wxHttpRequest will connect to llama.cpp rest api.


