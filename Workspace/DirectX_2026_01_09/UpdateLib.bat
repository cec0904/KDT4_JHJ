@echo off
echo [Shader 폴더 전체 복사 중...]
xcopy /E /I /Y .\Shader .\Bin\Shader
echo [복사 완료]

@echo off
echo [Engine 라이브러리 복사 중...]
xcopy /y .\EngineSDK\Lib\Engine\*.lib .\Bin\
echo [복사 완료]

@echo off
echo [Effects11 라이브러리 복사 중...]
xcopy /y .\EngineSDK\Lib\Effects11\*.lib .\Bin\
xcopy /y .\EngineSDK\Lib\Effects11\*.pdb .\Bin\
echo [복사 완료]

@echo off
echo [DirectXTK 라이브러리 복사 중...]
xcopy /y .\EngineSDK\Lib\DirectXTK\*.lib .\Bin\
xcopy /y .\EngineSDK\Lib\DirectXTK\*.pdb .\Bin\
echo [복사 완료]

@echo off
echo [Fmod 라이브러리 복사 중...]
xcopy /y .\EngineSDK\Lib\Fmod\*.lib .\Bin\
xcopy /y .\EngineSDK\Lib\Fmod\*.dll .\Bin\
echo [복사 완료]