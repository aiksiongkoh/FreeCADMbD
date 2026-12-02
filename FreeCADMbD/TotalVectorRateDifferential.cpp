#include "TotalVectorRateDifferential.h"
#include "SpatialContainerFrame.h"
#include "EulerParameters.h"
#include "EulerParametersDot.h"

using namespace MbD;
using namespace MbD::ContactDetail;

namespace {
    using Matrix = std::array<Vector,3>;
    Vector zeros(size_t n) { return {Scalar(0,n),Scalar(0,n),Scalar(0,n)}; }
    Matrix zeroMatrix(size_t n) { return {zeros(n),zeros(n),zeros(n)}; }
    Matrix transpose(const Matrix& a) {
        return {{{a[0][0],a[1][0],a[2][0]},
                 {a[0][1],a[1][1],a[2][1]},
                 {a[0][2],a[1][2],a[2][2]}}};
    }
    Matrix multiply(const Matrix& a,const Matrix& b) {
        auto r=zeroMatrix(a[0][0].gradient.size());
        for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j)
            for(size_t k=0;k<3;++k) r[i][j]=r[i][j]+a[i][k]*b[k][j];
        return r;
    }
    Vector multiply(const Matrix& a,const Vector& b) {
        return {dot(a[0],b),dot(a[1],b),dot(a[2],b)};
    }
}

TotalVectorRateDifferential::TotalVectorRateDifferential(EndFrmsptr i,EndFrmsptr j,EndFrmsptr k)
    : roles_{{{i,0},{j,0},{k,0}}}, n_(0)
{
    if(!i || !j) throw SimulationStoppingError("Total rate requires end frames I and J.");
    for(auto& role : roles_) {
        role.offset=n_;
        if(!role.frame) continue;
        if(!role.frame->getMarkerFrame() || !role.frame->getPartFrame())
            throw SimulationStoppingError("Total rate requires attached end frames.");
        if(role.frame->root()!=i->root())
            throw SimulationStoppingError("Total rate frames must belong to the same system.");
        n_+=(role.frame->has_qX() ? 7 : 0)+role.frame->sSize();
    }
    ++n_; // One shared explicit-time column, whose rate is one.
}

