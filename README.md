# rl package template


## customize package

1) change folder name from "rl_pkg_template" to your package name
2) change in package.xml the name from "rl_pkg_template" to your , and set mantainer info
3) change project name in cmakelists.txt, add find_package() according to your ros pkgs dependencies, eventually add custom include_directories() for external libraries. Change name or add new executable node, changing the name according to the relative .cpp file in src folder and make sure to add all the required dependencies recalling the find_package() ones. In case of adding new one, copy and paste all the "# executable controller_node" block and customize it.






## enable color and format on ros log

export RCUTILS_COLORIZED_OUTPUT=1 && export RCUTILS_CONSOLE_OUTPUT_FORMAT="[{severity}]: {message}"

colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release


