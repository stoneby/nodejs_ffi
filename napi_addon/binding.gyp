{
  "targets": [
    {
      "target_name": "aga10",
      "sources": [
        "../linux/aga10.cpp",
        "../linux/detail.cpp",
        "../linux/therm.cpp",
        "aga10_napi.cpp"
      ],
      "include_dirs": [
        "<!(node -e \"require('node-addon-api').include\")",
        "../linux"
      ],
      "cflags!": [
        "-fno-exceptions"
      ],
      "cflags_cc!": [
        "-fno-exceptions"
      ],
      "xcode_settings": {
        "GCC_ENABLE_CPP_EXCEPTIONS": "YES",
        "CLANG_CXX_LIBRARY": "libc++",
        "MACOSX_DEPLOYMENT_TARGET": "10.7"
      },
      "msvs_settings": {
        "VCCLCompilerTool": {
          "ExceptionHandling": 1
        }
      }
    }
  ]
}