TotalVectorRateDifferential::FrameJet TotalVectorRateDifferential::frameJet(const Role& role) const
{
    const auto frame=role.frame;
    const bool moving=frame->has_qX();
    const size_t e=role.offset+3, s=role.offset+(moving ? 7 : 0), t=n_-1;
    FrameJet result{zeros(n_),zeroMatrix(n_)};
    if(frame->has_s()) {
        // Contact frames have fixed marker attachment and parameterized local
        // geometry. Preserve the actual aAOe convention off the unit-q manifold.
        const auto marker=frame->getMarkerFrame();
        auto markerRotation=zeroMatrix(n_);
        auto markerPosition=zeros(n_);
        const auto pA=moving ? marker->pAOmpE() : nullptr;
        const auto ppA=moving ? EulerParameters<double>::ppApEpEtimesMatrix(marker->aApm) : nullptr;
        const auto pBodyA=moving ? frame->getPartFrame()->pAOppE() : nullptr;
        const auto ppPosition=moving ? EulerParameters<double>::ppApEpEtimesColumn(marker->rpmp) : nullptr;
        for(size_t a=0;a<3;++a) {
            markerPosition[a].value=marker->rOmO->at(a);
            if(moving) {
                markerPosition[a].gradient[role.offset+a]=1;
                for(size_t u=0;u<4;++u) {
                    markerPosition[a].gradient[e+u]=pBodyA->at(u)->timesFullColumn(marker->rpmp)->at(a);
                    for(size_t v=0;v<4;++v)
                        markerPosition[a].hessian[e+u][e+v]=ppPosition->at(u)->at(v)->at(a);
                }
            }
            for(size_t b=0;b<3;++b) {
                auto& x=markerRotation[a][b]; x.value=marker->aAOm->at(a)->at(b);
                if(moving) for(size_t u=0;u<4;++u) {
                    x.gradient[e+u]=pA->at(u)->at(a)->at(b);
                    for(size_t v=0;v<4;++v) x.hessian[e+u][e+v]=ppA->at(u)->at(v)->at(a)->at(b);
                }
            }
        }
        const auto geometry=frame->contactGeometry()->evaluate(frame->parameters());
        const auto local=[&](int derivative) {
            auto r=zeros(n_);
            for(size_t a=0;a<3;++a) {
                r[a].value=derivative<0 ? geometry.position[a] : geometry.first[derivative][a];
                for(size_t u=0;u<frame->sSize();++u) {
                    r[a].gradient[s+u]=derivative<0 ? geometry.first[u][a] : geometry.second[derivative][u][a];
                    for(size_t v=0;v<frame->sSize();++v)
                        r[a].hessian[s+u][s+v]=derivative<0 ? geometry.second[u][v][a] : geometry.third[derivative][u][v][a];
                }
            }
            return r;
        };
        const auto tangent=unit(local(0));
        const Vector z{Scalar(0,n_),Scalar(0,n_),Scalar(1,n_)};
        const auto normal=unit(cross(tangent,frame->sSize()==1 ? z : local(1)));
        const std::array<Vector,3> basis{tangent,cross(normal,tangent),normal};
        const auto position=multiply(markerRotation,local(-1));
        for(size_t a=0;a<3;++a) result.position[a]=markerPosition[a]+position[a];
        for(size_t b=0;b<3;++b) {
            const auto axis=multiply(markerRotation,basis[b]);
            for(size_t a=0;a<3;++a) result.rotation[a][b]=axis[a];
        }
        return result;
    }

    const auto pR=moving ? frame->getprOeOpE() : nullptr;
    const auto ppR=moving ? frame->getpprOeOpEpE() : nullptr;
    const auto pA=moving ? frame->getpAOepE() : nullptr;
    if(moving && (!pR || !ppR || !pA))
        throw SimulationStoppingError("Update endpoint derivative caches before total rates.");
    const auto rT=frame->getprOeOpt(), rTT=frame->getpprOeOptpt();
    const auto rET=frame->getpprOeOpEpt();
    const auto aT=frame->getpAOept(), aTT=frame->getppAOeptpt();
    const auto aET=moving ? frame->getppAOepEpt() : nullptr;
    for(size_t a=0;a<3;++a) {
        auto& r=result.position[a]; r.value=frame->rOeO->at(a);
        if(moving) {
            r.gradient[role.offset+a]=1;
            for(size_t u=0;u<4;++u) {
                r.gradient[e+u]=pR->at(a)->at(u);
                r.hessian[e+u][t]=r.hessian[t][e+u]=rET ? rET->at(a)->at(u) : 0;
                for(size_t v=0;v<4;++v) r.hessian[e+u][e+v]=ppR->at(u)->at(v)->at(a);
            }
        }
        r.gradient[t]=rT ? rT->at(a) : 0;
        r.hessian[t][t]=rTT ? rTT->at(a) : 0;
        auto unitAxis=FullColumn<double>::With(3,0); unitAxis->at(a)=1;
        const auto ppA=moving ? frame->ppAOeTpEpEtimesFullColumn(unitAxis) : nullptr;
        for(size_t b=0;b<3;++b) {
            auto& x=result.rotation[a][b]; x.value=frame->aAOe->at(a)->at(b);
            if(moving) for(size_t u=0;u<4;++u) {
                x.gradient[e+u]=pA->at(u)->at(a)->at(b);
                x.hessian[e+u][t]=x.hessian[t][e+u]=aET ? aET->at(u)->at(a)->at(b) : 0;
                for(size_t v=0;v<4;++v) x.hessian[e+u][e+v]=ppA->at(u)->at(v)->at(b);
            }
            x.gradient[t]=aT ? aT->at(a)->at(b) : 0;
            x.hessian[t][t]=aTT ? aTT->at(a)->at(b) : 0;
        }
    }
    return result;
}

std::vector<double> TotalVectorRateDifferential::rates() const
{
    std::vector<double> result(n_,0); result.back()=1;
    for(const auto& role : roles_) {
        const auto frame=role.frame; if(!frame) continue;
        size_t s=role.offset;
        if(frame->has_qX()) {
            const auto body=frame->getPartFrame();
            for(size_t a=0;a<3;++a) result[s+a]=body->qXdot()->at(a);
            for(size_t a=0;a<4;++a) result[s+3+a]=body->qEdot()->at(a);
            s+=7;
        }
        for(size_t a=0;a<frame->sSize();++a) result[s+a]=frame->parameterRates()[a];
    }
    return result;
}

void TotalVectorRateDifferential::updateDisplacement()
{
    const auto i=frameJet(roles_[0]),j=frameJet(roles_[1]);
    Vector displacement{j.position[0]-i.position[0],j.position[1]-i.position[1],j.position[2]-i.position[2]};
    if(roles_[2].frame) displacement=multiply(transpose(frameJet(roles_[2]).rotation),displacement);
    storeDisplacement(displacement);
}

