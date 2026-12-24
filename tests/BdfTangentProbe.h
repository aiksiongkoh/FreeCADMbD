#pragma once

#include "NumericalChecks.h"
#include "GESpMatParPvMarkoFast.h"
#include "SparseMatrix.h"
#include <stdexcept>

namespace BdfTangentProbe {
    using Matrix = MbD::SparseMatrix<double>;
    using Column = MbD::FullColumn<double>;

    // Diagnostic for the p, q, mu layout with independent holonomic rows.
    // Extract before the corrector matrices are scaled or eliminated.
    class Blocks {
        size_t n, m;
        MbD::SpMatDsptr mass, constraint;
    public:
        Blocks(size_t coordinates, size_t constraints, const MbD::SpMatDsptr& fy,
               const MbD::SpMatDsptr& fd)
            : n(coordinates), m(constraints), mass(std::make_shared<Matrix>(n,n)),
              constraint(std::make_shared<Matrix>(m,n))
        {
            if (fy->nrow()!=2*n+m || fd->nrow()!=2*n+m)
                throw std::logic_error("Expected only momentum, coordinates and multipliers");
            for (size_t i=0; i<n; ++i)
                for (const auto& [j,v] : *fd->at(i))
                    if (v!=0.0 && j>=n && j<2*n) mass->atijput(i,j-n,-v);
            for (size_t i=0; i<m; ++i)
                for (const auto& [j,v] : *fy->at(2*n+i)) {
                    if (v==0.0) continue;
                    if (j<n || j>=2*n) throw std::logic_error("Expected position constraints");
                    constraint->atijput(i,j-n,v);
                }
        }

        struct Split {
            MbD::FColDsptr tangent, reaction, velocity;
            double balance, velocityResidual, positionResidual;
        };

        Split split(const MbD::FColDsptr& d) const
        {
            auto system = std::make_shared<Matrix>(n+m,n+m);
            auto rhs = Column::With(n+m,0.0);
            auto q = Column::With(n);
            for (size_t i=0; i<n; ++i) {
                rhs->at(i) = d->at(i);
                q->at(i) = d->at(n+i);
                for (const auto& [j,v] : *mass->at(i)) system->atijput(i,j,v);
            }
            for (size_t i=0; i<m; ++i)
                for (const auto& [j,v] : *constraint->at(i)) {
                    system->atijput(n+i,j,v);
                    system->atijput(j,n+i,v);
                }
            const auto z = MbD::GESpMatParPvMarkoFast::With()
                ->solvewithsaveOriginal(system,rhs,false);
            auto u = Column::With(n);
            for (size_t i=0; i<n; ++i) u->at(i) = z->at(i);
            auto tangent = mass->timesFullColumn(u);
            auto reaction = Column::With(n,0.0);
            for (size_t i=0; i<m; ++i)
                for (const auto& [j,v] : *constraint->at(i))
                    reaction->at(j) += v*z->at(n+i);
            double balance = 0.0;
            for (size_t i=0; i<n; ++i)
                regression::recordMaximum(balance, std::abs(tangent->at(i)+reaction->at(i)-d->at(i)));
            return {tangent,reaction,u,balance,constraint->timesFullColumn(u)->length(),
                    constraint->timesFullColumn(q)->length()};
        }
    };
}
