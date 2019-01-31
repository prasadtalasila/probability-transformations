"""
Script for waf build system.
"""

from scripts.waf import utils
from waflib.Tools.compiler_cxx import cxx_compiler

APPNAME = 'scale-iot-demo'
VERSION = '0.1'

cxx_compiler['linux'] = ['clang++']

def options(ctx):
    """
    Loads project options and needed code modules.
    """

    ctx.load('compiler_cxx')
    #ctx.load('cppcheck', tooldir=waftools.location)

def configure(ctx):
    """
    Configures Clang C++ compiler options.
    """

    ctx.load('compiler_cxx')
    ctx.env.append_value('CXXFLAGS',
                         ['-std=c++17', '-Wall', '-Werror', '-Wextra',
                          '-pthread'])

def build(bld):
    """
    Compiles dependencies and builds executables of the project.
    """

    #TODO: make waf compile files with .hpp extension
    #bld.program(features="cxx cxxprogram",
    #             source='code/S3API.hpp', target='S3API',
    #            name='S3API', export_includes='../../')

    bld(name = 'probability-transformations_includes',
        includes = './src',
        export_includes = './src'
    )

    bld.objects(source='src/util/PRBG.cpp',
                lib=['gmp'],
                target='PRBG')
    bld.objects(source='src/probtrans/table.cpp',
                lib=['gmp'],
                target='PRBG')
    bld.recurse('test/unit_test/probtrans')
    bld.recurse('test/unit_test/util')

def test(ctx):
    """
    Runs all the tests.
    """

    ctx.recurse('test/unit_test/probtrans')
    ctx.recurse('test/unit_test/util')

def dist(ctx):
    """
    Creates a compressed archive for distribution.
    """

    ctx.excl = ' **/scripts/* **/*~ **/*.gch **/.* **/*.swp'
    ctx.files = ctx.path.ant_glob('src/* tests/* scripts/* wscript waf')

def docs(ctx):
    """
    Produces documentation using Doxygen.
    """

    utils.exec_command(ctx, 'doxygen Doxyfile')

def distclean(ctx):
    """
    Cleans build files.
    """

    utils.delete(ctx, 'build')
    utils.delete(ctx, 'build_current')
    utils.delete(ctx, 'resolve_symlinks')
    utils.delete(ctx, 'resolved_dependencies')
    utils.delete(ctx, 'scale-iot-demo-0.0.1.tar.bz2')
