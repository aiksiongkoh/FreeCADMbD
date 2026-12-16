/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <fstream>
#include <iomanip>
#include <sstream>
#include <ostream>
#include <typeinfo>
#include <vector>
#include <memory>
#include <cmath>
#include <cassert>
#include <limits>
#include "ArrayComponent.h"
#include "Numeric.h"
#include "SimulationStoppingError.h"

namespace MbD {
    using ListD = std::initializer_list<double>;
    using ListListD = std::initializer_list<std::initializer_list<double>>;
    using ListListPairD = std::initializer_list<std::initializer_list<std::initializer_list<double>>>;

    // Ordered storage only; numerical messages belong to the specialized branches.
    template<typename T>
    class Array : public std::vector<T>
    {
        static_assert(detail::StorageComponent<T>, "Array floating-point components must be double.");
    public:
        Array() {}
        Array(std::vector<T> vec) : std::vector<T>(vec) {}
        Array(size_t count) : std::vector<T>(count) {}
        Array(size_t count, const T& value) : std::vector<T>(count, value) {}
        Array(typename std::vector<T>::iterator begin, typename std::vector<T>::iterator end) : std::vector<T>(begin, end) {}
        Array(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end) : std::vector<T>(begin, end) {}
        Array(std::initializer_list<T> list) : std::vector<T>{ list } {}
        virtual ~Array() {}
        static std::shared_ptr<Array<T>> With(size_t count);

        virtual void initialize();
        void noop();
        // Assign x's stored elements into this prefix, without resizing.
        // Pointer elements are shared, not cloned. Requires nonnull x and size() >= x->size().
        void copyElementsFrom(std::shared_ptr<const Array<T>> x);
        void swapElems(size_t i, size_t ii);
        void equalArrayAt(std::shared_ptr<const Array<T>> array, size_t i);
        void atiput(size_t i, T value);
        virtual std::string to_CSV() { return std::as_const(*this).to_CSV(); }
        virtual std::string to_CSV() const;
        void outputCSV(std::string filename) const;
        void appendCSV(std::string filename) const;
        void outputCSV(std::string filename);
        void appendCSV(std::string filename);

        virtual std::ostream& printOn(std::ostream& s) const {
            s << typeid(*this).name() << std::endl;
            return s;
        }
    protected:
        void requireSourceRange(const Array* source, size_t first = 0) const {
            if (!source || first > source->size() || this->size() > source->size() - first)
                throw SimulationStoppingError("Array source range is missing or too short.");
        }

        void requireDestinationRange(size_t first, const Array* source) const {
            if (!source || first > this->size() || source->size() > this->size() - first)
                throw SimulationStoppingError("Array insertion requires a source and sufficient destination space.");
        }

    public:
        friend std::ostream& operator<<(std::ostream& s, const Array& array)
        {
            return array.printOn(s);
        }

    };

    template<typename T>
    inline std::shared_ptr<Array<T>> Array<T>::With(size_t count)
    {
        auto inst = std::make_shared<Array<T>>(count);
        inst->initialize();
        return inst;
    }

    template<typename T>
    inline void Array<T>::initialize()
    {
        //Do nothing.
    }

    template<typename T>
    inline void Array<T>::noop()
    {
    }

    template<typename T>
    inline void Array<T>::copyElementsFrom(std::shared_ptr<const Array<T>> x)
    {
        requireDestinationRange(0, x.get());
        for (size_t i = 0; i < x->size(); i++) {
            this->at(i) = x->at(i);
        }
    }

    template<typename T>
    inline void Array<T>::swapElems(size_t i, size_t ii)
    {
        T temp = this->at(i);
        this->at(i) = this->at(ii);
        this->at(ii) = temp;
    }

    template<typename T>
    inline void Array<T>::equalArrayAt(std::shared_ptr<const Array<T>> array, size_t i)
    {
        requireSourceRange(array.get(), i);
        for (size_t ii = 0; ii < this->size(); ii++)
        {
            this->at(ii) = array->at(i + ii);
        }
    }

    template<typename T>
    inline void Array<T>::atiput(size_t i, T value)
    {
        this->at(i) = value;
    }

    template<typename T>
    inline std::string Array<T>::to_CSV() const
    {
        std::stringstream ss;
        ss.exceptions(std::ios::badbit | std::ios::failbit);
        ss.imbue(std::locale::classic());
        ss << std::setprecision(std::numeric_limits<double>::max_digits10);
        auto n = this->size();
        for (size_t i = 0; i < n; i++) {
            detail::writeComponent(ss, this->at(i));
            if (i < n - 1) {
                ss << ", ";
            }
            else {
                ss << std::endl;
            }
        }
        return ss.str();
    }

    template<typename T>
    inline void Array<T>::outputCSV(std::string filename)
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::trunc);
    }

    template<typename T>
    inline void Array<T>::appendCSV(std::string filename)
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::app);
    }

    template<typename T>
    inline void Array<T>::outputCSV(std::string filename) const
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::trunc);
    }

    template<typename T>
    inline void Array<T>::appendCSV(std::string filename) const
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::app);
    }
}
