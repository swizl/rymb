find_package(SWIG QUIET)

add_test(NAME UseSWIG.LegacyPython COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/LegacyPython"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/LegacyPython"
  ${build_generator_args}
  --build-project TestLegacyPython
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
add_test(NAME UseSWIG.LegacyPerl COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/LegacyPerl"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/LegacyPerl"
  ${build_generator_args}
  --build-project TestLegacyPerl
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
add_test(NAME UseSWIG.LegacyPerl5 COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/LegacyPerl"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/LegacyPerl5"
  ${build_generator_args}
  --build-project TestLegacyPerl
  --build-options ${build_options} -Dlanguage=perl5
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )

include(CheckLanguage)
check_language(CSharp)
if (CMAKE_CSharp_COMPILER)
  add_test(NAME UseSWIG.BasicCsharp COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicCsharp"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicCsharp"
    ${build_generator_args}
    --build-project TestBasicCsharp
    --build-options ${build_options}
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
    )
endif()
add_test(NAME UseSWIG.NamespaceCsharp COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/NamespaceCsharp"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/NamespaceCsharp"
  ${build_generator_args}
  --build-project TestNamespaceCsharp
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )

add_test(NAME UseSWIG.BasicPython COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPython"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPython"
  ${build_generator_args}
  --build-project TestBasicPython
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
add_test(NAME UseSWIG.BasicPerl COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPerl"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPerl"
  ${build_generator_args}
  --build-project TestBasicPerl
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
add_test(NAME UseSWIG.BasicPerl5 COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPerl"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPerl5"
  ${build_generator_args}
  --build-project TestBasicPerl
  --build-options ${build_options} -Dlanguage=perl5
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
if(SWIG_FOUND AND NOT SWIG_VERSION VERSION_LESS "4.0.2"
    AND CMAKE_GENERATOR MATCHES "Make|Ninja|Xcode|Visual Studio")
  add_test(NAME UseSWIG.Depfile.BasicPython COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPython"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPython.Depfile"
    ${build_generator_args}
    --build-project TestBasicPython
    --build-options ${build_options} -DSWIG_USE_SWIG_DEPENDENCIES=ON
                                     "-DSWIG_OUTFILE_DIR=${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPython.Depfile"
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
    )
  add_test(NAME UseSWIG.Depfile.BasicPerl COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPerl"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPerl.Depfile"
    ${build_generator_args}
    --build-project TestBasicPerl
    --build-options ${build_options} -DSWIG_USE_SWIG_DEPENDENCIES=ON
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
    )
  add_test(NAME UseSWIG.Depfile.BasicPerl5 COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicPerl"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicPerl5.Depfile"
    ${build_generator_args}
    --build-project TestBasicPerl
    --build-options ${build_options} -DSWIG_USE_SWIG_DEPENDENCIES=ON -Dlanguage=perl5
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
    )
endif()

if (CMake_TEST_UseSWIG_Fortran)
  check_language(Fortran)
  if (CMAKE_Fortran_COMPILER)
    add_test(NAME UseSWIG.BasicFortran COMMAND
      ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
      --build-and-test
      "${CMake_SOURCE_DIR}/Tests/使用SWIG/BasicFortran"
      "${CMake_BINARY_DIR}/Tests/使用SWIG/BasicFortran"
      ${build_generator_args}
      --build-project TestBasicFortran
      --build-options ${build_options}
      --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
      )
    set_property(TEST UseSWIG.BasicFortran APPEND PROPERTY LABELS "Fortran")
  endif()
endif()

add_test(NAME UseSWIG.MultipleModules COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/MultipleModules"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/MultipleModules"
  ${build_generator_args}
  --build-project TestMultipleModules
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
if(CMake_TEST_FindPython2 AND CMake_TEST_FindPython3)
  add_test(NAME UseSWIG.MultiplePython COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/MultiplePython"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/MultiplePython"
    ${build_generator_args}
    --build-project TestMultiplePython
    --build-options ${build_options}
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
endif()
add_test(NAME UseSWIG.MultipleFiles COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/MultipleFiles"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/MultipleFiles"
  ${build_generator_args}
  --build-project TestMultipleFiles
  --build-options ${build_options}
)

if(CMake_TEST_FindPython2 OR CMake_TEST_FindPython3)
  add_test(NAME UseSWIG.ModuleVersion2 COMMAND
    ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
    --build-and-test
    "${CMake_SOURCE_DIR}/Tests/使用SWIG/ModuleVersion2"
    "${CMake_BINARY_DIR}/Tests/使用SWIG/ModuleVersion2"
    ${build_generator_args}
    --build-project TestModuleVersion2
    --build-options ${build_options}
    --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
endif()

add_test(NAME UseSWIG.UseTargetINCLUDE_DIRECTORIES COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/UseTargetINCLUDE_DIRECTORIES"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/UseTargetINCLUDE_DIRECTORIES"
  ${build_generator_args}
  --build-project TestUseTargetINCLUDE_DIRECTORIES
  --build-options ${build_options}
  )


add_test(NAME UseSWIG.ModuleName COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/ModuleName"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/ModuleName"
  ${build_generator_args}
  --build-project TestModuleName
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )


add_test(NAME UseSWIG.SwigSrcFileExtension COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/SwigSrcFileExtension"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/SwigSrcFileExtension"
  ${build_generator_args}
  --build-project SwigSrcFileExtension
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )


add_test(NAME UseSWIG.AlternateLibraryName COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/AlternateLibraryName"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/AlternateLibraryName"
  ${build_generator_args}
  --build-project TestAlternateLibraryName
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )


add_test(NAME UseSWIG.SwigSrcOUTPUT_DIR COMMAND
  ${CMAKE_CTEST_COMMAND} -C $<CONFIGURATION>
  --build-and-test
  "${CMake_SOURCE_DIR}/Tests/使用SWIG/SwigSrcOUTPUT_DIR"
  "${CMake_BINARY_DIR}/Tests/使用SWIG/SwigSrcOUTPUT_DIR"
  ${build_generator_args}
  --build-project TestSwigSrcOUTPUT_DIR
  --build-options ${build_options}
  --test-command ${CMAKE_CTEST_COMMAND} -V -C $<CONFIGURATION>
  )