void TotalVectorRateDifferential::storeDisplacement(const Vector& displacement)
{
    const auto velocity=rates(); value_=FullColumn<double>::With(3,0);
    for(size_t a=0;a<3;++a) {
        coordinateJacobian_[a].assign(n_,0); rateJacobian_[a]=displacement[a].gradient;
        for(size_t u=0;u<n_;++u) {
            value_->at(a)+=displacement[a].gradient[u]*velocity[u];
            for(size_t v=0;v<n_;++v) coordinateJacobian_[a][u]+=displacement[a].hessian[u][v]*velocity[v];
        }
    }
}

void TotalVectorRateDifferential::updateOrientation()
{
    const auto i=frameJet(roles_[0]),j=frameJet(roles_[1]);
    auto rotation=multiply(j.rotation,transpose(i.rotation));
    if(roles_[2].frame) {
        const auto k=frameJet(roles_[2]);
        rotation=multiply(multiply(transpose(k.rotation),rotation),k.rotation);
    }
    storeOrientation(rotation);
}

void TotalVectorRateDifferential::storeOrientation(const Matrix& rotation)
{
    const auto velocity=rates();
    auto spin=zeroMatrix(n_);
    // Only first derivatives of the rate are needed: contract each rotation
    // Hessian with the coordinate rates, then differentiate Qdot*Q^T.
    for(size_t a=0;a<3;++a) for(size_t b=0;b<3;++b) for(size_t c=0;c<3;++c) {
        Scalar derivative(0,n_);
        for(size_t u=0;u<n_;++u) {
            derivative.value+=rotation[a][c].gradient[u]*velocity[u];
            for(size_t v=0;v<n_;++v) derivative.gradient[v]+=rotation[a][c].hessian[v][u]*velocity[u];
        }
        spin[a][b]=spin[a][b]+derivative*rotation[b][c];
    }
    const Vector angular{0.5*(spin[2][1]-spin[1][2]),0.5*(spin[0][2]-spin[2][0]),0.5*(spin[1][0]-spin[0][1])};
    value_=FullColumn<double>::With(3,0);
    for(size_t a=0;a<3;++a) {
        value_->at(a)=angular[a].value; coordinateJacobian_[a]=angular[a].gradient;
        rateJacobian_[a].assign(n_,0);
    }
    const size_t row[3]={2,0,1},column[3]={1,2,0};
    for(size_t a=0;a<3;++a) for(size_t u=0;u<n_;++u) for(size_t c=0;c<3;++c)
        rateJacobian_[a][u]+=0.5*(rotation[row[a]][c].gradient[u]*rotation[column[a]][c].value
            -rotation[column[a]][c].gradient[u]*rotation[row[a]][c].value);
}

FColDsptr TotalVectorRateDifferential::value() const
{
    if(!value_) throw SimulationStoppingError("Update total rate before requesting its value or derivatives.");
    return value_;
}

FMatDsptr TotalVectorRateDifferential::block(size_t role,size_t kind,bool rate) const
{
    const auto frame=roles_.at(role).frame;
    if(!frame || (kind<2 && !frame->has_qX()) || (kind==2 && !frame->has_s())) return nullptr;
    if(kind>2) throw SimulationStoppingError("Invalid total-rate coordinate block.");
    value();
    const size_t start=roles_[role].offset+(kind==0 ? 0 : kind==1 ? 3 : frame->has_qX() ? 7 : 0);
    const size_t count=kind==0 ? 3 : kind==1 ? 4 : frame->sSize();
    auto result=FullMatrix<double>::With(3,count);
    const auto& jacobian=rate ? rateJacobian_ : coordinateJacobian_;
    for(size_t a=0;a<3;++a) for(size_t u=0;u<count;++u) result->atijput(a,u,jacobian[a][start+u]);
    return result;
}

FMatDsptr TotalVectorRateDifferential::bodyBlock(SpatialContainerFrame* body,size_t kind,bool rate) const
{
    FMatDsptr result;
    for(size_t role=0;role<3;++role) {
        const auto frame=roles_[role].frame;
        if(frame && frame->has_qX() && frame->getPartFrame()==body) {
            const auto term=block(role,kind,rate);
            result=result ? result->plusFullMatrix(term) : term;
        }
    }
    return result;
}
