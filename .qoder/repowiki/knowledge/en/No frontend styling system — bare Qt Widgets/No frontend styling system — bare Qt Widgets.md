---
kind: frontend_style
name: No frontend styling system — bare Qt Widgets
category: frontend_style
scope:
    - '**'
source_files:
    - main.cpp
---

This repository is a minimal Qt Widgets application consisting of a single `main.cpp` that creates an empty `QWidget` window with a title and size. There are no CSS, QSS, SCSS, Tailwind, or any other stylesheet files present, and the code does not call `setStyleSheet()` or reference any theme/QSS resources. Consequently, there is no frontend style system, design tokens, component library, or visual theming in place — the UI relies entirely on the platform-native Qt Widgets appearance.