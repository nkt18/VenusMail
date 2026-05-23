# VenusMail

A modern, cross-platform desktop email client built entirely in C++.

VenusMail is a production-grade email client architecture designed with scalability, modularity, offline-first synchronization, and clean software engineering principles in mind.

The project is being built completely from scratch using modern C++17/20 practices and aims to replicate — and eventually improve upon — the experience of applications like Gmail, Outlook, and Thunderbird.

---

# Vision

VenusMail is not just a basic email sender.

The goal is to engineer a complete desktop communication platform with:

- OAuth2 authentication
- IMAP/SMTP email handling
- Offline email synchronization
- Local SQLite caching
- AI-assisted productivity tools
- Cross-platform desktop UI
- Secure token storage
- Modular architecture
- Production-grade maintainability

---

# Tech Stack

Language: C++17 / C++20
Build System: CMake
UI Framework: Dear ImGui + WebView
Networking: libcurl + OpenSSL
Database: SQLite3
Authentication: OAuth2 (Google + Microsoft)
Version Control: Git + GitHub

---

# Architecture

VenusMail follows a modular MVC-inspired architecture.

main.cpp
    ↓
App
    ↓
Initializer
    ↓
Router
    ↓
Views
    ↓
Controllers
    ↓
Services / APIs
    ↓
Database

---

# Project Structure

VenusMail/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
├── .env.example
│
├── src/
│   ├── models/
│   ├── views/
│   ├── controllers/
│   ├── services/
│   ├── database/
│   ├── utils/
│   └── api/
│
├── tests/
├── assets/
├── docs/
├── libs/
└── .github/workflows/

---

# Core Features (Planned)

## Authentication
- OAuth2 login flow
- Gmail support
- Outlook support
- Secure token encryption

## Email Operations
- Send email via SMTP
- Fetch emails via IMAP
- Reply / Reply-all / Forward
- Attachments support
- Email threading

## Offline Support
- SQLite local caching
- Delta synchronization
- Offline search

## Search
- Full-text search
- Filters by sender/date/folder
- Smart indexing

## UI
- Modern desktop interface
- Light/Dark themes
- Keyboard shortcuts
- Responsive layouts

## AI Features (Future)
- Smart Compose
- AI email summaries
- Priority Inbox
- Local LLM integration

---

# Engineering Goals

This project is focused on learning and demonstrating:

- Modern C++ architecture
- Build systems with CMake
- Desktop UI development
- Networking protocols
- Software scalability
- Clean code organization
- Production-grade project structure
- Real-world engineering workflow

---

# Development Status

Current Phase:
- Project architecture setup
- Repository initialization
- Build system preparation
- Core application foundation

Upcoming:
- App lifecycle implementation
- Dear ImGui integration
- Window rendering
- Router system
- Inbox UI

---

# Build Instructions

## Prerequisites

Make sure the following tools are installed:

- GCC 11+ or Clang 13+
- CMake 3.16+
- Git

---

# Future Roadmap

- [ ] Core app lifecycle
- [ ] Dear ImGui integration
- [ ] SMTP support
- [ ] IMAP synchronization
- [ ] OAuth2 authentication
- [ ] SQLite integration
- [ ] Offline caching
- [ ] Search engine
- [ ] AI features
- [ ] Cross-platform packaging

---

# Author

Built by Nitin Kumar Thakur as a deep systems engineering and modern C++ learning project.