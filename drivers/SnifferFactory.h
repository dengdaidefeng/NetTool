//
// Created by WIND on 2026/1/11.
//

#ifndef NETTOOL_SNIFFERFACTORY_H
#define NETTOOL_SNIFFERFACTORY_H

#include "AbstractSniffer.h"
#include "WinSniffer.h"
#include "LinuxSniffer.h"

class SnifferFactory{
public:
    static AbstractSniffer* createSniffer(QObject *parent = nullptr) {
#ifdef Q_OS_WIN
        return new WinSniffer(parent);
#elif defined(Q_OS_LINUX)
        return new LinuxSniffer(parent);
#else
        return nullptr;
#endif
    }
};

#endif //NETTOOL_SNIFFERFACTORY_H
