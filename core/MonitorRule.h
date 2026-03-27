//
// Created by WIND on 2026/3/19.
//

#ifndef NETTOOL_MONITORRULE_H
#define NETTOOL_MONITORRULE_H

#include <QString>
#include <QList>
#include <QPair>
#include <QByteArray>
#include <QDataStream>
#include <QDebug>
#include <QtEndian>

enum class MathOperator {
    Add,
    Subtract,
    Multiply,
    Divide
};

struct MathOperation {
    MathOperator op;
    double value;
};

enum class DataType {
    TypeChar,
    TypeInt16,
    TypeUint16,
    TypeInt32,
    TypeUint32,
    TypeFloat,
    TypeDouble
};

struct MonitorRule {
    QString name;
    uint8_t frameId;

    int byteOffset;
    DataType inputType;

    int bitOffset;
    int bitLength;
    DataType outputType;

    QList<MathOperation> mathOps;

    static QString dataTypeToString(DataType type) {
        switch (type) {
            case DataType::TypeChar:   return "char";
            case DataType::TypeInt16:  return "int16";
            case DataType::TypeUint16: return "uint16";
            case DataType::TypeInt32:  return "int32";
            case DataType::TypeUint32: return "uint32";
            case DataType::TypeFloat:  return "float";
            case DataType::TypeDouble: return "double";
            default: return "unknown";
        }
    }

    static DataType stringToDataType(const QString &str) {
        if (str == "char")   return DataType::TypeChar;
        if (str == "int16")  return DataType::TypeInt16;
        if (str == "uint16") return DataType::TypeUint16;
        if (str == "int32")  return DataType::TypeInt32;
        if (str == "uint32") return DataType::TypeUint32;
        if (str == "float")  return DataType::TypeFloat;
        if (str == "double") return DataType::TypeDouble;

        return DataType::TypeInt32;
    }

    static QString mathOpToString(MathOperator op) {
        switch (op) {
            case MathOperator::Add:      return "+";
            case MathOperator::Subtract: return "-";
            case MathOperator::Multiply: return "*";
            case MathOperator::Divide:   return "/";
            default: return "";
        }
    }

    static MathOperator stringToMathOp(const QString &str) {
        if (str == "+") return MathOperator::Add;
        if (str == "-") return MathOperator::Subtract;
        if (str == "*") return MathOperator::Multiply;
        if (str == "/") return MathOperator::Divide;
        return MathOperator::Add;
    }

    double extractAndCalculate(const QByteArray &payload) const {
        if (payload.isEmpty() || (uint8_t)payload.at(0) != frameId) {
            return qQNaN();
        }

        int typeSize = 4;
        switch (inputType) {
            case DataType::TypeChar: typeSize = 1; break;
            case DataType::TypeInt16: case DataType::TypeUint16: typeSize = 2; break;
            case DataType::TypeInt32: case DataType::TypeUint32: case DataType::TypeFloat: typeSize = 4; break;
            case DataType::TypeDouble: typeSize = 8; break;
        }

        if (byteOffset + typeSize > payload.size()) {
            return qQNaN();
        }

        const char *dataPtr = payload.constData() + byteOffset;
        double rawValue = 0.0;

        switch (inputType) {
            case DataType::TypeChar:   rawValue = *(int8_t*)dataPtr; break;
            case DataType::TypeUint16: rawValue = qFromBigEndian<quint16>(dataPtr); break;
            case DataType::TypeInt16:  rawValue = qFromBigEndian<qint16>(dataPtr); break;
            case DataType::TypeUint32: rawValue = qFromBigEndian<quint32>(dataPtr); break;
            case DataType::TypeInt32:  rawValue = qFromBigEndian<qint32>(dataPtr); break;
            case DataType::TypeFloat: {
                auto temp = qFromBigEndian<quint32>(dataPtr);
                float f;
                memcpy(&f, &temp, sizeof(float));
                rawValue = f;
                break;
            }
            case DataType::TypeDouble: {
                auto temp = qFromBigEndian<quint64>(dataPtr);
                double d;
                memcpy(&d, &temp, sizeof(double));
                rawValue = d;
                break;
            }
        }

        if (bitLength > 0 && bitLength < (typeSize * 8)) {
            uint64_t shifted = ((uint64_t)rawValue) >> bitOffset;
            uint64_t mask = (1ULL << bitLength) - 1;
            rawValue = shifted & mask;
        }

        double finalValue = rawValue;
        for (const auto &op : mathOps) {
            switch (op.op) {
                case MathOperator::Add:      finalValue += op.value; break;
                case MathOperator::Subtract: finalValue -= op.value; break;
                case MathOperator::Multiply: finalValue *= op.value; break;
                case MathOperator::Divide:   if (op.value != 0) finalValue /= op.value; break;
            }
        }

        return finalValue;
    }
};

#include <QMetaType>
Q_DECLARE_METATYPE(MonitorRule)

#endif //NETTOOL_MONITORRULE_H
