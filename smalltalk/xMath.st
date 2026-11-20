<?xml version="1.0"?>

<st-source>
<time-stamp>From VisualWorks®, 7.5 of April 16, 2007 on November 17, 2026 at 4:52:57 pm</time-stamp>


<class>
<name>StMathHelp</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathHelp</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMathHelp</class-id>
<body>Read documentation in the class side methods.

Instance Variables:
</body>
</comment>

<class>
<name>SymbolicParser</name>
<environment>StCAD.StMath</environment>
<super>Kernel.ExternalLanguageParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>variables </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSolver</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>statistics </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMSolver</class-id>
<body>
	messages	&lt;IdentityDictionary&gt; Stores messages to be passed out for various conditions encountered. Initialized by the user.
	statistics	&lt;IdentityDictionary&gt; Stores statistics of the solution process.</body>
</comment>

<class>
<name>StMDifferentialAlgebraicEquationSolver</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSolver</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>n t y ydot aF pFpy pFpydot tstart tend hout hmin hmax orderMax iterMax relativeTol absoluteTol touts youts ydotouts </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMachineAccuracy</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMMachineAccuracy</class-id>
<body>Make available the machine accuracy, machine precision, machine epsilon for everyone.</body>
</comment>

<shared-variable>
<name>OfDoubleTimesFour</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>OfDouble</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>OfLargestDouble</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>DoubleOneMinus4Epsilon</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>OfLargestFloat</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>FloatOneMinus4Epsilon</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMDifferenceOperator</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>iStep order taylorMatrix operatorMatrix time timeNodes </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id>
<body>Difference operators. Good for variable step sizes.
Taylor series is used to obtain the difference formulas.
Let  t4 &lt; t3 &lt; t2 &lt; t1.
q(t) 	= q(t)
q(t1) 	= q(t) + qd(t)(t1 - t) + qdd(t)(t1 - t)^2/2! + qddd(t)(t1 - t)^3/3! +... + O((t1 - t)^n)
q(t2) 	= q(t) + qd(t)(t2 - t) + qdd(t)(t2 - t)^2/2! + qddd(t)(t2 - t)^3/3! +... + O((t2 - t)^n)
q(t3) 	= q(t) + qd(t)(t3 - t) + qdd(t)(t3 - t)^2/2! + qddd(t)(t3 - t)^3/3! +... + O((t3 - t)^n)
...
q(tm) 	= q(t) + qd(t)(tm - t) + qdd(t)(tm - t)^2/2! + qddd(t)(tm - t)^3/3! +... + O((tm - t)^n)
In matrix form:
|	1		0		0				0		|	|q(t)	|	=	|q(t)	|
|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1)	|
|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2)	|
|	1	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3)	|
|	1	(t4 - t)	(t4 - t)^2/2!		(t4 - t)^3/3!	|					|q(t4)	|

For extrapolation and interpolation use the lower four equations and solve for q(t),...,qddd(t) from q(t1),...,q(t4).
For method order 3:
|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|q(t)	|	=	|q(t1)	|
|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qd(t)	|		|q(t2)	|
|	1	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qdd(t)	|		|q(t3)	|
|	1	(t4 - t)	(t4 - t)^2/2!		(t4 - t)^3/3!	|	|qddd(t)|		|q(t4)	|

For numerical differentiation, use the upper four equations and solver for qd(t),...,qddd(t) from q(t),...,q(t4).
For method order 3:
|	1		0		0				0		|	|q(t)	|	=	|q(t)	|
|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1)	|
|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2)	|
|	1	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3)	|
or
|   (t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|	=	|q(t1) - q(t)	|
|   (t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	|
|	1			(t2 - t)		(t2 - t)^2/2!	|	|qddd(t)|		|qd(t2)		|

Instance Variables:

iStep	&lt;Integer&gt;	step number for present time in integration process.
nStep	&lt;Integer&gt;	number of steps used by formula.
order	&lt;Integer&gt;	method order of formula, i.e. truncation error is O(h^order+1).
coeffs	&lt;StMFullMatrix&gt;	inverse matrix to operation on input series to give answer.
time	&lt;Double&gt;	present time for answer.
timeNodes	&lt;OrderedCollection&gt;	past times in increasing past. t4 &lt; t3 &lt; t2 &lt; t1.

Class Variables:

OneOverFactorials	&lt;ClassOfVariable&gt;	description of variable''s function
VectorFactorial	&lt;ClassOfVariable&gt;	description of variable''s function</body>
</comment>

<class>
<name>StMExtrapolator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMDifferenceOperator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLinearMultiStepMethod</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMDifferenceOperator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMBackwardDifference</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLinearMultiStepMethod</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMStableBackwardDifference</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLinearMultiStepMethod</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>OneOverFactorials</name>
<environment>StCAD.StMath.StMDifferenceOperator</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMSingularMatrixError</name>
<environment>StCAD.StMath</environment>
<super>Core.Error</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>DoubleOnePlus4Epsilon</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMNewtonRaphson2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSolver</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>system xold x dx dxNorm dxNorms dxTol y yNorm yNormOld yNorms yNormTol pypx iterNo iterMax nDivergence nBackTracking twoAlp lam </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMNewtonRaphson2</class-id>
<body>Based on Numerical Recipes in C, 2nd Edition, page 383.
"Globally Convergent Methods for Nonlinear Systems of Equations."
y(x) = 0
y(xold) + pypx(xold)*dx + ... = 0
pypx*dx = -y
dx = -pypxInverse*y
xnew = xold + lam*dx              0 &lt; lam =&lt; 1

How to choose lam?
Define scalar function
func = 0.5*|y|^2 = 0.5*yT*y
grad(func) = yT*pypx
grad(func)*dx = (yT*pypx)*(-pypxInverse*y) = -yT*y = -2*func(xold)

Let lam = 1
Acceptance criterion
func(xnew) =&lt; func(xold) + alp*grad(func)*(xnew - xold)               alp = 1.0d-4
or
func(xnew) =&lt; func(xold) + alp*grad(func)*(lam*dx)
func(xnew) =&lt; func(xold) + alp*lam*grad(func)*dx
func(xnew) =&lt; func(xold) - 2*alp*lam*func(xold)
func(xnew)/func(xold) =&lt; 1 - 2*alp*lam

If not accepted
lamPast = lam
Define scalar function
g(lam) = func(xold + lam*dx)
gp(lam) = dgdlam(lam) = grad(func)*dx = -2*func(xold)
g(0) = func(xold)
g(1) = func(xold + dx)
gp(lam) = -2*g(0)
Form quadratic 
g(lam) ~= (g(1) - g(0) - gp(0))*lam^2 + gp(0)*lam + g(0)
g(lam) ~= (g(1) + g(0))*lam^2 - 2*g(0)*lam + g(0)
At minimum
lam = -gp(0)/(2*(g(1) - g(0) - gp(0)))
lam = g(0)/(g(1) + g(0))
Limit 
0.1 =&lt; lam =&lt; 0.5
Apply acceptance criterion, if not accepted,
lamPast = lam
Form cubic
g(lam) = a*lam^3 + b*lam^2 + gp(0)*lam + g(0)
g(lam) = a*lam^3 + b*lam^2 + 2*g(0)*lam + g(0)
Solve for a and b
rhs1 = g(lam) - gp(0)*lam - g(0)
rhs2 = g(lamPast) - gp(0)*lamPast - g(0)
rhs1 = g(lam) + 2*g(0)*lam - g(0) = g(lam) + (2*lam - 1)*g(0)
rhs2 = g(lamPast) + 2*g(0)*lamPast - g(0) = g(lamPast) + (2*lamPast - 1)*g(0)
factor = 1/(lam - lamPast)
a = factor*(rhs1/lam^2 - rhs2/lamPast^2)
b = factor*(-rhs1*lamPast/lam^2 + rhs2*lam/lamPast^2)
At minimum
lam = (-b + sqrt(b^2 - 3*a*gp(0)))/(3*a)
lam = (-b + sqrt(b^2 + 6*a*g(0)))/(3*a)
Limit 
0.1*lamPast =&lt; lam =&lt; 0.5*lamPast

</body>
</comment>

<class>
<name>StMVectorNewtonRaphson2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMNewtonRaphson2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>matrixSolver </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSpecialLinearAlgebra</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMVerySparseVector</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSpecialLinearAlgebra</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>fullsize </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMZeroVector</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVerySparseVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>size </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSpecialMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSpecialLinearAlgebra</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMTransposeMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSpecialMatrix</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>originalMatrix </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMZeroColumn</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMZeroVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMZeroRow</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMZeroVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMIdentityMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSpecialMatrix</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>nrow </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMArray</name>
<environment>StCAD.StMath</environment>
<super>Core.Array</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMArray</class-id>
<body>General like Array. Elements can store anything. This class encapsulate StM methods without affecting the base class Array.</body>
</comment>

<class>
<name>StMRowTypeMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id>
<body>Second dimension is a kind of Row which in turn can store Double's only.
A matrix is a stack of rows.

GE	Gauss Elimination
LU	LU decomposition
SC	Scaling
FP	Full pivoting
PP	Partial pivoting
MT	Markowitz criterion and threshold (stops when threshold fails)
AM 	Criterion is Aij divided by (2.0d raisedTo: MarkowitzProduct * integerExp)

GE:SC:PV:AM:
GE:FPAM:
GE:PPAM:

LU:SC:PV:AM:
LUAM:			Factorized self and return row pivoting. Ready for use with different b vectors.
LU:SC:PV:		Scale and pivot b vector, then forward and back substitute with LU for x.</body>
</comment>

<class>
<name>StMFullMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMRowTypeMatrix</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSparseMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMRowTypeMatrix</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMSparseMatrix</class-id>
<body>SparseMatrix contains StMIdentityDictionary's.</body>
</comment>

<shared-variable>
<name>OfFloat</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMStableStartingBDF</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMStableBackwardDifference</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMNewtonRaphsonError</name>
<environment>StCAD.StMath</environment>
<super>Core.Error</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMaximumIterationError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMNewtonRaphsonError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMWrongConvergenceError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMNewtonRaphsonError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSolver</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>system direction </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMIntegratorInterface</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegrator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>tout hout hmin hmax tstart tend integrator </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMBasicIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegrator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>istep iTry maxTry tpast t tnew h hnew order orderNew orderMax opBDF continue </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMBasicDAEIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBasicIntegrator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>y ydot dy ypast ydotpast aF pFpy pFpydot alp aG extrapolator newtonRaphson corAbsTol corRelTol corOK integAbsTol integRelTol truncError </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMBasicDAEIntegrator</class-id>
<body>Numerical Solutions of Initial Value Problems in Differential Algebraic Equations by K.E. Brenan et el.

Solves the DAE
	F(t,y,ydot) = 0
	y(t0) = y0
	ydot(t0) = ydot0

BDF formula
	ydot(t) = alp*y(t) + alp1*y(t - h) + ... = alp*y(t) + bet.

Substitute in DAE
	F(t,y,alp*y + bet) = 0

Use Newton-Raphson
	[pFpy + alp*pFpydot]dy = -F
	[G]dy = -F
	ynew = y + dy

Possible use:
aMbDSystem &lt;&gt; aStMDAEIntegrator &lt;&gt; aStMBasicDAEIntegrator
system := aStMDAEIntegrator.
aStMBasicDAEIntegrator assumes smooth DAE. Does pure integration of DAE.
aStMDAEIntegrator handles output, step size restrictions, discontinuity checking, restarting of aStMBasicDAEIntegrator.
aMbDSystem just provides the states and derived states upon request by aStMDAEIntegrator and aStMBasicDAEIntegrator.
'system' provides F, pFpy, pFpydot, y0, ydot0 upon request.
'system' updates with y and ydot when told to do so.
aStMBasicDAEIntegrator stores past y's. 'system' does not need to store past values.
aStMBasicDAEIntegrator will do predictor step. 'system' does not need to do that.
Make aStMBasicDAEIntegrator very general.

</body>
</comment>

<class>
<name>StMNormalBasicDAEIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBasicDAEIntegrator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>opBDFhigher </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMStartingBasicDAEIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBasicDAEIntegrator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>startingBDF </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMDAECorrector2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVectorNewtonRaphson2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMDiagonalMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>OfFloatTimesFour</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMUnits</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>time mass aJ length angle velocity omega acceleration alpha force torque </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>Meters</name>
<environment>StCAD.StMath.StMUnits</environment>
<private>false</private>
<constant>false</constant>
<category>dimensions</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>Newtons</name>
<environment>StCAD.StMath.StMUnits</environment>
<private>false</private>
<constant>false</constant>
<category>dimensions</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<shared-variable>
<name>Seconds</name>
<environment>StCAD.StMath.StMUnits</environment>
<private>false</private>
<constant>false</constant>
<category>dimensions</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMScalarNewtonRaphson2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMNewtonRaphson2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>Kilograms</name>
<environment>StCAD.StMath.StMUnits</environment>
<private>false</private>
<constant>false</constant>
<category>dimensions</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMSparseVector</name>
<environment>StCAD.StMath</environment>
<super>Core.IdentityDictionary</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>fullsize </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySparse</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMSparseVector</class-id>
<body>Used by SparseMatrix. The second dimension size (size2) is stored in SparseMatrix and not by individual IdentityDictionarys.</body>
</comment>

<class>
<name>StMSparseRow</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSparseVector</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySparse</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>Exception</name>
<environment>StCAD.StMath</environment>
<super>Core.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>SingularMatrixError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>IntegratorError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>IntegratorStoppingNotification</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>TooSmallStepSizeError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.IntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>DiscontinuityError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.IntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>TooManyTriesError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.IntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>NewtonRaphsonError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>WrongConvergenceError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.NewtonRaphsonError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>MaximumIterationError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.NewtonRaphsonError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>SymbolicFunctionError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>ArgumentNumberError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.SymbolicFunctionError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>IntegratorStoppingError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.IntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSymbolic</name>
<environment>StCAD.StMath</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>UserFunction</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSymbolic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.UserFunction</class-id>
<body>CAD user units
The CAD user defines units for time, mass, aJ, length, angle, velocity, omega, acceleration, alpha, force, torque. Internally, GEO stores everything in SI units. We want to store all user inputs as formulas in text form so that user inputs are repeatable and not mutated by numerical errors. We also want to store past formulas for possible reuse or parametric study. 

What happens when the CAD user decided to change his units? 
We modify the formulas symbolically by the conversion factors and save the previous formulas.

What must a formula store?
A formula must store the text of the formula, its own unit, units for the functions and variables in the formula, past formulas and its container.


Instance Variables:
</body>
</comment>

<class>
<name>UserFunctionText</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.UserFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>funcText </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>UserFunctionSet</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.UserFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>parent current functions </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>BasicUserFunction</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.UserFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>funcText myUnit units </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMVariable</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSymbolic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>name value </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMVariable</class-id>
<body>Abstract class</body>
</comment>

<class>
<name>StMDependentVariable</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>x </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMDependentVariable</class-id>
<body>The dependent variable is an unknown function of its argument x.</body>
</comment>

<class>
<name>StMDifferentiatedVariable</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMDependentVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>wrts </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id>
<body>x is the variable to be differentiated.
wrt := 'with respect to'.

Instance Variables:

wrt	&lt;OrderedCollection&gt;	stores the differential variables in order of differentiation use.</body>
</comment>

<class>
<name>StMFunction</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSymbolic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFunction_cArg</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>terms </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFFT</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xs ys </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMFFT</class-id>
<body>Based on Numerical Recipes in Fortran.

Instance Variables:
	data	&lt;Object&gt;	description of data

</body>
</comment>

<class>
<name>StMFunctionX</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>x </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMExp</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFunctionXcParameter</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMArcTan</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMTan</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLg</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMNegative</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMPolynomial</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXcParameter</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>coeffs </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLn</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFunctionFromData</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXcParameter</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xvalue xs ys </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMInverseOfSpectralDensity</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionFromData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>deriveOrder nfreq freqMax freqScale densityScale seed spline </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFunctionXY</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>x y </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMPower</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXY</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMArcTan2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXY</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSin</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMProduct</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction_cArg</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGeneralSpline</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionFromData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>derivs degree index delta </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMGeneralSpline</class-id>
<body>StMGeneralSpline is a general spline of ys vs xs.
xs is a series of scalars.
ys is a series of vectors.
Note: even degree splines cannot be closed.

Instance Variables:
	degree	&lt;SmallInteger&gt;	degree of polynomial used.
	delta	&lt;Double&gt;	least positive value of (x - xs(i)).
	derivs	&lt;StMFullMatrix&gt;	each row is #(y dy/dx and higher derivatives) at xs(i).
	index	&lt;SmallInteger&gt;	same as i.

</body>
</comment>

<class>
<name>StMZeroDegreeSpline</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGeneralSpline</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMTestingGeneralSpline</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGeneralSpline</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMPiecewiseFunction</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXcParameter</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>functions transitions </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id>
<body>PiecewiseFunction.
The piecewise functions must reference the same x so that everything is consistent. Otherwise the value returned will not be correct when the x's are changed independently.

Instance Variables:

x	&lt;StMArgumentHolder&gt;	The holder is used in functions so that change is argument is reflected in functions.
functions	&lt;OrderedCollection&gt;	func1, func2, .., funcn.
transitions	&lt;OrderedCollection&gt;	-inf &lt; x1 &lt; x2 &lt; x3 ...&lt; inf.

When 
	(x1 &lt;= keyFunction &lt; x2) 
then 
	function := functions at: 2.

To get 
	(x1 &lt;= keyFunction &lt;= x2), 
use 
	(x1 &lt;= keyFunction &lt; x2+) 
where
	x2+ :=  x2 * (1.0d + machinePrecision).
</body>
</comment>

<class>
<name>StMSmoothAbs</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMPiecewiseFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMSmoothAbs</class-id>
<body>SmoothAbs fits a parabola near the origin (-epsilon &lt; x &lt; epsilon) to avoid discontinuous first derivative.
f(x) = |x| 				x &lt; -epsilon, x &gt; epsilon.
f(x) = a + c*x*x.		-epsilon &lt; x &lt; epsilon
a + c*eps*eps = eps
2*c*eps = 1
c = 1/(2*eps)
a = eps - (eps/2) = eps/2

Instance Variables:

epsilon	&lt;StMConstant&gt;	f(x) = a + c*x*x.		-epsilon &lt; x &lt; epsilon</body>
</comment>

<class>
<name>StMSmoothStep</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMPiecewiseFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSmoothSineStep</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSmoothStep</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMSmoothSineStep</class-id>
<body>f(x) = 0								x &lt; x1
f(x) = c + Asin(ome*x + phi)		x1 &lt;= x &lt; x2
f(x) = 0								x2 &lt;= x

c + A*sin(ome*x1 + phi) = y1
c + A*sin(ome*x2 + phi) = y2
A*ome*cos(ome*x1 + phi) = 0
A*ome*cos(ome*x2 + phi) = 0

ome*x1 + phi = -pi/2
ome*x2 + phi = +pi/2
ome = pi/(x2 - x1)
phi = pi/2 - pi*x2/(x2-x1) = pi*(x2 - x1 - 2*x2)/2*(x2 - x1) = pi*(x1 + x2)/2*(x1 - x2)
c - A = y1
c + A = y2
c = (y1 + y2)/2
A = (y2 - y1)/2

Instance Variables:

sineFunction	&lt;ClassOfVariable&gt;	description of variable's function</body>
</comment>

<class>
<name>StMSmoothCubicStep</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSmoothStep</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFourierTransform</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFFT</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>delta </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMFourierTransform</class-id>
<body>FFT does not account for step size, delta. Fourier Transform does.
Given f(t), the Fourier Tranform F(f)
F(f) := delta*FFT(f(t)).
f(t) := FFT(F(f))/(N*delta)

Instance Variables:
	delta	&lt;Object&gt;	description of delta

</body>
</comment>

<class>
<name>StMAbs</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLeastSquaresFit</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionFromData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xOffset </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLeastSquaresFitPolynomial</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLeastSquaresFit</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>order polynomial </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSqrt</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMIndependentVariable</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMIndependentVariable</class-id>
<body>The independent variable is assigned the value of its argument x.</body>
</comment>

<class>
<name>StMParameter</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIndependentVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMParameter</class-id>
<body>The parameter is a constant variable.</body>
</comment>

<class>
<name>StMTime</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIndependentVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMExpressionXY</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionXY</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>expression </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMStep</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMPiecewiseFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMZeroMatrix</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSpecialMatrix</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>nrow ncol </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<shared-variable>
<name>FloatOnePlus4Epsilon</name>
<environment>StCAD.StMath.StMMachineAccuracy</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xMath</package>
</attributes>
</shared-variable>

<class>
<name>StMExpressionX</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>expression </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMNonlinearEquationSolver2</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSolver</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>n vars eqns jacobian </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathNewtonRaphson</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMDifferentiatedGeneralSpline</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGeneralSpline</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>derivativeOrder </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMBasisVector</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVerySparseVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>basisNumber </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMBasisRow</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBasisVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMBasisRow</class-id>
<body>See BasisColumn.</body>
</comment>

<class>
<name>StMBasisColumn</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBasisVector</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySpecial</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMBasisColumn</class-id>
<body>All elements are zeros except for one element which is unity.</body>
</comment>

<class>
<name>StMSum</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunction_cArg</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMSparseColumn</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSparseVector</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArraySparse</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMDAEIntegrator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegratorInterface</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>neqn ncon </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMConstant</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMVariable</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMCos</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFunctionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathFunctionSymbolic</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMStartingBDF</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMBackwardDifference</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMIntegratorError</name>
<environment>StCAD.StMath</environment>
<super>Core.Error</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMDiscontinuityError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMTooManyTriesError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMTooSmallStepSizeError</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMIntegratorError</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathIntegrator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMFullVector</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMFullVector</class-id>
<body>Stores doubles only.</body>
</comment>

<class>
<name>StMFullRow</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFullVector</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMatrixSolver3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMSolver</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>m n matrixA answerX rightHandSideB rowOrder colOrder rowScalings pivotValues singularPivotTolerance millisecondsToRun </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id>
<body>Abstract class of all linear equations solvers.

Instance Variables:

m	&lt;Integer&gt;	row size of matrix.
n	&lt;Integer&gt;	column size of matrix.
matrixA	&lt;StMRowTypeMatrix&gt;	a kind of row type matrix.
answerX	&lt;StMFullColumn&gt;	solution.
rightHandSideB	&lt;StMFullColumn&gt;	right hand side vector.
rowOrder	&lt;StMArray&gt;	given row position as index, answer the original matrix row number.
colOrder	&lt;StMArray&gt;	given column position as index, answer the original matrix column number.
rowScalings	&lt;StMFullColumn&gt;	scaling factors to normalize each row so aij &lt;= 1.0d.
pivotValues	&lt;StMFullColumn&gt;	values of pivots used.
singularPivotTolerance	&lt;Double&gt;	
millisecondsToRun	&lt;Integer&gt;	</body>
</comment>

<class>
<name>StMMatrixGaussElimination3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixSolver3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGESpMat3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixGaussElimination3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markowitzPivotRowCount markowitzPivotColCount privateIndicesOfNonZerosInPivotRow rowPositionsOfNonZerosInPivotColumn </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMGESpMat3</class-id>
<body>Sparse matrix solvers.

Instance Variables:

markowitzPivotRowCount	&lt;Integer&gt;	number of non zeros in row minus one.
markowitzPivotColCount	&lt;Integer&gt;	number of non zeros in column minus one.
privateIndicesOfNonZerosInPivotRow	&lt;OrderedCollection&gt;	depends on implementation of IdentityDictionary.
rowPositionsOfNonZerosInPivotColumn	&lt;OrderedCollection&gt;	</body>
</comment>

<class>
<name>StMGESpMatFullPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGESpMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>positionsOfOriginalCols rowPositionsOfNonZerosInColumns </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMGESpMatFullPv3</class-id>
<body>Full Pivoting.

Instance Variables:

positionsOfOriginalCols	&lt;StMArray&gt;	given an original column number as index, answer the current column position.
rowPositionsOfNonZerosInColumns	&lt;StMArray of OrderedCollection&gt;	</body>
</comment>

<class>
<name>StMGESpMatParPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGESpMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGESpMatParPvMarko3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGESpMatParPv3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGESpMatParPvMarkoFast3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGESpMatParPvMarko3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGEFullMat3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixGaussElimination3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGEFullMatFullPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGEFullMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGESpMatParPvPrecise3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGESpMatParPv3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMGEFullMatParPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMGEFullMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMatrixDecomposition3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixSolver3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMatrixCroutDecomposition3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixDecomposition3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMCroutFullMat3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixCroutDecomposition3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMCroutFullMatParPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMCroutFullMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMMatrixLDU3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixDecomposition3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUSpMat3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixLDU3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>matrixL matrixD matrixU markowitzPivotRowCount markowitzPivotColCount privateIndicesOfNonZerosInPivotRow rowPositionsOfNonZerosInPivotColumn </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUFullMat3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMMatrixLDU3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUFullMatParPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLDUFullMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUSpMatParPv3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLDUSpMat3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUSpMatParPvPrecise3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLDUSpMatParPv3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMLDUSpMatParPvMarko3</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMLDUSpMatParPv3</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathMatrixSolver</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMInterpolator</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMExtrapolator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathDifferenceOperator</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMInterpolator</class-id>
<body>Interpolation has the same formulation as Extrapolation.
Only its use is different.
Extrapolation evaluates at a time outside the intervals of the timeNodes.
Interpolation evaluates at a time inside the intervals of the timeNodes.</body>
</comment>

<class>
<name>StMFullColumn</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFullVector</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerArray</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMFullColumn</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StMath.StMEulerArray</class-id>
<body>Subclasses encapsulate the behavior of Euler angles and Euler parameters.</body>
</comment>

<class>
<name>StMEulerAnglesDDot</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>aEulerAnglesDot cAddot aAddot alpF alpf </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerAngles</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>rotOrder cA aA </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerAnglesDot</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>aEulerAngles cAdot aAdot omeF omef </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerParametersDot</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>qE aAdot aBdot aCdot </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerParametersDDot</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>qEdot aAddot aBddot aCddot </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<class>
<name>StMEulerParameters</name>
<environment>StCAD.StMath</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>aA aB aC </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StMathArray</category>
<attributes>
<package>xMath</package>
</attributes>
</class>

<methods>
<class-id>Core.Object</class-id> <category>StMath</category>

<body package="xMath" selector="isReal">isReal
	"Answer whether the receiver is a Real number. This 
	means essentially that it's an instance of a subclass of 
	Number. Since many mathematical operations in the 
	system are designed only to work with the Real numbers, 
	it's convenient to be able to test for this property."

	^false</body>

<body package="Kernel-Objects" selector="isSymbolic">isSymbolic
	^false</body>

<body package="xMath" selector="printForExport">printForExport
	^self printString</body>

<body package="xMath" selector="raiseTranscript">raiseTranscript
	| window |
	ScheduledControllers scheduledControllers
		do: 
			[:controller | 
			window := controller view.
			('VisualWorks*' match: window label)
				ifTrue: [window raise]]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>documentation</category>

<body package="xMath" selector="readMe">readMe
	"StMath is a set of math objects that I have derived from a motion simulation program. It is not 
	intended to be comprehensive, but I believe it is suitable for engineering type applications and I am 
	happy to contribute it to the general Smalltalk community. It has Linear Algebra, Newton-Raphson, 
	numerical solution of Ordinary Differential Equations (ODE) and Differential Algebraic Equations 
	(DAE), and some Symbolic Math with Symbolic Differentiation. The Symbolic Math works with the 
	Newton-Raphson and solution of ODE and DAE. 
	
	To learn to use StMath, run the examples in StMathHelp class methods. I will add more 
	documentation and capabilities based on feedback from users. 
	
	StMath was developed in VisualWorks 3.0 NT but it should run on all versions of VisualWorks. 
	Porting to other flavors of Smalltalk would require reimplementing StMSparseVector which is 
	dependent to VisualWorks IdentityDictionary. 
	
	Download from: 
	http://www.askoh.com/stcad
	
	Thanks for your interest. 
	
	Sincerely, 
	Aik-Siong Koh 
	askoh@alumni.princeton.edu 
	"

	^self commentOnly</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleFullColumn</category>

<body package="xMath" selector="exampleFullColumn1">exampleFullColumn1
	"self halt. self exampleFullColumn1."

	| n vector |
	n := 10.
	vector := StMFullColumn new: n.
	vector size = n ifFalse: [self error: 'Check this.'].
	vector nrow = n ifFalse: [self error: 'Check this.'].
	vector ncol = 1 ifFalse: [self error: 'Check this.'].
	vector numberOfElements = n ifFalse: [self error: 'Check this.'].
	1 to: n do: [:i | vector at: i put: i asDouble].
	vector maxElement = n asDouble ifFalse: [self error: 'Check this.'].
	vector minAndMaxValues = (Array with: 1 with: n) ifFalse: [self error: 'Check this.'].
	vector sumOfElements = (vector inject: 0.0d into: [:sum :element | sum + element]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector inject: 0.0d into: [:ssq :element | ssq + (element * element)]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	vector rootMeanSquare = (vector sumOfSquares / n) sqrt ifFalse: [self error: 'Check this.'].
	vector length = (vector normL: 2) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullColumn2">exampleFullColumn2
	"self halt. self exampleFullColumn2."

	| vector vector2 vector3 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	(vector3 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector at: 1.
	vector2 = vector negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullColumn3">exampleFullColumn3
	"self halt. self exampleFullColumn3."

	| vector vector2 vector3 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 plusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfPlusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d plusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d plusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d plusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 minusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfMinusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d minusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d minusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d minusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullColumn4">exampleFullColumn4
	"self halt. self exampleFullColumn4."

	| vector vector2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 plusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 0.0d plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d plusFullColumn: vector times: -1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 minusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 2.0d minusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d minusFullColumn: vector times: 1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullColumn4a">exampleFullColumn4a
	"self halt. self exampleFullColumn4a."

	| vector vector2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := vector * 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector * 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 + vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 + (vector * 0.0d).
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 + (vector * 1.0d).
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 * 0.0d + vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 * 1.0d + (vector * -1.0d).
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 - vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 - (vector * 0.0d).
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 - (vector * -1.0d).
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 * 2.0d - vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 * 1.0d - (vector * 1.0d).
	vector2 isZero ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullColumn5">exampleFullColumn5
	"self halt. self exampleFullColumn5."

	| vector vector2 answer1 answer2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	vector2 := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	answer1 := vector2 timesFullColumn: vector.
	answer1 := vector2 timesFullRow: vector transpose.
	answer2 := vector2 timesTransposeFullColumn: vector.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer1 := vector2 transpose timesFullColumn: vector2.
	answer2 := vector2 transposeTimesFullColumn: vector2.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer1 := vector2 transpose timesFullRow: vector transpose</body>

<body package="xMath" selector="exampleFullColumn6">exampleFullColumn6
	"self halt. self exampleFullColumn6."

	| vector matrix answer1 answer2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := vector timesFullMatrix: matrix.
	answer2 := (matrix transpose timesFullRow: vector transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (matrix transpose timesTransposeFullColumn: vector) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer1 := vector transpose timesFullMatrix: matrix transpose.
	answer2 := (matrix timesFullColumn: vector) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := vector transpose timesTransposeFullMatrix: matrix.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix := StMFullMatrix newWithElements: #(#(11.0d) #(21.0d) #(31.0d) #(41.0d)).
	answer1 := vector timesFullMatrix: matrix transpose.
	answer2 := vector timesTransposeFullMatrix: matrix.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := vector transpose timesFullMatrix: matrix.
	answer2 := vector transposeTimesFullMatrix: matrix.
	answer1 = answer2 ifFalse: [self halt: 'Check this.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleFullRow</category>

<body package="xMath" selector="exampleFullRow1">exampleFullRow1
	"self halt. self exampleFullRow1."

	| n vector |
	n := 10.
	vector := StMFullRow new: n.
	vector size = n ifFalse: [self error: 'Check this.'].
	vector nrow = 1 ifFalse: [self error: 'Check this.'].
	vector ncol = n ifFalse: [self error: 'Check this.'].
	vector numberOfElements = n ifFalse: [self error: 'Check this.'].
	1 to: n do: [:i | vector at: i put: i asDouble].
	vector maxElement = n asDouble ifFalse: [self error: 'Check this.'].
	vector minAndMaxValues = (Array with: 1 with: n) ifFalse: [self error: 'Check this.'].
	vector sumOfElements = (vector inject: 0.0d into: [:sum :element | sum + element]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector inject: 0.0d into: [:ssq :element | ssq + (element * element)]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	vector rootMeanSquare = (vector sumOfSquares / n) sqrt ifFalse: [self error: 'Check this.'].
	vector length = (vector normL: 2) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullRow2">exampleFullRow2
	"self halt. self exampleFullRow2."

	| vector vector2 vector3 |
	vector := StMFullRow newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullRow new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	(vector3 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullRow: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullRow: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullRow: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullRow: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullRow: vector at: 1.
	vector2 = vector negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullRow3">exampleFullRow3
	"self halt. self exampleFullRow3."

	| vector vector2 vector3 |
	vector := StMFullRow newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullRow new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 plusFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfPlusFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d plusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d plusFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d plusFullRow: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 minusFullRow: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfMinusFullRow: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d minusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d minusFullRow: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d minusFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullRow4">exampleFullRow4
	"self halt. self exampleFullRow4."

	| vector vector2 |
	vector := StMFullRow newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 plusFullRow: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 0.0d plusFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d plusFullRow: vector times: -1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullRow: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullRow: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 minusFullRow: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 2.0d minusFullRow: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d minusFullRow: vector times: 1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleFullMatrix</category>

<body package="xMath" selector="exampleFullMatrix1">exampleFullMatrix1
	"self halt. self exampleFullMatrix1."

	| m n matrix |
	m := 5.
	n := 8.
	matrix := StMFullMatrix new: m by: n.
	matrix size = m ifFalse: [self error: 'Check this.'].
	matrix nrow = m ifFalse: [self error: 'Check this.'].
	matrix ncol = n ifFalse: [self error: 'Check this.'].
	matrix numberOfElements = (m * n) ifFalse: [self error: 'Check this.'].
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix maxElement = (m * 10 + n) asDouble ifFalse: [self error: 'Check this.'].
	matrix minAndMaxValues = (Array with: 11 with: m * 10 + n) ifFalse: [self error: 'Check this.'].
	matrix sumOfElements = (matrix inject: 0.0d into: [:sum :row | sum + row sumOfElements]) ifFalse: [self error: 'Check this.'].
	matrix sumOfSquares = (matrix inject: 0.0d into: [:ssq :row | ssq + row sumOfSquares]) ifFalse: [self error: 'Check this.'].
	matrix sumOfSquares = (matrix sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	matrix rootMeanSquare = (matrix sumOfSquares / (m * n)) sqrt ifFalse: [self error: 'Check this.'].
	matrix length = matrix sumOfSquares sqrt ifFalse: [self error: 'Check this.'].
	matrix rowSumNorm = (matrix at: m) sumOfAbsElements ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix2">exampleFullMatrix2
	"self halt. self exampleFullMatrix2."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMFullMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	matrix2 := matrix copy.
	(matrix2 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 plusFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfPlusFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfPlusFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 minusFullMatrix: matrix.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfMinusFullMatrix: matrix.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfMinusFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix2a">exampleFullMatrix2a
	"self halt. self exampleFullMatrix2a."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMFullMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	matrix2 := matrix copy.
	(matrix2 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equal: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 plusFullMatrix: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfPlus: matrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfPlusFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 minusFullMatrix: matrix.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfMinus: matrix.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfMinusFullMatrix: matrix at: 1 and: 1.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix3">exampleFullMatrix3
	"self halt. self exampleFullMatrix3."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMFullMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 equalFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 plusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 plusFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfPlusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfPlusFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfTimes: 1.0d plusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfTimes: 1.0d plusFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfTimes: 2.0d plusFullMatrix: matrix times: -1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 minusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 minusFullMatrix: matrix times: -1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfMinusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfMinusFullMatrix: matrix times: -1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 equalSelfTimes: 1.0d minusFullMatrix: matrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfTimes: 1.0d minusFullMatrix: matrix times: -1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 equalSelfTimes: 2.0d minusFullMatrix: matrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix3a">exampleFullMatrix3a
	"self halt. self exampleFullMatrix3a."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMFullMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 := matrix plusFullMatrix: matrix.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix plusFullMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d plusFullMatrix: matrix.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d plusFullMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix minusFullMatrix: matrix.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix minusFullMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d minusFullMatrix: matrix.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d minusFullMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix3b">exampleFullMatrix3b
	"self halt. self exampleFullMatrix3b."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMFullMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix
				at: i
				and: j
				put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 := matrix + matrix.
	matrix2 = (matrix * 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix + (matrix * 1.0d).
	matrix2 = (matrix * 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix * 1.0d + matrix.
	matrix2 = (matrix * 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix * 1.0d + (matrix * 1.0d).
	matrix2 = (matrix * 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix - matrix.
	matrix2 = (matrix * 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix - (matrix * 1.0d).
	matrix2 = (matrix * 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix * 1.0d - matrix.
	matrix2 = (matrix * 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix * 1.0d - (matrix * 1.0d).
	matrix2 = (matrix * 0.0d) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix4">exampleFullMatrix4
	"self halt. self exampleFullMatrix4."

	| vector matrix answer1 answer2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesFullColumn: vector.
	answer2 := (vector transpose timesFullMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (vector transpose timesTransposeFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d) #(21.0d) #(31.0d) #(41.0d)).
	answer1 := matrix timesFullRow: vector transpose.
	answer2 := (vector timesFullMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (vector timesTransposeFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix transpose timesFullColumn: vector.
	answer2 := (vector transpose timesFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (vector transposeTimesFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := matrix transpose timesFullRow: vector transpose.
	answer2 := (vector timesFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix5">exampleFullMatrix5
	"self halt. self exampleFullMatrix5."

	| matrix matrix2 answer1 answer2 |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	answer1 := matrix timesFullMatrix: matrix2.
	answer2 := (matrix2 transpose timesFullMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (matrix2 transpose timesTransposeFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesFullMatrix: matrix2 transpose.
	answer2 := (matrix2 timesFullMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix timesTransposeFullMatrix: matrix2.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer1 := matrix transpose timesFullMatrix: matrix2.
	answer2 := (matrix2 transpose timesFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix transposeTimesFullMatrix: matrix2.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	answer1 := matrix transpose timesFullMatrix: matrix2 transpose.
	answer2 := (matrix2 timesFullMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix transposeTimesFullMatrix: matrix2 transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.']</body>

<body package="xMath" selector="exampleFullMatrix6">exampleFullMatrix6
	"self halt. self exampleFullMatrix6."

	| vector matrix |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMFullMatrix new: 5 by: 5.
	matrix at: 1 and: 1 putFullColumn: vector.
	matrix at: 1 and: 2 putFullColumn: vector.
	(matrix fullColumn: 1) = (matrix fullColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix at: 1 and: 1 putFullRow: vector transpose.
	matrix at: 2 and: 1 putFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 plusFullColumn: vector.
	matrix at: 1 and: 2 plusFullColumn: vector.
	(matrix fullColumn: 1) = (matrix fullColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 plusFullRow: vector transpose.
	matrix at: 2 and: 1 plusFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 minusFullColumn: vector.
	matrix at: 1 and: 2 minusFullColumn: vector.
	(matrix fullColumn: 1) = (matrix fullColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 minusFullRow: vector transpose.
	matrix at: 2 and: 1 minusFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleSparseRow</category>

<body package="xMath" selector="exampleSparseRow1">exampleSparseRow1
	"self halt. self exampleSparseRow1."

	| n vector |
	n := 10. self halt.
	vector := StMSparseRow new: n.
"	vector size = n ifFalse: [self error: 'Check this.']."
	vector nrow = 1 ifFalse: [self error: 'Check this.'].
	vector ncol = n ifFalse: [self error: 'Check this.'].
	vector numberOfElements = n ifFalse: [self error: 'Check this.'].
	1 to: n do: [:i | vector at: i put: i asDouble].
	vector maxElement = n asDouble ifFalse: [self error: 'Check this.'].
	vector minAndMaxValues = (Array with: 1 with: n) ifFalse: [self error: 'Check this.'].
	vector sumOfElements = (vector inject: 0.0d into: [:sum :element | sum + element]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector inject: 0.0d into: [:ssq :element | ssq + (element * element)]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	vector rootMeanSquare = (vector sumOfSquares / n) sqrt ifFalse: [self error: 'Check this.'].
	vector length = (vector normL: 2) ifFalse: [self error: 'Check this.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleSparseMatrix</category>

<body package="xMath" selector="exampleSparseMatrix1">exampleSparseMatrix1
	"self halt. self exampleSparseMatrix1."

	| m n matrix |
	m := 5.
	n := 8.
	matrix := StMSparseMatrix new: m by: n.
	matrix size = m ifFalse: [self error: 'Check this.'].
	matrix nrow = m ifFalse: [self error: 'Check this.'].
	matrix ncol = n ifFalse: [self error: 'Check this.'].
	matrix numberOfElements = (m * n) ifFalse: [self error: 'Check this.'].
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix maxElement = (m * 10 + n) asDouble ifFalse: [self error: 'Check this.'].
	matrix minAndMaxValues = (Array with: 11 with: m * 10 + n) ifFalse: [self error: 'Check this.'].
	matrix sumOfElements = (matrix inject: 0.0d into: [:sum :row | sum + row sumOfElements]) ifFalse: [self error: 'Check this.'].
	matrix sumOfSquares = (matrix inject: 0.0d into: [:ssq :row | ssq + row sumOfSquares]) ifFalse: [self error: 'Check this.'].
	matrix sumOfSquares = (matrix sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	matrix rootMeanSquare = (matrix sumOfSquares / (m * n)) sqrt ifFalse: [self error: 'Check this.'].
	matrix length = matrix sumOfSquares sqrt ifFalse: [self error: 'Check this.'].
	matrix rowSumNorm = (matrix at: m) sumOfAbsElements ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix2">exampleSparseMatrix2
	"self halt. self exampleSparseMatrix2."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMSparseMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	matrix2 := matrix copy.
	(matrix2 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix asFullMatrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 plusFullMatrix: matrix asFullMatrix.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 minusFullMatrix: matrix asFullMatrix.
	matrix2 = matrix negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix3">exampleSparseMatrix3
	"self halt. self exampleSparseMatrix3."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMSparseMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix asFullMatrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 putFullMatrix: matrix asFullMatrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 plusFullMatrix: matrix asFullMatrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 plusFullMatrix: matrix asFullMatrix times: 1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 zeroSelf.
	matrix2 at: 1 and: 1 minusFullMatrix: matrix asFullMatrix times: 0.0d.
	matrix2 isZero ifFalse: [self error: 'Check this.'].
	matrix2 at: 1 and: 1 minusFullMatrix: matrix asFullMatrix times: -1.0d.
	matrix2 = matrix ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix3a">exampleSparseMatrix3a
	"self halt. self exampleSparseMatrix3a."

	| m n matrix matrix2 |
	m := 4.
	n := 4.
	matrix := StMSparseMatrix new: m by: n.
	1 to: m do: [:i | 1 to: n do: [:j | matrix at: i and: j put: (i * 10 + j) asDouble]].
	matrix2 := matrix copy.
	matrix2 = matrix ifFalse: [self error: 'Check this.'].
	matrix2 := matrix plusSparseMatrix: matrix.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix plusSparseMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d plusSparseMatrix: matrix.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d plusSparseMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 2.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix minusSparseMatrix: matrix.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix minusSparseMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d minusSparseMatrix: matrix.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.'].
	matrix2 := matrix times: 1.0d minusSparseMatrix: matrix times: 1.0d.
	matrix2 = (matrix times: 0.0d) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix4">exampleSparseMatrix4
	"self halt. self exampleSparseMatrix4."

	| vector matrix answer1 answer2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesFullColumn: vector.
	answer2 := (vector transpose timesSparseMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (vector transpose timesTransposeSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMSparseMatrix newWithElements: #(#(11.0d) #(21.0d) #(31.0d) #(41.0d)).
	answer1 := matrix timesFullRow: vector transpose.
	answer2 := (vector timesSparseMatrix: matrix transpose) transpose.
	answer1 = answer2 asFullMatrix ifFalse: [self halt: 'Check this.'].
	answer2 := (vector timesTransposeSparseMatrix: matrix) transpose.
	answer1 = answer2 asFullMatrix ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix transpose timesFullColumn: vector.
	answer2 := (vector transpose timesSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (vector transposeTimesSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := matrix transpose timesFullRow: vector transpose.
	answer2 := (vector timesSparseMatrix: matrix) transpose.
	answer1 = answer2 asFullMatrix ifFalse: [self halt: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix5">exampleSparseMatrix5
	"self halt. self exampleSparseMatrix5."

	| matrix matrix2 answer1 answer2 |
	matrix := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	matrix2 := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	answer1 := matrix timesSparseMatrix: matrix2.
	answer2 := (matrix2 transpose timesSparseMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := (matrix2 transpose timesTransposeSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix2 := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesSparseMatrix: matrix2 transpose.
	answer2 := (matrix2 timesSparseMatrix: matrix transpose) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix timesTransposeSparseMatrix: matrix2.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer1 := matrix transpose timesSparseMatrix: matrix2.
	answer2 := (matrix2 transpose timesSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix transposeTimesSparseMatrix: matrix2.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	matrix := StMSparseMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	answer1 := matrix transpose timesSparseMatrix: matrix2 transpose.
	answer2 := (matrix2 timesSparseMatrix: matrix) transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.'].
	answer2 := matrix transposeTimesSparseMatrix: matrix2 transpose.
	answer1 = answer2 ifFalse: [self halt: 'Check this.']</body>

<body package="xMath" selector="exampleSparseMatrix6">exampleSparseMatrix6
	"self halt. self exampleSparseMatrix6."

	| vector matrix |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMSparseMatrix new: 5 by: 5.
	matrix at: 1 and: 1 putFullColumn: vector.
	matrix at: 1 and: 2 putFullColumn: vector.
	(matrix sparseColumn: 1) = (matrix sparseColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix at: 1 and: 1 putFullRow: vector transpose.
	matrix at: 2 and: 1 putFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 plusFullColumn: vector.
	matrix at: 1 and: 2 plusFullColumn: vector.
	(matrix sparseColumn: 1) = (matrix sparseColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 plusFullRow: vector transpose.
	matrix at: 2 and: 1 plusFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 minusFullColumn: vector.
	matrix at: 1 and: 2 minusFullColumn: vector.
	(matrix sparseColumn: 1) = (matrix sparseColumn: 2) ifFalse: [self halt: 'Check this.'].
	matrix zeroSelf.
	matrix at: 1 and: 1 minusFullRow: vector transpose.
	matrix at: 2 and: 1 minusFullRow: vector transpose.
	(matrix row: 1) = (matrix row: 2) ifFalse: [self halt: 'Check this.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleMatrixSolver</category>

<body package="xMath" selector="exampleMatrixSolver1">exampleMatrixSolver1
	"This example tests the handling of a singular matrix."
	"self halt. self exampleMatrixSolver1."

	| aA b |
	aA := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	b := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver1a">exampleMatrixSolver1a
	"This example tests the handling of a singular matrix."
	"self halt. self exampleMatrixSolver1a."

	| aA b |
	aA := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	b := StMFullMatrix newWithElements: #(#(1.0d 2.0d) #(2.0d 4.0d) #(3.0d 6.0d) #(4.0d 8.0d)).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver2">exampleMatrixSolver2
	"self halt. self exampleMatrixSolver2."

	| aA b |
	aA := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 34.0d 34.0d) #(41.0d 42.0d 43.0d 45.0d)).
	b := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver2a">exampleMatrixSolver2a
	"self halt. self exampleMatrixSolver2a."

	| aA b |
	aA := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 34.0d 34.0d) #(41.0d 42.0d 43.0d 45.0d)).
	b := StMFullMatrix newWithElements: #(#(1.0d 2.0d) #(2.0d 4.0d) #(3.0d 6.0d) #(4.0d 8.0d)).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver3">exampleMatrixSolver3
	"self halt. self exampleMatrixSolver3."

	| aA b |
	aA := StMFullMatrix newWithElements: #(#(2.0d -5.0d 1.0d) #(-1.0d 3.0d -1.0d) #(3.0d -4.0d 2.0d)).
	b := StMFullColumn newWithElements: #(12.0d -8.0d 16.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver4">exampleMatrixSolver4
	"self halt. self exampleMatrixSolver4."

	| aA b |
	aA := StMFullMatrix newWithElements: #(
	#(0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d) 
	#(0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d)).
	b := StMFullColumn newWithElements: #(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver5">exampleMatrixSolver5
	"self halt. self exampleMatrixSolver5."

	| aA b |
	aA := StMFullMatrix newWithElements: #(
	#(1.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d) 
	#(0.0d 1.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d)).
	b := StMFullColumn newWithElements: #(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver6">exampleMatrixSolver6
	"self halt. self exampleMatrixSolver6."

	| aA b |
	aA := StMFullMatrix newWithElements: #(
	#(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 0.0d) 
	#(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d) 
	).
	b := StMFullColumn newWithElements: #(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver7">exampleMatrixSolver7
	"self halt. self exampleMatrixSolver7."

	| aA b |
	aA := StMFullMatrix newWithElements: #(
	#(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d) 
	).
	b := StMFullColumn newWithElements: #(1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="exampleMatrixSolver8">exampleMatrixSolver8
	"self halt. self exampleMatrixSolver8."

	| aA b |
	aA := StMFullMatrix newWithElements: #(

	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	#(1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d) 
	).
	b := StMFullColumn newWithElements: #(1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d).
	self testAllSolversWithMatrix: aA vector: b</body>

<body package="xMath" selector="testAllSolversWithMatrix:vector:">testAllSolversWithMatrix: aA vector: b 
	"
	| aA b | 
	aA := StMFullMatrix newWithElements: #(#(2.0d -5.0d 1.0d) #(-1.0d 3.0d -1.0d) #(3.0d -4.0d 2.0d)). 
	b := StMFullColumn newWithElements: #(12.0d -8.0d 16.0d). 
	self testAllSolversWithMatrix: aA vector: b. 
	"

	| fullA sparseA solverClassPrintString matA |
	ScheduledControllers scheduledControllers
		do: 
			[:controller | 
			| window |
			window := controller view.
			('VisualWorks*' match: window label)
				ifTrue: [window raise]].
	Transcript cr; cr; show: 'Testing all concrete subclasses of StMMatrixSolver3'.
	fullA := aA asFullMatrix.
	sparseA := aA asSparseMatrix.
	StMMatrixSolver3
		allSubclassesDo: 
			[:solverClass | 
			solverClassPrintString := solverClass printString.
			solverClass isAbstractClass not
				ifTrue: 
					[matA := ('*FullMat*' match: solverClassPrintString)
								ifTrue: [fullA]
								ifFalse: [sparseA].
					self
						testSolverClass: solverClass
						matrix: matA
						vector: b]]</body>

<body package="xMath" selector="testSolverClass:matrix:vector:">testSolverClass: solverClass matrix: aA vector: b 
	"
	| solverClass aA b | 
	solverClass := StMLDUSpMatParPvPrecise3. 
	aA := StMSparseMatrix newWithElements: #(#(2.0d -5.0d 1.0d) #(-1.0d 3.0d -1.0d) #(3.0d -4.0d 2.0d)). 
	b := StMFullColumn newWithElements: #(12.0d -8.0d 16.0d). 
	self testSolverClass: solverClass matrix: aA vector: b. 
	"

	| solver x error |
	solver := solverClass new.
	x := [solver
				solve: aA
				with: b
				saveOriginal: true]
				on: StMSingularMatrixError do: [:ex | ex return].
	x isNil
		ifTrue: [Transcript cr; show: solverClass printString , ' found a singular matrix.']
		ifFalse: 
			[error := (x isKindOf: StMFullMatrix)
						ifTrue: [(aA timesFullMatrix: x)
								minusFullMatrix: b]
						ifFalse: [(aA timesFullColumn: x)
								minusFullColumn: b].
			error conditionSelfWithTol: StMMachineAccuracy OfDouble * 9.
			error isZero ifFalse: [self halt: 'Check this.'].
			Transcript cr; show: solverClass printString , ' solved ok. ' , solver millisecondsToRun printString , ' ms.'].
	Transcript flush</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleSymbolicMath</category>

<body package="xMath" selector="exampleAbs">exampleAbs
	"self halt. self exampleAbs."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMAbs with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d ifFalse: [self halt: 'Check this.'].
	(func x: 1.0d) value = 1.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value = 1.0d ifFalse: [self halt: 'Check this.'].
	(func x: -1.0d) value = 1.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: -1.0d) value = -1.0d ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-1.0d to: 1.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (-1.0d to: 1.0d by: 0.1d)</body>

<body package="xMath" selector="exampleArcTan">exampleArcTan
	"self halt. self exampleArcTan."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMArcTan with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = (Double pi / 4) ifFalse: [self halt: 'Check this.'].
	deriv value = (1.0d / (1.0d + var value squared)) ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = (Double pi / 4) negated ifFalse: [self halt: 'Check this.'].
	deriv value = (1.0d / (1.0d + var value squared)) ifFalse: [self halt: 'Check this.'].
	(func x: 1.0d) value = (Double pi / 4) ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value = (1.0d / (1.0d + var value squared)) ifFalse: [self halt: 'Check this.'].
	(func x: -1.0d) value = (Double pi / 4) negated ifFalse: [self halt: 'Check this.'].
	(deriv x: -1.0d) value = (1.0d / (1.0d + var value squared)) ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-10.0d to: 10.0d by: 0.5d).
	deriv outputOn: 'dummy2.txt' interval: (-10.0d to: 10.0d by: 0.5d)</body>

<body package="xMath" selector="exampleCos">exampleCos
	"self halt. self exampleCos."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMCos with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d cos ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d sin ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = -1.0d cos ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d sin ifFalse: [self halt: 'Check this.'].
	(func x: 1.0d) value = 1.0d cos ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value = -1.0d sin ifFalse: [self halt: 'Check this.'].
	(func x: -1.0d) value = -1.0d cos ifFalse: [self halt: 'Check this.'].
	(deriv x: -1.0d) value = 1.0d sin ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-10.0d to: 10.0d by: 0.5d).
	deriv outputOn: 'dummy2.txt' interval: (-10.0d to: 10.0d by: 0.5d)</body>

<body package="xMath" selector="exampleExp">exampleExp
	"self halt. self exampleExp."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMExp with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d exp ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d exp ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = -1.0d exp ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d exp ifFalse: [self halt: 'Check this.'].
	(func x: 1.0d) value = 1.0d exp ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value = 1.0d exp ifFalse: [self halt: 'Check this.'].
	(func x: -1.0d) value = -1.0d exp ifFalse: [self halt: 'Check this.'].
	(deriv x: -1.0d) value = -1.0d exp ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-1.0d to: 1.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (-1.0d to: 1.0d by: 0.1d)</body>

<body package="xMath" selector="exampleGeneralSpline">exampleGeneralSpline
	"self halt. self exampleGeneralSpline."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMGeneralSpline
				with: var
				order: 3
				xs: #(1.0d 2.0d 3.0d 4.0d 5.0d 5.5d)
				ys: #(1.0d -1.0d -2.0d 1.0d 1.0d 1.5d).
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value.
	var value: 3.0d.
	func value = -2.0d ifFalse: [self halt: 'Check this.'].
	deriv value.
	(func x: 1.0d) value = 1.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value.
	(func x: 3.0d) value = -2.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: 3.0d) value.
	func outputOn: 'dummy.txt' interval: (0.0d to: 6.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (0.0d to: 6.0d by: 0.1d)</body>

<body package="xMath" selector="exampleGeneralSpline2">exampleGeneralSpline2
	"self halt. self exampleGeneralSpline2."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMGeneralSpline
				with: var
				order: 3
				xs: (StMArray newWithElements: #(1.0d 2.0d 3.0d 4.0d 5.0d 5.5d))
				ys: (StMArray newWithElements: #(#(1.0d -1.0d) #(2.0d -2.0d) #(2.5d -2.5d) #(3.0d -3.0d) #(2.0d -2.0d) #(1.0d -1.0d))).
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = (StMArray newWithElements: #(1.0d -1.0d)) ifFalse: [self halt: 'Check this.'].
	deriv value.
	var value: 3.0d.
	func value = (StMArray newWithElements: #(2.5d -2.5d)) ifFalse: [self halt: 'Check this.'].
	deriv value.
	(func x: 1.0d) value = (StMArray newWithElements: #(1.0d -1.0d)) ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value.
	(func x: 3.0d) value = (StMArray newWithElements: #(2.5d -2.5d)) ifFalse: [self halt: 'Check this.'].
	(deriv x: 3.0d) value.
	func outputOn: 'dummy.txt' interval: (0.0d to: 6.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (0.0d to: 6.0d by: 0.1d)</body>

<body package="xMath" selector="exampleLeastSquaresFitPolynomial">exampleLeastSquaresFitPolynomial
	"self halt. self exampleLeastSquaresFitPolynomial."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMLeastSquaresFitPolynomial
				with: var
				order: 2
				xs: (StMArray newWithElements: #(1.0d 2.0d 3.0d 4.0d 5.0d 5.5d))
				ys: (StMArray newWithElements: #(1.0d 4.0d 9.0d 16.0d 25.0d 30.25d)).
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value.
	var value: 3.0d.
	func value = 9.0d ifFalse: [self halt: 'Check this.'].
	deriv value.
	(func x: 1.0d) value = 1.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: 1.0d) value.
	(func x: 3.0d) value = 9.0d ifFalse: [self halt: 'Check this.'].
	(deriv x: 3.0d) value.
	func outputOn: 'dummy.txt' interval: (0.0d to: 6.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (0.0d to: 6.0d by: 0.1d)</body>

<body package="xMath" selector="exampleLg">exampleLg
	"self halt. self exampleLg."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMLg with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d log ifFalse: [self halt: 'Check this.'].
	(deriv value - 10.0d ln reciprocal) abs &lt; 1.0d-8 ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (0.01d to: 100.0d by: 1.0d)</body>

<body package="xMath" selector="exampleLn">exampleLn
	"self halt. self exampleLn."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMLn with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d ln ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d reciprocal ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (0.01d to: 100.0d by: 1.0d)</body>

<body package="xMath" selector="examplePolynomial">examplePolynomial
	"self halt. self examplePolynomial."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMPolynomial with: var coeffs: #(1.0d -1.0d -2.0d 1.0d).
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 0.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d ifFalse: [self halt: 'Check this.'].
	var value: 3.0d.
	func value = (1.0d + (-1.0d * 3.0d) + (-2.0d * 3.0d * 3.0d) + (1.0d * 3.0d * 3.0d * 3.0d)) ifFalse: [self halt: 'Check this.'].
	deriv value = (-1.0d + (-2.0d * 2.0d * 3.0d) + (1.0d * 3.0d * 3.0d * 3.0d)) ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-1.0d to: 1.0d by: 0.01d).
	deriv outputOn: 'dummy2.txt' interval: (-1.0d to: 1.0d by: 0.01d)</body>

<body package="xMath" selector="exampleSin">exampleSin
	"self halt. self exampleSin."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMSin with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d sin ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d cos ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = -1.0d sin ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d cos ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-10.0d to: 10.0d by: 0.5d)</body>

<body package="xMath" selector="exampleSmoothAbs">exampleSmoothAbs
	"self halt. self exampleSmoothAbs."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMSmoothAbs with: var epsilon: 0.1d.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = 1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-1.0d to: 1.0d by: 0.01d).
	deriv outputOn: 'dummy2.txt' interval: (-1.0d to: 1.0d by: 0.01d)</body>

<body package="xMath" selector="exampleSmoothCubicStep">exampleSmoothCubicStep
	"self halt. self exampleSmoothCubicStep."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMSmoothCubicStep
				with: var
				x1: 1.0d
				y1: -1.0d
				x2: 2.0d
				y2: 2.0d.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 0.0d.
	func value = -1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	var value: 3.0d.
	func value = 2.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-4.0d to: 4.0d by: 0.1d).
	deriv outputOn: 'dummy2.txt' interval: (-4.0d to: 4.0d by: 0.1d)</body>

<body package="xMath" selector="exampleSmoothSineStep">exampleSmoothSineStep
	"self halt. self exampleSmoothSineStep."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMSmoothSineStep
				with: var
				x1: 1.0d
				y1: -1.0d
				x2: 2.0d
				y2: 2.0d.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 0.0d.
	func value = -1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	var value: 1.5d.
	func value = 0.5d ifFalse: [self halt: 'Check this.'].
	var value: 3.0d.
	func value = 2.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-4.0d to: 4.0d by: 0.1d)</body>

<body package="xMath" selector="exampleSqrt">exampleSqrt
	"self halt. self exampleSqrt."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMSqrt with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d sqrt ifFalse: [self halt: 'Check this.'].
	deriv value = (0.5d * 1.0d sqrt reciprocal) ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (0.01d to: 100.0d by: 1.0d)</body>

<body package="xMath" selector="exampleStep">exampleStep
	"self halt. self exampleStep."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMStep
				with: var
				x1: 1.0d
				y1: -1.0d
				y2: 2.0d.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.1d.
	func value = 2.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = -1.0d ifFalse: [self halt: 'Check this.'].
	deriv value = 0.0d ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-2.0d to: 2.0d by: 0.1d)</body>

<body package="xMath" selector="exampleTan">exampleTan
	"self halt. self exampleTan."

	| var func deriv |
	var := StMIndependentVariable new.
	func := StMTan with: var.
	deriv := (func differentiateWRT: var) simplified asFunctionOf: var.
	var value: 1.0d.
	func value = 1.0d tan ifFalse: [self halt: 'Check this.'].
	deriv value = 1.0d cos squared reciprocal ifFalse: [self halt: 'Check this.'].
	var value: -1.0d.
	func value = -1.0d tan ifFalse: [self halt: 'Check this.'].
	deriv value = -1.0d cos squared reciprocal ifFalse: [self halt: 'Check this.'].
	func outputOn: 'dummy.txt' interval: (-5.0d to: 5.0d by: 0.1d)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleNewtonRaphson</category>

<body package="xMath" selector="exampleNewtonRaphsonScalar">exampleNewtonRaphsonScalar
	"self halt. self exampleNewtonRaphsonScalar."

	| solver var1 eqn1 |
	solver := StMNonlinearEquationSolver2 new: 1.
	var1 := StMIndependentVariable name: #var1.
	var1 value: 1.0d.
	eqn1 := StMCos with: var1.
	solver varAt: 1 put: var1.
	solver eqnAt: 1 put: eqn1.
	solver run.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString</body>

<body package="xMath" selector="exampleNewtonRaphsonScalar1">exampleNewtonRaphsonScalar1
	"self halt. self exampleNewtonRaphsonScalar1."

	| solver var1 eqn1 |
	solver := StMNonlinearEquationSolver2 new: 1.
	var1 := StMIndependentVariable name: #var1.
	var1 value: 1.0d.
	eqn1 := StMSum with: 2 plus: (StMCos with: var1).
	solver varAt: 1 put: var1.
	solver eqnAt: 1 put: eqn1.
	solver run.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString</body>

<body package="xMath" selector="exampleNewtonRaphsonScalar2">exampleNewtonRaphsonScalar2
	"self halt. self exampleNewtonRaphsonScalar2."

	| solver var1 eqn1 |
	solver := StMNonlinearEquationSolver2 new: 1.
	var1 := StMIndependentVariable name: #var1.
	var1 value: 1.0d.
	eqn1 := StMSum with: 2 plus: (StMCos with: var1).
	solver varAt: 1 put: var1.
	solver eqnAt: 1 put: eqn1.
	solver runWithBackTracking.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString</body>

<body package="xMath" selector="exampleNewtonRaphsonVector">exampleNewtonRaphsonVector
	"self halt. self exampleNewtonRaphsonVector."

	| solver var1 var2 eqn1 eqn2 |
	solver := StMNonlinearEquationSolver2 new: 2.
	var1 := StMIndependentVariable name: #var1.
	var2 := StMIndependentVariable name: #var2.
	var1 value: 1.0d.
	var2 value: 1.0d.
	eqn1 := StMCos with: var1.
	eqn2 := StMSin with: var2.
	solver varAt: 1 put: var1.
	solver varAt: 2 put: var2.
	solver eqnAt: 1 put: eqn1.
	solver eqnAt: 2 put: eqn2.
	solver run.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'var2 root = '; show: var2 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString.
	Transcript cr; show: 'eqn2 at root = '; show: eqn2 value printString</body>

<body package="xMath" selector="exampleNewtonRaphsonVector1">exampleNewtonRaphsonVector1
	"self halt. self exampleNewtonRaphsonVector1."

	| solver var1 var2 eqn1 eqn2 |
	solver := StMNonlinearEquationSolver2 new: 2.
	var1 := StMIndependentVariable name: #var1.
	var2 := StMIndependentVariable name: #var2.
	var1 value: 1.0d.
	var2 value: 1.0d.
	eqn1 := StMSum with: 2 plus: (StMCos with: var1).
	eqn2 := StMSin with: var2.
	solver varAt: 1 put: var1.
	solver varAt: 2 put: var2.
	solver eqnAt: 1 put: eqn1.
	solver eqnAt: 2 put: eqn2.
	solver run.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'var2 root = '; show: var2 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString.
	Transcript cr; show: 'eqn2 at root = '; show: eqn2 value printString</body>

<body package="xMath" selector="exampleNewtonRaphsonVector2">exampleNewtonRaphsonVector2
	"self halt. self exampleNewtonRaphsonVector2."

	| solver var1 var2 eqn1 eqn2 |
	solver := StMNonlinearEquationSolver2 new: 2.
	var1 := StMIndependentVariable name: #var1.
	var2 := StMIndependentVariable name: #var2.
	var1 value: 1.0d.
	var2 value: 1.0d.
	eqn1 := StMSum with: 2 plus: (StMCos with: var1).
	eqn2 := StMSin with: var2.
	solver varAt: 1 put: var1.
	solver varAt: 2 put: var2.
	solver eqnAt: 1 put: eqn1.
	solver eqnAt: 2 put: eqn2.
	solver runWithBackTracking.
	Transcript cr.
	Transcript cr; show: 'var1 root = '; show: var1 value printString.
	Transcript cr; show: 'var2 root = '; show: var2 value printString.
	Transcript cr; show: 'eqn1 at root = '; show: eqn1 value printString.
	Transcript cr; show: 'eqn2 at root = '; show: eqn2 value printString</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleDifferenceOperator</category>

<body package="xMath" selector="exampleBackwardDifferenceScalar">exampleBackwardDifferenceScalar
	"self halt. self exampleBackwardDifferenceScalar."

	| bdf timeNodes series y ypast block |
	bdf := StMStableBackwardDifference new.
	bdf time: 5.0d.
	bdf order: 4.
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	bdf timeNodes: timeNodes.
	bdf calcOperatorMatrix.
	series := StMFullRow new: 5.
	series at: 1 put: 1.0d.
	series at: 2 put: 2.0d.
	series at: 3 put: 3.0d.
	series at: 4 put: 4.0d.
	series at: 5 put: 5.0d.
	Transcript cr.
	Transcript cr; show: 'Backward difference'.
	Transcript cr; show: 'vdot = '; show: (bdf valuedotWith: series) printString.
	Transcript cr; show: 'vddot = '; show: (bdf valueddotWith: series) printString.
	Transcript cr; show: 'vdddot = '; show: (bdf valuedddotWith: series) printString.
	Transcript cr; show: 'vddddot = '; show: (bdf valueddddotWith: series) printString.
	y := series at: 1.
	ypast := series copyFrom: 2 to: 5.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					present: y
					past: ypast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					at: 4.9d
					present: y
					past: ypast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4</body>

<body package="xMath" selector="exampleBackwardDifferenceVector">exampleBackwardDifferenceVector
	"self halt. self exampleBackwardDifferenceVector."

	| bdf timeNodes series y ypast block |
	bdf := StMStableBackwardDifference new.
	bdf time: 5.0d.
	bdf order: 4.
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	bdf timeNodes: timeNodes.
	bdf calcOperatorMatrix.
	series := StMFullRow new: 5.
	series at: 1 put: (StMFullColumn with: 1.0d with: 1.0d).
	series at: 2 put: (StMFullColumn with: 2.0d with: 2.0d).
	series at: 3 put: (StMFullColumn with: 3.0d with: 3.0d).
	series at: 4 put: (StMFullColumn with: 4.0d with: 4.0d).
	series at: 5 put: (StMFullColumn with: 5.0d with: 5.0d).
	Transcript cr.
	Transcript cr; show: 'Backward difference'.
	Transcript cr; show: 'vdot = '; show: (bdf valuedotWith: series) printString.
	Transcript cr; show: 'vddot = '; show: (bdf valueddotWith: series) printString.
	Transcript cr; show: 'vdddot = '; show: (bdf valuedddotWith: series) printString.
	Transcript cr; show: 'vddddot = '; show: (bdf valueddddotWith: series) printString.
	y := series at: 1.
	ypast := series copyFrom: 2 to: 5.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					present: y
					past: ypast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					at: 4.9d
					present: y
					past: ypast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4</body>

<body package="xMath" selector="exampleExtrapolatorScalar">exampleExtrapolatorScalar
	"self halt. self exampleExtrapolatorScalar."

	| extrapol timeNodes series |
	extrapol := StMExtrapolator new.
	extrapol time: 5.0d.
	extrapol order: 3.
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	extrapol timeNodes: timeNodes.
	extrapol calcOperatorMatrix.
	series := StMFullRow new: 4.
	series at: 1 put: 1.0d.
	series at: 2 put: 2.0d.
	series at: 3 put: 3.0d.
	series at: 4 put: 4.0d.
	Transcript cr.
	Transcript cr; show: 'Extrapolator'.
	Transcript cr; show: 'v = '; show: (extrapol valueWith: series) printString.
	Transcript cr; show: 'vdot = '; show: (extrapol valuedotWith: series) printString.
	Transcript cr; show: 'vddot = '; show: (extrapol valueddotWith: series) printString.
	Transcript cr; show: 'vdddot = '; show: (extrapol valuedddotWith: series) printString</body>

<body package="xMath" selector="exampleExtrapolatorVector">exampleExtrapolatorVector
	"self halt. self exampleExtrapolatorVector."

	| extrapol timeNodes series |
	extrapol := StMExtrapolator new.
	extrapol time: 5.0d.
	extrapol order: 3.
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	extrapol timeNodes: timeNodes.
	extrapol calcOperatorMatrix.
	series := StMFullRow new: 4.
	series at: 1 put: (StMFullColumn with: 1.0d with: 1.0d).
	series at: 2 put: (StMFullColumn with: 2.0d with: 2.0d).
	series at: 3 put: (StMFullColumn with: 3.0d with: 3.0d).
	series at: 4 put: (StMFullColumn with: 4.0d with: 4.0d).
	Transcript cr.
	Transcript cr; show: 'Extrapolator'.
	Transcript cr; show: 'v = '; show: (extrapol valueWith: series) printString.
	Transcript cr; show: 'vdot = '; show: (extrapol valuedotWith: series) printString.
	Transcript cr; show: 'vddot = '; show: (extrapol valueddotWith: series) printString.
	Transcript cr; show: 'vdddot = '; show: (extrapol valuedddotWith: series) printString</body>

<body package="xMath" selector="exampleStartingBDFScalar">exampleStartingBDFScalar
	"self halt. self exampleStartingBDFScalar."

	| bdf timeNodes y ypast ydotPast ydot block |
	bdf := StMStableStartingBDF new.
	bdf time: 5.0d.
	1 to: 4 do: [:i | bdf iStep: i].
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	bdf timeNodes: timeNodes.
	bdf calcOperatorMatrix.
	y := 0.0d.
	ypast := StMFullRow new: 4.
	ypast at: 1 put: 1.0d.
	ypast at: 2 put: 2.0d.
	ypast at: 3 put: 3.0d.
	ypast at: 4 put: 4.0d.
	ydot := -1.0d.
	ydotPast := StMFullRow new: 4.
	ydotPast at: 1 put: -1.0d.
	ydotPast at: 2 put: -1.0d.
	ydotPast at: 3 put: -1.0d.
	ydotPast at: 4 put: -1.0d.
	Transcript cr.
	Transcript cr; show: 'StartingBDF'.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					present: y
					past: ypast
					presentDerivative: ydot
					pastDerivative: ydotPast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4</body>

<body package="xMath" selector="exampleStartingBDFVector">exampleStartingBDFVector
	"self halt. self exampleStartingBDFVector."

	| bdf timeNodes y ypast ydotPast ydot block |
	bdf := StMStableStartingBDF new.
	bdf time: 5.0d.
	1 to: 4 do: [:i | bdf iStep: i].
	timeNodes := StMFullRow new: 4.
	timeNodes at: 1 put: 4.0d.
	timeNodes at: 2 put: 3.0d.
	timeNodes at: 3 put: 2.0d.
	timeNodes at: 4 put: 1.0d.
	bdf timeNodes: timeNodes.
	bdf calcOperatorMatrix.
	y := StMFullColumn with: 0.0d with: 0.0d.
	ypast := StMFullRow new: 4.
	ypast at: 1 put: (StMFullColumn with: 1.0d with: 1.0d).
	ypast at: 2 put: (StMFullColumn with: 2.0d with: 2.0d).
	ypast at: 3 put: (StMFullColumn with: 3.0d with: 3.0d).
	ypast at: 4 put: (StMFullColumn with: 4.0d with: 4.0d).
	ydot := StMFullColumn with: -1.0d with: -1.0d.
	ydotPast := StMFullRow new: 4.
	ydotPast at: 1 put: (StMFullColumn with: -1.0d with: -1.0d).
	ydotPast at: 2 put: (StMFullColumn with: -1.0d with: -1.0d).
	ydotPast at: 3 put: (StMFullColumn with: -1.0d with: -1.0d).
	ydotPast at: 4 put: (StMFullColumn with: -1.0d with: -1.0d).
	Transcript cr.
	Transcript cr; show: 'StartingBDF'.
	block := [:string :ideriv | Transcript cr; show: string; show: (bdf
					derivative: ideriv
					present: y
					past: ypast
					presentDerivative: ydot
					pastDerivative: ydotPast) printString].
	block value: 'vdot = ' value: 1.
	block value: 'vddot = ' value: 2.
	block value: 'vdddot = ' value: 3.
	block value: 'vddddot = ' value: 4</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleIntegrator</category>

<body package="xMath" selector="exampleIntegratorIndexThree">exampleIntegratorIndexThree
	"DAE for a simple pendulum."
	"Ref: Numerical Solution Initial-Value Problems in Differential-Algebraic Equations by K.E. Brenan et 
	al. pp. 154, 1996."
	"x points right. y points up. gravity=1 is down. length=1. phi=0 when pendulum is straight down."
	"Pendulum is initially pointing right with initial velocity of 1 rad/s upwards."
	"self halt. self exampleIntegratorIndexThree."

	| solver t y1 y2 y3 y4 y5 ydot1 ydot2 ydot3 ydot4 ydot5 gravity length eqn1 eqn2 eqn3 eqn4 eqn5 filenameString |
	self raiseTranscript.
	Transcript cr; show: 'Index three DAE for a simple pendulum.'.
	solver := StMDifferentialAlgebraicEquationSolver new: 5.
	t := StMIndependentVariable name: #t.
	y1 := StMDependentVariable name: #x.
	y2 := StMDependentVariable name: #y.
	y3 := StMDependentVariable name: #xdot.
	y4 := StMDependentVariable name: #ydot.
	y5 := StMDependentVariable name: #lam.
	y1 x: t.
	y2 x: t.
	y3 x: t.
	y4 x: t.
	y5 x: t.
	ydot1 := (y1 differentiateWRT: t) simplified.
	ydot2 := (y2 differentiateWRT: t) simplified.
	ydot3 := (y3 differentiateWRT: t) simplified.
	ydot4 := (y4 differentiateWRT: t) simplified.
	ydot5 := (y5 differentiateWRT: t) simplified.
	gravity := StMParameter name: #gravity.
	length := StMParameter name: #length.
	gravity value: 1.0d.
	length value: 1.0d.
	t value: 0.0d.
	y1 value: 1.0d.
	y2 value: 0.0d.
	y3 value: 0.0d.
	y4 value: 1.0d.
	y5 value: 1.0d.
	ydot1 value: 0.0d.
	ydot2 value: 1.0d.
	ydot3 value: -1.0d.
	ydot4 value: -1.0d.
	ydot5 value: 0.0d.
	eqn1 := ydot1 - y3.
	eqn2 := ydot2 - y4.
	eqn3 := ydot3 + (y1 * y5).
	eqn4 := ydot4 + (y2 * y5) + gravity.
	eqn5 := (y1 raisedTo: 2)
				+ (y2 raisedTo: 2) - (length raisedTo: 2).
	solver t: t.
	solver yAt: 1 put: y1.
	solver yAt: 2 put: y2.
	solver yAt: 3 put: y3.
	solver yAt: 4 put: y4.
	solver yAt: 5 put: y5.
	solver ydotAt: 1 put: ydot1.
	solver ydotAt: 2 put: ydot2.
	solver ydotAt: 3 put: ydot3.
	solver ydotAt: 4 put: ydot4.
	solver ydotAt: 5 put: ydot5.
	solver aFAt: 1 put: eqn1.
	solver aFAt: 2 put: eqn2.
	solver aFAt: 3 put: eqn3.
	solver aFAt: 4 put: eqn4.
	solver aFAt: 5 put: eqn5.
	solver tstart: 0.0d.
	solver tend: 1.0d.
	solver hout: 0.01d.
	solver hmin: 1.0d-12.
	solver hmax: 1.0d.
	solver orderMax: 5.
	solver iterMax: 4.
	solver relativeTol: 1.0d-6.
	solver absoluteTol: 1.0d-6.
	solver run.
	filenameString := 'dummy2.txt'.
	Transcript cr; show: 'Tabulated data is in ' , filenameString.
	solver outputOnFile: filenameString</body>

<body package="xMath" selector="exampleIntegratorIndexTwo">exampleIntegratorIndexTwo
	"DAE for a simple pendulum."
	"Ref: Numerical Solution Initial-Value Problems in Differential-Algebraic Equations by K.E. Brenan et 
	al. pp. 154, 1996."
	"x points right. y points up. gravity=1 is down. length=1. phi=0 when pendulum is straight down."
	"Pendulum is initially pointing right with initial velocity of 1 rad/s upwards."
	"let mudot = lam. This is an index two problem."
	"self halt. self exampleIntegratorIndexTwo."

	| solver t y1 y2 y3 y4 y5 ydot1 ydot2 ydot3 ydot4 ydot5 gravity length eqn1 eqn2 eqn3 eqn4 eqn5 filenameString |
	self raiseTranscript.
	Transcript cr; show: 'Index two DAE for a simple pendulum.'.
	solver := StMDifferentialAlgebraicEquationSolver new: 5.
	t := StMIndependentVariable name: #t.
	y1 := StMDependentVariable name: #x.
	y2 := StMDependentVariable name: #y.
	y3 := StMDependentVariable name: #xdot.
	y4 := StMDependentVariable name: #ydot.
	y5 := StMDependentVariable name: #mu.
	y1 x: t.
	y2 x: t.
	y3 x: t.
	y4 x: t.
	y5 x: t.
	ydot1 := (y1 differentiateWRT: t) simplified.
	ydot2 := (y2 differentiateWRT: t) simplified.
	ydot3 := (y3 differentiateWRT: t) simplified.
	ydot4 := (y4 differentiateWRT: t) simplified.
	ydot5 := (y5 differentiateWRT: t) simplified.
	gravity := StMParameter name: #gravity.
	length := StMParameter name: #length.
	gravity value: 1.0d.
	length value: 1.0d.
	t value: 0.0d.
	y1 value: 1.0d.
	y2 value: 0.0d.
	y3 value: 0.0d.
	y4 value: 1.0d.
	y5 value: 0.0d.
	ydot1 value: 0.0d.
	ydot2 value: 1.0d.
	ydot3 value: -1.0d.
	ydot4 value: -1.0d.
	ydot5 value: 1.0d.
	eqn1 := ydot1 - y3.
	eqn2 := ydot2 - y4.
	eqn3 := ydot3 + (y1 * ydot5).
	eqn4 := ydot4 + (y2 * ydot5) + gravity.
	eqn5 := (y1 raisedTo: 2)
				+ (y2 raisedTo: 2) - (length raisedTo: 2).
	solver t: t.
	solver yAt: 1 put: y1.
	solver yAt: 2 put: y2.
	solver yAt: 3 put: y3.
	solver yAt: 4 put: y4.
	solver yAt: 5 put: y5.
	solver ydotAt: 1 put: ydot1.
	solver ydotAt: 2 put: ydot2.
	solver ydotAt: 3 put: ydot3.
	solver ydotAt: 4 put: ydot4.
	solver ydotAt: 5 put: ydot5.
	solver aFAt: 1 put: eqn1.
	solver aFAt: 2 put: eqn2.
	solver aFAt: 3 put: eqn3.
	solver aFAt: 4 put: eqn4.
	solver aFAt: 5 put: eqn5.
	solver tstart: 0.0d.
	solver tend: 1.0d.
	solver hout: 0.01d.
	solver hmin: 1.0d-12.
	solver hmax: 1.0d.
	solver orderMax: 5.
	solver iterMax: 4.
	solver relativeTol: 1.0d-4.
	solver absoluteTol: 1.0d-4.
	solver run.
	filenameString := 'dummy.txt'.
	Transcript cr; show: 'Tabulated data is in ' , filenameString.
	solver outputOnFile: filenameString</body>

<body package="xMath" selector="exampleIntegratorODE">exampleIntegratorODE
	"ODE for a simple pendulum."
	"Ref: Numerical Solution Initial-Value Problems in Differential-Algebraic Equations by K.E. Brenan et 
	al. pp. 151, 1996."
	"x points right. y points up. gravity=1 is down. length=1. phi=0 when pendulum is straight down."
	"Pendulum is initially pointing right with initial velocity of 1 rad/s upwards."
	"self halt. self exampleIntegratorODE."

	| solver t y1 y2 ydot1 ydot2 gravity length eqn1 eqn2 filenameString |
	self raiseTranscript.
	Transcript cr; show: 'ODE for a simple pendulum.'.
	solver := StMDifferentialAlgebraicEquationSolver new: 2.
	t := StMIndependentVariable name: #t.
	y1 := StMDependentVariable name: #phi.
	y2 := StMDependentVariable name: #phidot.
	y1 x: t.
	y2 x: t.
	ydot1 := (y1 differentiateWRT: t) simplified.
	ydot2 := (y2 differentiateWRT: t) simplified.
	gravity := StMParameter name: #gravity.
	length := StMParameter name: #length.
	gravity value: 1.0d.
	length value: 1.0d.
	t value: 0.0d.
	y1 value: Double pi / 2.0d.
	y2 value: 1.0d.
	ydot1 value: 1.0d.
	ydot2 value: -1.0d.
	eqn1 := ydot1 - y2.
	eqn2 := ydot2 + (gravity / length * y1 sin).
	solver t: t.
	solver yAt: 1 put: y1.
	solver yAt: 2 put: y2.
	solver ydotAt: 1 put: ydot1.
	solver ydotAt: 2 put: ydot2.
	solver aFAt: 1 put: eqn1.
	solver aFAt: 2 put: eqn2.
	solver tstart: 0.0d.
	solver tend: 1.0d.
	solver hout: 0.01d.
	solver hmin: 1.0d-12.
	solver hmax: 1.0d.
	solver orderMax: 5.
	solver iterMax: 4.
	solver relativeTol: 1.0d-4.
	solver absoluteTol: 1.0d-4.
	solver run.
	filenameString := 'dummy.txt'.
	Transcript cr; show: 'Tabulated data is in ' , filenameString.
	solver outputOnFile: filenameString</body>

<body package="xMath" selector="exampleIntegratorODE1">exampleIntegratorODE1
	"ODE for a simple pendulum."
	"Ref: Numerical Solution Initial-Value Problems in Differential-Algebraic Equations by K.E. Brenan et 
	al. pp. 151, 1996."
	"x points right. y points up. gravity=1 is down. length=1. phi=0 when pendulum is straight down."
	"Pendulum is initially pointing right with initial velocity of 1 rad/s upwards."
	"self halt. self exampleIntegratorODE1."

	| solver t y1 y2 ydot1 ydot2 gravity length eqn1 eqn2 filenameString |
	self raiseTranscript.
	Transcript cr; show: 'ODE for a simple pendulum.'.
	solver := StMDifferentialAlgebraicEquationSolver new: 2.
	t := StMIndependentVariable name: #t.
	y1 := StMDependentVariable name: #phi.
	y2 := StMDependentVariable name: #phidot.
	y1 x: t.
	y2 x: t.
	ydot1 := (y1 differentiateWRT: t) simplified.
	ydot2 := (y2 differentiateWRT: t) simplified.
	gravity := StMParameter name: #gravity.
	length := StMParameter name: #length.
	gravity value: 1.0d.
	length value: 1.0d.
	t value: 0.0d.
	y1 value: Double pi / 2.0d.
	y2 value: 1.0d.
	ydot1 value: 1.0d.
	ydot2 value: -1.0d.
	eqn1 := ydot1 - y2.
	eqn2 := ydot2 + (gravity / length * y1 sin).
	solver t: t.
	solver yAt: 1 put: y1.
	solver yAt: 2 put: y2.
	solver ydotAt: 1 put: ydot1.
	solver ydotAt: 2 put: ydot2.
	solver aFAt: 1 put: eqn1.
	solver aFAt: 2 put: eqn2.
	solver tstart: 0.0d.
	solver tend: 10.0d.
	solver hout: 0.1d.
	solver hmin: 1.0d-12.
	solver hmax: 1.0d.
	solver orderMax: 5.
	solver iterMax: 4.
	solver relativeTol: 1.0d-6.
	solver absoluteTol: 1.0d-6.
	solver run.
	filenameString := 'dummy.txt'.
	Transcript cr; show: 'Tabulated data is in ' , filenameString.
	solver outputOnFile: filenameString</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMathHelp class</class-id> <category>exampleSymbolicAssembly</category>

<body package="xMath" selector="exampleSymbolicAssembly">exampleSymbolicAssembly
	"StMathHelp exampleSymbolicAssembly"

	| aAbsoluteFrame aAssembly iPart jPart iRefPoint jRefPoint iEndFrame jEndFrame aKinematicIJ |
	aAbsoluteFrame := CADSM.MbD.CADSMMbDAbsoluteFrame new.
	aAssembly := CADSM.MbD.CADSMMbDAssembly new.
	aAbsoluteFrame addSub: aAssembly aRefFrame.
	iPart := CADSM.MbD.CADSMMbDPart new.
	jPart := CADSM.MbD.CADSMMbDPart new.
	aAssembly addAnyPart: iPart.
	aAssembly addAnyPart: jPart.
	iRefPoint := CADSM.MbD.CADSMMbDRefPoint new.
	jRefPoint := CADSM.MbD.CADSMMbDRefPoint new.
	iPart addRefGeo: iRefPoint.
	jPart addRefGeo: jRefPoint.
	iEndFrame := CADSM.MbD.CADSMMbDEndFrameqc new.
	jEndFrame := CADSM.MbD.CADSMMbDEndFrameqc new.
	iRefPoint addRefFrame: iEndFrame.
	jRefPoint addRefFrame: jEndFrame.
	aKinematicIJ := CADSM.MbD.CADSMMbDKinematicIJ aEndI: iEndFrame aEndJ: jEndFrame.
	aAbsoluteFrame beSymbolic.
	aKinematicIJ inspect</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMathHelp</class-id> <category>readMe</category>

<body package="xMath" selector="readMe">readMe
	"Read documentation in the class side methods."

	self commentOnly</body>
</methods>


<methods>
<class-id>StCAD.StMath.SymbolicParser</class-id> <category>initialize-release</category>

<body package="xMath" selector="initVariables">initVariables
	variables := IdentityDictionary new.
	self variablesSet do: [:item | variables at: item name asSymbol put: item]</body>

<body package="xMath" selector="variablesSet">variablesSet
	| set |
	set := Set new.
	^set</body>
</methods>

<methods>
<class-id>StCAD.StMath.SymbolicParser</class-id> <category>accessing</category>

<body package="xMath" selector="functions">functions
	^self intrinsicFunctions</body>

<body package="xMath" selector="intrinsicFunctions">intrinsicFunctions
	"The methods 'intrinsic' and 'intrinsicFunctions' must have the same functions."

	| functions |
	functions := OrderedCollection new.
	functions add: StMArcTan.
	functions add: StMArcTan2.
	functions add: StMCos.
	functions add: StMExp.
	functions add: StMInverseOfSpectralDensity.
	functions add: StMLg.
	functions add: StMLn.
	functions add: StMSin.
	functions add: StMGeneralSpline.
	functions add: StMSqrt.
	functions add: StMTan.
	^functions</body>

<body package="xMath" selector="variables">variables
	^variables</body>
</methods>

<methods>
<class-id>StCAD.StMath.SymbolicParser</class-id> <category>function</category>

<body package="xMath" selector="constant">constant =
	(signedNumber [
		| number |
		number := stack removeLast.
		number := number isInteger ifTrue: [number] ifFalse: [number asDouble].
		StMConstant with: number]
	| word=#pi [StMConstant with: Double pi])</body>

<body package="xMath" selector="divideByFunction">divideByFunction =
	$/ function [
		| function term |
		function := stack removeLast.
		term := stack removeLast.
		term addTerm: function reciprocal.
		term]</body>

<body package="xMath" selector="expression">expression =
	"expression := +- term +- term +- term"

		[StMSum new]
	(plusTerm | minusTerm | plainTerm) (plusTerm | minusTerm) *!
		[| sum |
		sum := stack last.
		sum isSum
			ifTrue: [sum isZero
					ifTrue: [stack removeLast]
					ifFalse: [sum terms size = 1
							ifTrue:
								[stack removeLast.
								stack addLast: sum terms first]]]
			ifFalse: [self notify: 'Compiler error!']].</body>

<body package="xMath" selector="expressionInParentheses">expressionInParentheses =
	$( expression $)</body>

<body package="xMath" selector="function">function =
	(expressionInParentheses
	| constant
	| namedFunction
	| variable
	| [self notify: 'Unrecognized symbol -&gt;'].
	)
	(raisedTo | )</body>

<body package="xMath" selector="intrinsic">intrinsic =
	"The functions here must also appear in 'intrinsicFunctions'."

	(word=#abs [StMAbs new]
	| word=#arctan [StMArcTan new]
	| word=#arctan2 [StMArcTan2 new]
	| word=#cos [StMCos new]
	| word=#exp [StMExp new]
	| word=#lg [StMLg new]
	| word=#ln [StMLn new]
	| word=#sin [StMSin new]
	| word=#spline [StMGeneralSpline new]
	| word=#sqrt [StMSqrt new]
	| word=#tan [StMTan new]
	| word=#integral [StMIntegral new]
	| word=#rampstep [StMRampStep new]
	)
	$( expression \ $, $) [
		| intrinsicFunction arguments |
		arguments := stack removeLast.
		intrinsicFunction := stack removeLast.
		[intrinsicFunction arguments: arguments] on: Error do: [:ex | self notify: ex messageText]]</body>

<body package="xMath" selector="intrinsic1">intrinsic1 =
	"The functions here must also appear in 'intrinsicFunctions'."

	(word=#abs [StMAbs new]
	| word=#arctan [StMArcTan new]
	| word=#arctan2 [StMArcTan2 new]
	| word=#cos [StMCos new]
	| word=#exp [StMExp new]
	| word=#lg [StMLg new]
	| word=#ln [StMLn new]
	| word=#sin [StMSin new]
	| word=#spline [StMGeneralSpline new]
	| word=#sqrt [StMSqrt new]
	| word=#tan [StMTan new]
	)
	$( expression \ $, $) [
		| intrinsicFunction arguments |
		arguments := stack removeLast.
		intrinsicFunction := stack removeLast.
		intrinsicFunction arguments: arguments]</body>

<body package="xMath" selector="invSD">invSD =
	"The functions here must also appear in 'intrinsicFunctions'."
	
		word=#invSD [StMInverseOfSpectralDensity new]
		$( expression 
		$, signedNumber $, number $, number 
		$, (word=#log [#log] | word=#linear [#value]) 
		$, (word=#log [#log] | word=#linear [#value]) 
		$, number 
		$, (number $, signedNumber) \ $,
		$) [| args invSD |
			args := OrderedCollection new.
			args addAll: stack removeLast.
			7 timesRepeat: [args addFirst: stack removeLast].
			invSD := stack removeLast.
			[invSD arguments: args.] on: Error do: [:ex | self notify: ex messageText].
			invSD]</body>

<body package="xMath" selector="invSD1">invSD1 =
	"The functions here must also appear in 'intrinsicFunctions'."
	
		word=#invSD [StMInverseOfSpectralDensity new]
		$( expression 
		$, signedNumber $, number $, number 
		$, (word=#log [#log] | word=#linear [#value]) 
		$, (word=#log [#log] | word=#linear [#value]) 
		$, number 
		$, signedNumber \ $,
		$) [| args invSD |
			args := OrderedCollection new.
			args addAll: stack removeLast.
			7 timesRepeat: [args addFirst: stack removeLast].
			invSD := stack removeLast.
			invSD arguments: args.
			invSD]</body>

<body package="xMath" selector="minusTerm">minusTerm =
	$- term [
		| term expression |
		term := stack removeLast.
		expression := stack removeLast.
		expression addTerm: term negated.
		expression]</body>

<body package="xMath" selector="namedFunction">namedFunction =
	intrinsic
</body>

<body package="xMath" selector="plainFunction">plainFunction =
	function [
		| function term |
		function := stack removeLast.
		term := stack removeLast.
		term addTerm: function.
		term]</body>

<body package="xMath" selector="plainTerm">plainTerm =
	term [
		| term expression |
		term := stack removeLast.
		expression := stack removeLast.
		expression addTerm: term.
		expression]</body>

<body package="xMath" selector="plusTerm">plusTerm =
	$+ plainTerm</body>

<body package="xMath" selector="raisedTo">raisedTo =
	$^ function [
		| exponent base |
		exponent := stack removeLast.
		base := stack removeLast.
		StMPower with: base raisedTo: exponent]</body>

<body package="xMath" selector="term">term =
	"term := function."
	"term := function */ function */ function."

		[StMProduct new]
	plainFunction (timesFunction | divideByFunction) *!
		[| product |
		product := stack last.
		product isProduct
			ifTrue: [product isOne
					ifTrue: [stack removeLast]
					ifFalse: [product terms size = 1
							ifTrue:
								[stack removeLast.
								stack addLast: product terms first]]]
			ifFalse: [self notify: 'Compiler error!']].</body>

<body package="xMath" selector="timesFunction">timesFunction =
	$* plainFunction</body>

<body package="xMath" selector="variable">variable
	| var |
	^tokenType == #word
		ifTrue: 
			[var := variables at: token asSymbol ifAbsent: [^false].
			stack addLast: var.
			self scanToken.
			true]
		ifFalse: [false]</body>
</methods>

<methods>
<class-id>StCAD.StMath.SymbolicParser</class-id> <category>scanning</category>

<body package="xMath" selector="signedNumber">signedNumber
	"Recognize a possibly signed number."

	tokenType == #number
		ifTrue: 
			[stack addLast: token.
			self scanToken.
			^true].
	(token = $+ and: [hereChar notNil and: [hereChar isDigit or: [hereChar = $.]]])
		ifTrue: 
			["no intervening delimiters"
			self scanToken.
			stack addLast: token.
			self scanToken.
			^true].
	(token = $- and: [hereChar notNil and: [hereChar isDigit or: [hereChar = $.]]])
		ifTrue: 
			["no intervening delimiters"
			self scanToken.
			stack addLast: token negated.
			self scanToken.
			^true].
	^false</body>

<body package="xMath" selector="xDigit">xDigit
	"form a number"

	tokenType := #number.
	hereChar == nil ifFalse: [source skip: -1].
	token := Number importFrom: source.
	hereChar := source next</body>
</methods>

<methods>
<class-id>StCAD.StMath.SymbolicParser</class-id> <category>error handling</category>

<body package="xMath" selector="expected:">expected: aString 
	"Notify a problem at token 'here'"

	^self notify: aString , ' expected -&gt;' at: mark</body>

<body package="xMath" selector="notify:">notify: aString 
	"Notify problem at token before 'here'"

	^self notify: aString at: mark</body>
</methods>


<methods>
<class-id>Core.ArithmeticValue</class-id> <category>StMath</category>

<body package="xMath" selector="asConstant">asConstant
	^StCAD.StMath.StMConstant with: self</body>

<body package="xMath" selector="length">length
	^self abs</body>
</methods>


<methods>
<class-id>Core.Number class</class-id> <category>StMath</category>

<body package="xMath" selector="importDouble:from:">importDouble: integerPart from: aStream 
	"Answer an instance of me as described on the stream, aStream."

	| value coercionClass possibleCoercionClass precision digit num den exp neg endOfNumber eChar |
	precision := 0.
	num := 0.
	den := 1.
	coercionClass := Integer.
	(aStream peekFor: $.) 
		ifTrue: 
			["&lt;integer&gt;.&lt;fraction&gt;"

			(aStream atEnd not and: [aStream peek isDigit]) 
				ifTrue: 
					[| atEnd |
					coercionClass := Float.
					[(atEnd := aStream atEnd) or: [(digit := aStream next) isDigit not]] 
						whileFalse: 
							[num := num * 10 + digit digitValue.
							precision := precision + 1].
					den := 10 ** precision.
					atEnd ifFalse: [aStream skip: -1]]
				ifFalse: 
					[('de' includes: aStream peek asLowercase) 
						ifFalse: 
							["oops - just &lt;integer&gt;."

							"un-gobble the period"

							aStream skip: -1]]].
	eChar := aStream peek.
	eChar == nil 
		ifTrue: [possibleCoercionClass := nil]
		ifFalse: 
			[eChar := eChar asLowercase.
			possibleCoercionClass := self chooseFloatRepresentationFor: eChar.
			possibleCoercionClass == nil ifFalse: [aStream next]].
	exp := nil.
	possibleCoercionClass == nil 
		ifFalse: 
			[coercionClass := possibleCoercionClass.
			endOfNumber := aStream position.
			neg := (aStream peekFor: $+) ifTrue: [false] ifFalse: [aStream peekFor: $-].
			((digit := aStream peek) notNil and: [digit isDigit]) 
				ifTrue: 
					[exp := self readIntegerFrom: aStream radix: 10.
					neg ifTrue: [exp := exp negated]]
				ifFalse: [aStream position: endOfNumber]].
	value := integerPart + (num / den).
	coercionClass := coercionClass == Integer 
				ifTrue: [Integer]
				ifFalse: [Double].	"The exponent will be added in the next step."
	^self 
		coerce: value
		to: coercionClass
		precision: precision
		exponent: exp
		exponentChar: eChar</body>

<body package="xMath" selector="importFrom:">importFrom: aStream 
	"Answer an instance of me as described on the stream, aStream."

	| value neg |
	(aStream atEnd or: [aStream peek isLetter])
		ifTrue: [^0].
	neg := (aStream peekFor: $+)
				ifTrue: [false]
				ifFalse: [aStream peekFor: $-].
	value := self readIntegerFrom: aStream radix: 10.
	value := self importDouble: value from: aStream.
	^neg
		ifTrue: [value negated]
		ifFalse: [value]</body>
</methods>


<methods>
<class-id>Core.Number</class-id> <category>StMath</category>

<body package="xMath" selector="asPrettyDouble">asPrettyDouble
	"1.1 asPrettyDouble gives 1.1d"
	"1.1 asDouble gives 1.1000000238419d"
	"1.1e-2 asPrettyDouble gives 0.011d"
	"1.1e-2 asDouble gives 0.010999999940395d"

	^Double readFrom: self printString readStream</body>

<body package="xMath" selector="cyclic:">cyclic: n 
	"cyclic value from 1 to n."

	^(self - 1) \\ n + 1</body>

<body package="xMath" selector="isDouble">isDouble
	^false</body>

<body package="xMath" selector="y:z:">y: y z: z 
	^StCAD.StMath.StMFullColumn 
		with: self
		with: y
		with: z</body>

<body package="xMath" selector="yd:zd:">yd: y zd: z 
	^StCAD.StMath.StMFullColumn 
		with: self asDouble
		with: y asDouble
		with: z asDouble</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSolver class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSolver</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	"Do nothing."

	</body>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	self subclassResponsibility</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	"Default is do nothing."</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentialAlgebraicEquationSolver class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:">new: size 
	^super new initialize: size</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentialAlgebraicEquationSolver</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize:">initialize: size 
	n := size.
	y := StMFullColumn new: size.
	ydot := StMFullColumn new: size.
	aF := StMFullColumn new: size.
	pFpy := StMSparseMatrix new: size by: size.
	pFpydot := StMSparseMatrix new: size by: size.
	touts := OrderedCollection new.
	youts := OrderedCollection new.
	ydotouts := OrderedCollection new</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentialAlgebraicEquationSolver</class-id> <category>accessing</category>

<body package="xMath" selector="absoluteTol:">absoluteTol: double 
	absoluteTol := double</body>

<body package="xMath" selector="aFAt:put:">aFAt: i put: eqn 
	aF at: i put: eqn</body>

<body package="xMath" selector="endTime">endTime
	^tend</body>

<body package="xMath" selector="firstOutputTime">firstOutputTime
	^tstart</body>

<body package="xMath" selector="hmax:">hmax: double 
	hmax := double</body>

<body package="xMath" selector="hmin:">hmin: double 
	hmin := double</body>

<body package="xMath" selector="hout:">hout: double 
	hout := double</body>

<body package="xMath" selector="iterMax">iterMax
	^iterMax</body>

<body package="xMath" selector="iterMax:">iterMax: integer 
	iterMax := integer</body>

<body package="xMath" selector="maxStepSize">maxStepSize
	^hmax</body>

<body package="xMath" selector="minStepSize">minStepSize
	^hmin</body>

<body package="xMath" selector="n">n
	^n</body>

<body package="xMath" selector="neqn">neqn
	^n</body>

<body package="xMath" selector="orderMax">orderMax
	^orderMax</body>

<body package="xMath" selector="orderMax:">orderMax: integer 
	orderMax := integer</body>

<body package="xMath" selector="outputStepSize">outputStepSize
	^hout</body>

<body package="xMath" selector="relativeTol:">relativeTol: double 
	relativeTol := double</body>

<body package="xMath" selector="startTime">startTime
	^tstart</body>

<body package="xMath" selector="t:">t: var 
	t := var</body>

<body package="xMath" selector="tend:">tend: double 
	tend := double</body>

<body package="xMath" selector="tstart:">tstart: double 
	tstart := double</body>

<body package="xMath" selector="yAt:put:">yAt: i put: var 
	y at: i put: var</body>

<body package="xMath" selector="ydotAt:put:">ydotAt: i put: var 
	ydot at: i put: var</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentialAlgebraicEquationSolver</class-id> <category>solving</category>

<body package="xMath" selector="checkForDiscontinuity">checkForDiscontinuity
	"Do nothing."</body>

<body package="xMath" selector="correctorAbsoluteTolerance">correctorAbsoluteTolerance
	^self toleranceVectorFrom: absoluteTol</body>

<body package="xMath" selector="correctorRelativeTolerance">correctorRelativeTolerance
	^self toleranceVectorFrom: relativeTol</body>

<body package="xMath" selector="fillF:">fillF: col 
	1 to: n do: [:i | col at: i put: (aF at: i) value asDouble]</body>

<body package="xMath" selector="fillpFpy:">fillpFpy: mat 
	| rowi pFipy |
	1 to: n
		do: 
			[:i | 
			rowi := mat at: i.
			pFipy := pFpy at: i.
			pFipy keysAndValuesDo: [:j :pFipyj | rowi at: j put: pFipyj value asDouble]]</body>

<body package="xMath" selector="fillpFpydot:">fillpFpydot: mat 
	| rowi pFipydot |
	1 to: n
		do: 
			[:i | 
			rowi := mat at: i.
			pFipydot := pFpydot at: i.
			pFipydot keysAndValuesDo: [:j :pFipydotj | rowi at: j put: pFipydotj value asDouble]]</body>

<body package="xMath" selector="fillY:">fillY: col 
	1 to: n do: [:i | col at: i put: (y at: i) value asDouble]</body>

<body package="xMath" selector="fillYdot:">fillYdot: col 
	1 to: n do: [:i | col at: i put: (ydot at: i) value asDouble]</body>

<body package="xMath" selector="integrationAbsoluteTolerance">integrationAbsoluteTolerance
	"Answer integrationAbsoluteTolerance vector with nil for algebraic equations."

	^self integrationToleranceVectorFrom: absoluteTol</body>

<body package="xMath" selector="integrationRelativeTolerance">integrationRelativeTolerance
	"Answer integrationRelativeTolerance vector with nil for algebraic equations."

	^self integrationToleranceVectorFrom: relativeTol</body>

<body package="xMath" selector="integrationToleranceVectorFrom:">integrationToleranceVectorFrom: tol 
	"Answer integrationTolerance vector with nil for algebraic equations."

	| answer |
	answer := self toleranceVectorFrom: tol.
	1 to: n do: [:i | (pFpydot at: i) isZero ifTrue: [answer at: i put: nil]].
	^answer</body>

<body package="xMath" selector="output">output
	"Do nothing."

	touts add: t value.
	youts add: (y collect: [:yi | yi value]).
	ydotouts add: (ydot collect: [:ydoti | ydoti value])</body>

<body package="xMath" selector="postDAECorrector">postDAECorrector
	"Do nothing."</body>

<body package="xMath" selector="postDAEFirstStep">postDAEFirstStep
	"Do nothing."</body>

<body package="xMath" selector="postDAEIntegrator">postDAEIntegrator
	"Do nothing."</body>

<body package="xMath" selector="postDAEOutput">postDAEOutput
	"Do nothing."</body>

<body package="xMath" selector="postDAEPredictor">postDAEPredictor
	"Do nothing."</body>

<body package="xMath" selector="postDAEStep">postDAEStep
	"Do nothing."</body>

<body package="xMath" selector="preDAECorrector">preDAECorrector
	"Do nothing."</body>

<body package="xMath" selector="preDAEFirstStep">preDAEFirstStep
	"Do nothing."</body>

<body package="xMath" selector="preDAEIntegrator">preDAEIntegrator
	(y detect: [:yi | yi value isReal not]
		ifNone: [false])
		ifTrue: [self error: 'Variables must have initial values.'].
	(aF detect: [:aFi | aFi value isReal not]
		ifNone: [false])
		ifTrue: [self error: 'Equations must be valid.'].
	1 to: n
		do: 
			[:i | 
			| pFipy pFipydot aFi |
			pFipy := pFpy at: i.
			pFipydot := pFpydot at: i.
			aFi := aF at: i.
			1 to: n
				do: 
					[:j | 
					| pFipyj pFipydotj |
					pFipyj := (aFi partialDifferentiateWRT: (y at: j)) simplified.
					pFipyj isZero ifFalse: [pFipy at: j put: pFipyj].
					pFipydotj := (aFi partialDifferentiateWRT: (ydot at: j)) simplified.
					pFipydotj isZero ifFalse: [pFipydot at: j put: pFipydotj]]]</body>

<body package="xMath" selector="preDAEOutput">preDAEOutput
	"Do nothing."</body>

<body package="xMath" selector="preDAEPredictor">preDAEPredictor
	"Do nothing."</body>

<body package="xMath" selector="preDAEStep">preDAEStep
	"Do nothing."</body>

<body package="xMath" selector="run">run
	| daeIntegrator |
	daeIntegrator := StMDAEIntegrator new.
	daeIntegrator system: self.
	daeIntegrator run</body>

<body package="xMath" selector="suggestSmallerOrAcceptFirstStepSize:">suggestSmallerOrAcceptFirstStepSize: hnew 
	"Default is return hnew."
	"Best to do nothing so as not to disrupt the starting algorithm."

	^hnew</body>

<body package="xMath" selector="suggestSmallerOrAcceptStepSize:">suggestSmallerOrAcceptStepSize: hnew 
	"Default is return hnew."
	"Best to do nothing so as not to disrupt the algorithm."

	^hnew</body>

<body package="xMath" selector="time:">time: aDouble 
	t value: aDouble</body>

<body package="xMath" selector="toleranceVectorFrom:">toleranceVectorFrom: tol 
	"Answer tolerance vector."
	"tol may be number or array."
	"nil elements are not used in tolerance calculations."

	| answer toli |
	answer := StMFullColumn new: n.
	tol isReal
		ifTrue: [answer atAllPut: tol asDouble]
		ifFalse: [tol isSequenceable
				ifTrue: [tol size == n
						ifTrue: [1 to: n
								do: 
									[:i | 
									toli := tol at: i.
									toli isReal ifTrue: [answer at: i put: toli asDouble]]]
						ifFalse: [self error: 'Tolerance vector must have equal dimension as equation set.']]
				ifFalse: [self error: 'Tolerance value is not properly defined.']].
	^answer</body>

<body package="xMath" selector="updateForDAECorrector">updateForDAECorrector
	"Do nothing."</body>

<body package="xMath" selector="useDAEStats:">useDAEStats: stats 
	"Do nothing."</body>

<body package="xMath" selector="useDAEStepStats:">useDAEStepStats: stats 
	"Do nothing."</body>

<body package="xMath" selector="useDAETrialStepStats:">useDAETrialStepStats: stats 
	| array |
	array := Array new: 6.
	array at: 1 put: (stats at: #istep) printString.
	array at: 2 put: (stats at: #t) asFloat printString.
	array at: 3 put: (stats at: #order) printString.
	array at: 4 put: (stats at: #h) asFloat printString.
	array at: 5 put: (stats at: #corIterNo) printString.
	array at: 6 put: (stats at: #truncError) asFloat printString.
	self logString: #'StM: \%1 , t=%2 , o=%3 , h=%4 , it=%5 , e=%6' withArguments: array</body>

<body package="xMath" selector="y:">y: col 
	1 to: n do: [:i | (y at: i)
			value: (col at: i)]</body>

<body package="xMath" selector="yddot:">yddot: col 
	"Do nothing."</body>

<body package="xMath" selector="ydot:">ydot: col 
	1 to: n do: [:i | (ydot at: i)
			value: (col at: i)]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentialAlgebraicEquationSolver</class-id> <category>output</category>

<body package="xMath" selector="logString:">logString: string 
	Transcript show: string mbdMessage</body>

<body package="xMath" selector="logString:withArgument:">logString: string withArgument: string1 
	Transcript show: (string mbdMessage expandWithArgument: string1)</body>

<body package="xMath" selector="logString:withArguments:">logString: string withArguments: arrayOfStrings 
	Transcript show: (string mbdMessage expandWithArguments: arrayOfStrings)</body>

<body package="xMath" selector="outputOnFile:">outputOnFile: aString 
	| writeStream block numberString |
	writeStream := aString asFilename writeStream.
	block := 
			[:var :string | 
			| varname |
			varname := var name.
			varname := varname isNil
						ifTrue: [string]
						ifFalse: [varname asString].
			writeStream nextPutAll: varname; nextPut: $,].
	block value: t value: 't'.
	1 to: n do: [:j | block value: (y at: j)
			value: 'y' , j printString].
	1 to: n do: [:j | block value: (ydot at: j)
			value: 'ydot' , j printString].
	writeStream cr.
	block := 
			[:number | 
			numberString := number asDouble printString.
			numberString last == $d
				ifTrue: [numberString replaceAll: $d with: Character space]
				ifFalse: [numberString replaceAll: $d with: $e].
			writeStream nextPutAll: numberString.
			writeStream nextPut: $,].
	1 to: touts size
		do: 
			[:i | 
			| youti ydotouti |
			block value: (touts at: i).
			youti := youts at: i.
			ydotouti := ydotouts at: i.
			1 to: n do: [:j | block value: (youti at: j)].
			1 to: n do: [:j | block value: (ydotouti at: j)].
			writeStream cr].
	writeStream flush; close</body>
</methods>


<methods>
<class-id>Core.SequenceableCollection</class-id> <category>StMath</category>

<body package="xMath" selector="asFullColumn">asFullColumn
	| aStMFullColumn |
	aStMFullColumn := StCAD.StMath.StMFullColumn new: self size.
	1 to: self size
		do: [:index | aStMFullColumn at: index put: (self at: index)].
	^aStMFullColumn</body>

<body package="xMath" selector="cyclic_at:">cyclic_at: i 
	"
	self cyclic_at: 0 = self at: n.
	self cyclic_at: n+1 = self at: 1.
	"

	^self at: (i - 1) \\ self size + 1</body>

<body package="xMath" selector="isDecreasing">isDecreasing
	| next previous |
	self size &lt; 2 ifTrue: [self error: 'Vector has less than two elements.'].
	next := self at: 1.
	2 to: self size
		do: 
			[:i | 
			previous := next.
			next := self at: i.
			next &lt; previous ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="isDecreasingIfExceptionsAreLessThan:">isDecreasingIfExceptionsAreLessThan: double 
	"Test if elements are decreasing."
	"Ok if spoilers are less than double."

	| next previous |
	self size &lt; 2 ifTrue: [self error: 'Vector has less than two elements.'].
	next := self at: 1.
	2 to: self size
		do: 
			[:i | 
			previous := next.
			next := self at: i.
			next &lt; previous ifFalse: [next &lt; double ifFalse: [^false]]].
	^true</body>

<body package="xMath" selector="isIncreasing">isIncreasing
	| next previous |
	self size &lt; 2 ifTrue: [self error: 'Vector has less than two elements.'].
	next := self at: 1.
	2 to: self size
		do: 
			[:i | 
			previous := next.
			next := self at: i.
			next &gt; previous ifFalse: [^false]].
	^true</body>
</methods>


<methods>
<class-id>Core.CharacterArray</class-id> <category>StMath</category>

<body package="xMath" selector="importNumber">importNumber
	"Answer the number created by interpreting the receiver as the string
	representation of a number. The format is not necessary Smalltalk format.  First remove any leading seperators."

	"
	'   1 0' asNumber.
	'1.99999999999999999999999999' asNumber.
	'1.99999999999999999999999999' importNumber.
	'100000000000000000000000000000000000000' importNumber.
	"

	| stream |
	stream := self string readStream.
	stream skipSeparators.
	^Number importFrom: stream</body>
</methods>


<methods>
<class-id>Core.String</class-id> <category>StMath</category>

<body package="xMath" selector="expandWithArgument:">expandWithArgument: string 
	"Substitute %1 with string."

	| stream buffer |
	stream := self readStream.
	buffer := (String new: 256) writeStream.
	[stream atEnd]
		whileFalse: 
			[| char |
			char := stream next.
			char = $%
				ifTrue: [(Integer readFrom: stream)
						== 1 ifTrue: [buffer nextPutAll: string]]
				ifFalse: [buffer nextPut: char]].
	^buffer contents</body>

<body package="xMath" selector="expandWithArguments:">expandWithArguments: arrayOfStrings 
	"Substitute %i with the ith elements of arrayOfStrings."

	| stream buffer |
	stream := self readStream.
	buffer := (String new: 256) writeStream.
	[stream atEnd]
		whileFalse: 
			[| char |
			char := stream next.
			char = $%
				ifTrue: 
					[| i |
					i := Integer readFrom: stream.
					i &gt; 0 &amp; (i &lt;= arrayOfStrings size)
						ifTrue: 
							[| string |
							string := arrayOfStrings at: i.
							buffer nextPutAll: string]]
				ifFalse: [buffer nextPut: char]].
	^buffer contents</body>

<body package="xMath" selector="format:">format: string 
	"Return string with FORTRAN format."

	| stream number answer nBlanks |
	stream := string readStream.
	stream next == $A ifFalse: [self error: 'Wrong format for string.'].
	number := Integer readFrom: stream.
	answer := self.
	nBlanks := number - answer size.
	nBlanks &lt; 0
		ifTrue: 
			[answer := ''.
			number timesRepeat: [answer := answer , '*']]
		ifFalse: [nBlanks timesRepeat: [answer := answer , ' ']].
	^answer</body>

<body package="xMath" selector="mbdMessage">mbdMessage
	"Detect prefix 'MbD' or 'ADM'."
	"Then skip pass the first blank space."
	"Then convert all \'s to cr's."

	| prefix stream buffer char |
	^(self size &gt; 2
		and: 
			[prefix := self copyFrom: 1 to: 3.
			(prefix = 'ADM' or: [prefix = 'MbD'])
				or: [prefix = 'StM']])
		ifTrue: 
			[stream := self readStream.
			stream skipThrough: Character space.
			buffer := (String new: 256) writeStream.
			[stream atEnd]
				whileFalse: 
					[char := stream next.
					buffer nextPut: (char = $\
							ifTrue: [Character cr]
							ifFalse: [char])].
			buffer contents]
		ifFalse: [self withCRs]</body>

<body package="xMath" selector="mbdMessageWithArgument:">mbdMessageWithArgument: string 
	"Remove prefix 'MbD'."
	"Substitute %1 with string."
	"And convert \ to cr."

	| prefix |
	^(self size &gt; 2
		and: 
			[prefix := self copyFrom: 1 to: 3.
			(prefix = 'ADM' or: [prefix = 'MbD'])
				or: [prefix = 'StM']])
		ifTrue: 
			[| stream buffer |
			stream := self readStream.
			stream skipThrough: Character space.
			buffer := (String new: 256) writeStream.
			[stream atEnd]
				whileFalse: 
					[| char |
					char := stream next.
					char = $%
						ifTrue: [(Integer readFrom: stream)
								= 1 ifTrue: [buffer nextPutAll: string]]
						ifFalse: [buffer nextPut: (char = $\
									ifTrue: [Character cr]
									ifFalse: [char])]].
			buffer contents]
		ifFalse: [self withCRs expandWithArgument: string]</body>

<body package="xMath" selector="mbdMessageWithArguments:">mbdMessageWithArguments: arrayOfStrings 
	"Remove prefix 'MbD'."
	"Substitute %i with the ith elements of arrayOfStrings."
	"Then convert \ to cr."

	| prefix |
	^(self size &gt; 2
		and: 
			[prefix := self copyFrom: 1 to: 3.
			(prefix = 'ADM' or: [prefix = 'MbD'])
				or: [prefix = 'StM']])
		ifTrue: 
			[| stream buffer |
			stream := self readStream.
			stream skipThrough: Character space.
			buffer := (String new: 100) writeStream.
			[stream atEnd]
				whileFalse: 
					[| char |
					char := stream next.
					char = $%
						ifTrue: 
							[| i |
							i := Integer readFrom: stream.
							i &gt; 0 &amp; (i &lt;= arrayOfStrings size) ifTrue: [buffer nextPutAll: (arrayOfStrings at: i)]]
						ifFalse: [buffer nextPut: (char = $\
									ifTrue: [Character cr]
									ifFalse: [char])]].
			buffer contents]
		ifFalse: [self withCRs expandWithArguments: arrayOfStrings]</body>

<body package="xMath" selector="printForExport">printForExport
	^self</body>

<body package="xMath" selector="rcMessage">rcMessage
	"Detect prefix 'ADM' or 'MbD' or 'StM'."
	"Then skip pass the first blank space."
	"Then convert all \'s to \n's."

	| prefix stream buffer char |
	prefix := self copyFrom: 1 to: 4.
	((prefix = 'ADM:' or: [prefix = 'MbD:'])
		or: [prefix = 'StM:'])
		ifTrue: 
			[stream := self readStream.
			stream skipThrough: Character space.
			buffer := (String new: 100) writeStream.
			[stream atEnd]
				whileFalse: 
					[char := stream next.
					char = $\
						ifTrue: [buffer nextPutAll: '\n']
						ifFalse: [buffer nextPut: char]].
			^buffer contents]
		ifFalse: [self error: 'Invalid message.']</body>

<body package="xMath" selector="startWith:">startWith: subString 
	^(self indexOfSubCollection: subString startingAt: 1) == 1</body>

<body package="xMath" selector="XYZTo123">XYZTo123
	| answer |
	answer := (self at: 1) asInteger - $X asInteger + 1.
	(answer &lt; 1 or: [answer &gt; 3]) 
		ifTrue: [self error: 'Valid for X, Y, or Z only.'].
	^answer</body>

<body package="xMath" selector="xyzTo123">xyzTo123
	| answer |
	answer := (self at: 1) asInteger - $x asInteger + 1.
	(answer &lt; 1 or: [answer &gt; 3]) 
		ifTrue: [self error: 'Valid for x, y, or z only.'].
	^answer</body>
</methods>


<methods>
<class-id>Core.Double class</class-id> <category>StMath</category>

<body package="xMath" selector="arcTan0to2piY:overX:">arcTan0to2piY: y overX: x 
	"(y/x) arcTan in the range 0 to 2*pi."
	"Double arcTan0to2piY: 1.0d overX: 1.0d."

	^x &gt; 0
		ifTrue: [y &gt;= 0
				ifTrue: ["First quadrant."
					(y / x) arcTan]
				ifFalse: ["Forth quadrant."
					2.0d * Double pi + (y / x) arcTan]]
		ifFalse: [x &lt; 0
				ifTrue: ["Second and Third quadrants."
					Double pi + (y / x) arcTan]
				ifFalse: ["x = 0"
					y &gt; 0
						ifTrue: [Double pi / 2.0d]
						ifFalse: [y &lt; 0
								ifTrue: [1.5d * Double pi]
								ifFalse: [self error: '0/0 arcTan is not defined.']]]]</body>

<body package="xMath" selector="arcTan0to2piY:overX:ifUndefined:">arcTan0to2piY: y overX: x ifUndefined: aBlock 
	"(y/x) arcTan in the range 0 to 2*pi."

	"Double arcTan0to2piY: 1.0d overX: 1.0d."

	^x &gt; 0 
		ifTrue: 
			[y &gt;= 0 
				ifTrue: 
					["First quadrant."

					(y / x) arcTan]
				ifFalse: 
					["Forth quadrant."

					2.0d * Double pi + (y / x) arcTan]]
		ifFalse: 
			[x &lt; 0 
				ifTrue: 
					["Second and Third quadrants."

					Double pi + (y / x) arcTan]
				ifFalse: 
					["x = 0"

					y &gt; 0 
						ifTrue: [Double pi / 2.0d]
						ifFalse: [y &lt; 0 ifTrue: [1.5d * Double pi] ifFalse: [aBlock value]]]]</body>

<body package="xMath" selector="arcTanMpiTOpiY:overX:">arcTanMpiTOpiY: y overX: x 
	"(y/x) arcTan in the range -pi to pi."
	"Double arcTanMpiTOpiY: 1.0d overX: 1.0d."

	^x &gt; 0
		ifTrue: ["First and Fourth quadrants."
			(y / x) arcTan]
		ifFalse: [x &lt; 0
				ifTrue: [y &gt;= 0
						ifTrue: ["Second quadrant."
							(y / x) arcTan + Double pi]
						ifFalse: ["Third quadrant."
							(y / x) arcTan - Double pi]]
				ifFalse: ["x = 0"
					y = 0
						ifTrue: [self error: '0/0 arcTan is not defined.']
						ifFalse: [y sign * Double pi / 2.0d]]]</body>

<body package="xMath" selector="halfPi">halfPi
	^Pi / 2.0d</body>

<body package="xMath" selector="twoPi">twoPi
	^Pi * 2.0d</body>
</methods>


<methods>
<class-id>Core.Double</class-id> <category>StMath</category>

<body package="xMath" selector="abs">abs
	"Answer a Number that is the absolute value (positive magnitude) of the receiver."

	^self &lt; 0.0d
		ifTrue: [0.0d - self]
		ifFalse: [self]</body>

<body package="xMath" selector="basicArcCos">basicArcCos
	"Answer the angle in radians.
	The receiver must be between -1.0 and 1.0
	The result will be between 0.0 and Pi"

	&lt;primitive: 580&gt;
	^self class
		raise: #domainErrorSignal
		receiver: self
		selector: #arcCos
		errorString: 'Receiver must be between 1.0 and -1.0'</body>

<body package="xMath" selector="basicArcSin">basicArcSin
	"Answer the angle in radians.
	The receiver must be between -1.0 and 1.0
	The result will be between -Pi/2 and Pi/2"

	&lt;primitive: 579&gt;
	^self class
		raise: #domainErrorSignal
		receiver: self
		selector: #arcSin
		errorString: 'Receiver must be between 1.0 and -1.0'</body>

<body package="xMath" selector="basicDivide:">basicDivide: aNumber 
	"Answer a Double that is the exact result of dividing the receiver by the 
	argument, anInteger.  The primitive fails if it cannot coerce the argument 
	to a Double."

	&lt;primitive: 570&gt;
	^aNumber quotientFromDouble: self</body>

<body package="xMath" selector="basicTimes:">basicTimes: aNumber 
	"Answer a Double that is the result of multiplying the receiver by the 
	argument, aNumber.  The primitive fails if it cannot coerce the argument
	to a Double"

	&lt;primitive: 569&gt;
	^aNumber productFromDouble: self</body>

<body package="xMath" selector="conditionEqual:or_ge:and_le:orEqual:">conditionEqual: aDouble or_ge: bDouble and_le: dDouble orEqual: eDouble 
	^self &lt; bDouble 
		ifTrue: [aDouble]
		ifFalse: [self &gt; dDouble ifTrue: [eDouble] ifFalse: [self]]</body>

<body package="xMath" selector="condition_ge:le:">condition_ge: aDouble le: bDouble 
	^(self max: aDouble) min: bDouble</body>

<body package="xMath" selector="equal:tol:">equal: aDouble tol: tol 
	^(self - aDouble) abs &lt;= tol</body>

<body package="xMath" selector="equalAngle:tol:">equalAngle: aDouble tol: tol 
	^(self - aDouble) abs \\ Double twoPi &lt;= tol</body>

<body package="xMath" selector="ge:le:">ge: aDouble le: bDouble 
	^aDouble &lt;= self and: [self &lt;= bDouble]</body>

<body package="xMath" selector="isDouble">isDouble
	^true</body>

<body package="xMath" selector="log">log
	"Answer with base 10 logarithm."

	^self ln / 10.0d ln</body>

<body package="xMath" selector="log:">log: aNumber 
	"Answer the log base aNumber of the receiver."

	^self ln / aNumber asDouble ln</body>

<body package="xMath" selector="modifiedArcCos">modifiedArcCos
	^self &gt; 1.0d
		ifTrue: [0.0d]
		ifFalse: [self &lt; -1.0d
				ifTrue: [Double pi]
				ifFalse: [self basicArcCos]]</body>

<body package="xMath" selector="modifiedArcSin">modifiedArcSin
	^self &lt; 1.0d ifFalse: [Double pi / 2.0d]
		ifTrue: [self &gt; -1.0d
				ifTrue: [self basicArcSin]
				ifFalse: [Double pi / -2.0d]]</body>

<body package="xMath" selector="modifiedDivide:">modifiedDivide: object 
	| dum |
	object isDouble
		ifTrue: 
			[dum := object exponent.
			dum == -1023 ifTrue: [ArithmeticValue divisionByZeroSignal raise].
			^self exponent - dum &gt; -1000
				ifTrue: [self basicDivide: object]
				ifFalse: [0.0d]]
		ifFalse: [^object quotientFromDouble: self]</body>

<body package="xMath" selector="modifiedTimes:">modifiedTimes: object 
	object isDouble
		ifTrue: [^self exponent + object exponent &gt; -1000
				ifTrue: [self basicTimes: object]
				ifFalse: [0.0d]]
		ifFalse: [^object productFromDouble: self]</body>

<body package="xMath" selector="negated">negated
	"Answer a Number that is the negation of the receiver."

	^0.0d - self</body>

<body package="xMath" selector="nextLargerNumber">nextLargerNumber
	"0.0d nextLargerNumber &gt; 0.0d"
	"| dum | 
	dum := -1.0d. 
	dum nextLargerNumber &gt; dum."
	"| dum | 
	dum := 1.0d. 
	dum nextLargerNumber &gt; (dum + 
	StCAD.StMath.StMMachineAccuracy OfDouble)."

	^self = 0.0d
		ifTrue: [StCAD.StMath.StMMachineAccuracy OfDouble]
		ifFalse: [self + (StCAD.StMath.StMMachineAccuracy OfDouble timesTwoPower: self exponent)]</body>

<body package="xMath" selector="nextSmallerNumber">nextSmallerNumber
	"| dum | 
	dum := 1.0d. 
	dum nextSmallerNumber &lt; dum."
	"| dum | 
	dum := 1.1d. 
	dum nextSmallerNumber &lt; (dum - StMMachineAccuracy 
	OfDouble)."

	^self = 0.0d
		ifTrue: [0.0d - StCAD.StMath.StMMachineAccuracy OfDouble]
		ifFalse: [self - (StCAD.StMath.StMMachineAccuracy OfDouble timesTwoPower: self exponent)]</body>

<body package="xMath" selector="printForExport">printForExport
	| string |
	string := self printStringMax.
	^string last == $d
		ifTrue: [string replaceAll: $d with: Character space]
		ifFalse: [string replaceAll: $d with: $e]</body>

<body package="xMath" selector="productFrom:">productFrom: aObject 
	^aObject times: self</body>

<body package="xMath" selector="reciprocal">reciprocal
	^1.0d / self</body>

<body package="xMath" selector="yd:">yd: y 
	^StCAD.StMath.StMFullColumn with: self asDouble with: y asDouble</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMachineAccuracy class</class-id> <category>class initialization</category>

<body package="xMath" selector="initialize">initialize
	"To be strictly correct, this should be run everytime the image is started."
	"StMMachineAccuracy initialize."

	ObjectMemory removeDependent: self.
	ObjectMemory addDependent: self.
	self setVariables</body>

<body package="xMath" selector="setDoubleVariables">setDoubleVariables
	"To be strictly correct, this should be run everytime the image is started."
	"StMMachineAccuracy initialize."

	| epsilon unity two max |
	epsilon := Double unity.
	unity := Double unity.
	two := unity + unity.
	max := Double unity.
	
	[OfDouble := epsilon.
	epsilon := epsilon / two.
	unity + epsilon &gt; unity] whileTrue.
	OfDoubleTimesFour := two + two * OfDouble.
	DoubleOnePlus4Epsilon := unity + OfDoubleTimesFour.
	DoubleOneMinus4Epsilon := unity - OfDoubleTimesFour.
	
	[max := [two * max]
				on: RangeError do: [:ex | ex return: nil].
	max == nil ifFalse: [OfLargestDouble := max].
	max == nil] whileFalse</body>

<body package="xMath" selector="setFloatVariables">setFloatVariables
	"To be strictly correct, this should be run everytime the image is started."
	"StMMachineAccuracy initialize."

	| epsilon unity two max |
	epsilon := Float unity.
	unity := Float unity.
	two := unity + unity.
	max := Float unity.
	
	[OfFloat := epsilon.
	epsilon := epsilon / two.
	unity + epsilon &gt; unity] whileTrue.
	OfFloatTimesFour := two + two * OfFloat.
	FloatOnePlus4Epsilon := unity + OfFloatTimesFour.
	FloatOneMinus4Epsilon := unity - OfFloatTimesFour.
	
	[max := [two * max]
				on: RangeError do: [:ex | ex return: nil].
	max == nil ifFalse: [OfLargestFloat := max].
	max == nil] whileFalse</body>

<body package="xMath" selector="setVariables">setVariables
	self setDoubleVariables.
	self setFloatVariables</body>

<body package="xMath" selector="update:with:from:">update: anAspect with: arguments from: anObject 
	"Check for return from snapshot to install."

	(anObject == ObjectMemory and: [anAspect == #earlySystemInstallation])
		ifTrue: [self setVariables]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMachineAccuracy class</class-id> <category>accessing</category>

<body package="xMath" selector="DoubleOneMinus4Epsilon">DoubleOneMinus4Epsilon
	^DoubleOneMinus4Epsilon</body>

<body package="xMath" selector="DoubleOnePlus4Epsilon">DoubleOnePlus4Epsilon
	^DoubleOnePlus4Epsilon</body>

<body package="xMath" selector="FloatOneMinus4Epsilon">FloatOneMinus4Epsilon
	^FloatOneMinus4Epsilon</body>

<body package="xMath" selector="FloatOnePlus4Epsilon">FloatOnePlus4Epsilon
	^FloatOnePlus4Epsilon</body>

<body package="xMath" selector="OfDouble">OfDouble
	^OfDouble</body>

<body package="xMath" selector="OfDoubleTimesFour">OfDoubleTimesFour
	^OfDoubleTimesFour</body>

<body package="xMath" selector="OfFloat">OfFloat
	^OfFloat</body>

<body package="xMath" selector="OfFloatTimesFour">OfFloatTimesFour
	^OfFloatTimesFour</body>

<body package="xMath" selector="OfLargestDouble">OfLargestDouble
	^OfLargestDouble</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferenceOperator class</class-id> <category>class initialization</category>

<body package="xMath" selector="initialize">initialize
	"StMDifferenceOperator initialize."

	OneOverFactorials := StMFullRow new: 10.
	1 to: OneOverFactorials size do: [:i | OneOverFactorials at: i put: 1.0d / i factorial]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferenceOperator class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id> <category>accessing</category>

<body package="xMath" selector="currentStepSize">currentStepSize
	^time - (timeNodes at: 1)</body>

<body package="xMath" selector="direction">direction
	^(timeNodes at: 1)
		&lt; time
		ifTrue: [1.0d]
		ifFalse: [-1.0d]</body>

<body package="xMath" selector="iStep:">iStep: integer 
	"iStep is the current step of interest."

	iStep := integer</body>

<body package="xMath" selector="nStep">nStep
	^order</body>

<body package="xMath" selector="operatorMatrix">operatorMatrix
	^operatorMatrix</body>

<body package="xMath" selector="order">order
	^order</body>

<body package="xMath" selector="order:">order: integer 
	"Method order of formula."

	order := integer</body>

<body package="xMath" selector="time">time
	^time</body>

<body package="xMath" selector="time:">time: double 
	time := double</body>

<body package="xMath" selector="timeNodes">timeNodes
	^timeNodes</body>

<body package="xMath" selector="timeNodes:">timeNodes: row 
	"Row of past times in order of increasing past."

	timeNodes := row</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id> <category>calc</category>

<body package="xMath" selector="calcOperatorMatrix">calcOperatorMatrix
	"Compute operatorMatrix such that 
	value?(time) := (operatorMatrix at: 1) timesColumn: series. 
	value?dot(time) := (operatorMatrix at: 2) timesColumn: series. 
	value?ddot(time) := (operatorMatrix at: 3) timesColumn: series."

	self formTaylorMatrix.
	operatorMatrix := [StMLDUFullMatParPv3 new inverse: taylorMatrix saveOriginal: false]
				on: StMSingularMatrixError do: [:ex | ex resume]</body>

<body package="xMath" selector="derivative:with:">derivative: i with: series 
	"Answer ith derivative given past values in series."

	^(operatorMatrix at: i + 1)
		dot: series</body>

<body package="xMath" selector="formDegenerateTaylorRow:">formDegenerateTaylorRow: i 
	| rowi |
	rowi := taylorMatrix at: i.
	rowi at: 1 put: 1.0d.
	2 to: order + 1 do: [:j | rowi at: j put: 0.0d]</body>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	self subclassResponsibility</body>

<body package="xMath" selector="formTaylorRow:withTimeNode:derivative:">formTaylorRow: i withTimeNode: ii derivative: k 
	| rowi hi hipower aij |
	rowi := taylorMatrix at: i.
	1 to: k do: [:j | rowi at: j put: 0.0d].
	rowi at: k + 1 put: 1.0d.
	hi := (timeNodes at: ii)
				- time.
	hipower := 1.0d.
	k + 2 to: order + 1
		do: 
			[:j | 
			hipower := hipower * hi.
			aij := hipower * (OneOverFactorials at: j - k - 1).
			rowi at: j put: aij]</body>

<body package="xMath" selector="instanciateTaylorMatrix">instanciateTaylorMatrix
	(taylorMatrix isNil or: [taylorMatrix nrow ~= (order + 1)])
		ifTrue: [taylorMatrix := StMFullMatrix new: order + 1 by: order + 1]</body>

<body package="xMath" selector="valueddddotWith:">valueddddotWith: series 
	"series stores past values for Extrapolator."
	"series stores present and past values for BackwardDifference."

	^self derivative: 4 with: series</body>

<body package="xMath" selector="valuedddotWith:">valuedddotWith: series 
	"series stores past values for Extrapolator."
	"series stores present and past values for BackwardDifference."

	^self derivative: 3 with: series</body>

<body package="xMath" selector="valueddotWith:">valueddotWith: series 
	"series stores past values for Extrapolator."
	"series stores present and past values for BackwardDifference."

	^self derivative: 2 with: series</body>

<body package="xMath" selector="valuedotWith:">valuedotWith: series 
	"series stores past values for Extrapolator."
	"series stores present and past values for BackwardDifference."

	^self derivative: 1 with: series</body>

<body package="xMath" selector="valueWith:">valueWith: series 
	"series stores past values for Extrapolator."
	"series stores present and past values for BackwardDifference."

	^self derivative: 0 with: series</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id> <category>testing</category>

<body package="xMath" selector="isConstantStepFor:">isConstantStepFor: nsteps 
	| nPastNodes dt tol dti |
	nPastNodes := timeNodes size.
	nPastNodes &lt; nsteps ifTrue: [^false].
	dt := time - (timeNodes at: 1).
	tol := 1.0d-6 * dt abs.
	2 to: nsteps
		do: 
			[:i | 
			dti := (timeNodes at: i - 1)
						- (timeNodes at: i).
			(dti - dt) abs &gt; tol ifTrue: [^false]].
	^true</body>

<body package="xMath" selector="isDecreasingStepFor:">isDecreasingStepFor: nsteps 
	| nPastNodes oneMinusTolFactor dtPast dtNow |
	nPastNodes := timeNodes size.
	nPastNodes &lt; nsteps ifTrue: [^false].
	oneMinusTolFactor := 1.0d - 1.0d-6.
	dtPast := time - (timeNodes at: 1).
	dtPast := dtPast abs.
	2 to: nsteps
		do: 
			[:i | 
			dtNow := dtPast.
			dtPast := (timeNodes at: i - 1)
						- (timeNodes at: i).
			dtPast := dtPast abs.
			dtNow &gt; oneMinusTolFactor * dtPast ifTrue: [^false]].
	^true</body>

<body package="xMath" selector="isIncreasingStepFor:">isIncreasingStepFor: nsteps 
	| nPastNodes onePlusTolFactor dtPast dtNow |
	nPastNodes := timeNodes size.
	nPastNodes &lt; (nsteps + 1) ifTrue: [^false].
	onePlusTolFactor := 1.0d + 1.0d-6.
	dtPast := time - (timeNodes at: 1).
	dtPast := dtPast abs.
	2 to: nsteps + 1
		do: 
			[:i | 
			dtNow := dtPast.
			dtPast := (timeNodes at: i - 1)
						- (timeNodes at: i).
			dtPast := dtPast abs.
			dtNow &lt; (onePlusTolFactor * dtPast) ifTrue: [^false]].
	^true</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExtrapolator class</class-id> <category>calc</category>

<body package="xMath" selector="with:">with: x1
    ^x1</body>

<body package="xMath" selector="with:and:">with: x1 and: x2
    "Extrapolate to present with past values."

    ^2.0 * x1 - x2</body>

<body package="xMath" selector="with:and:and:">with: x1 and: x2 and: x3
    ^3.0 * x1 - (3.0 * x2) + x3</body>

<body package="xMath" selector="with:and:and:and:">with: x1 and: x2 and: x3 and: x4
    ^4.0 * x1 - (6.0 * x2) + (4.0 * x3) - x4</body>

<body package="xMath" selector="with:and:and:and:and:">with: x1 and: x2 and: x3 and: x4 and: x5
    ^5.0 * x1 - (10.0 * x2) + (10.0 * x3) - (5.0 * x4) + x5</body>

<body package="xMath" selector="with:and:and:and:and:and:">with: x1 and: x2 and: x3 and: x4 and: x5 and: x6
    ^6.0 * x1 - (15.0 * x2) + (20.0 * x3) - (15.0 * x4) + (6.0 * x5) - x6</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExtrapolator</class-id> <category>calc</category>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	"
	For method order 3: 
	|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|q(t)	|	=	|q(t1)	| 
	|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qd(t)	|		|q(t2)	| 
	|	1	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qdd(t)	|		|q(t3)	| 
	|	1	(t4 - t)	(t4 - t)^2/2!		(t4 - t)^3/3!	|	|qddd(t)|		|q(t4)	| 
	"

	self instanciateTaylorMatrix.
	1 to: order + 1 do: [:i | self
			formTaylorRow: i
			withTimeNode: i
			derivative: 0]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLinearMultiStepMethod</class-id> <category>accessing</category>

<body package="xMath" selector="firstPastTimeNode">firstPastTimeNode
	^timeNodes at: 1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLinearMultiStepMethod</class-id> <category>calc</category>

<body package="xMath" selector="derivative:at:present:past:presentDerivative:pastDerivative:">derivative: n at: t present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	"Interpolate or extrapolate."
	"dfdt(t) = df0dt + d2f0dt2*(t - t0) + d3f0dt3*(t - t0)^2 / 2! + ..."

	| answer dt dtpower diydti |
	answer := self
				derivative: n
				present: y
				past: ypast
				presentDerivative: ydot
				pastDerivative: ydotpast.
	t = time
		ifFalse: 
			[dt := t - time.
			dtpower := 1.0d.
			n + 1 to: self order
				do: 
					[:i | 
					diydti := self
								derivative: i
								present: y
								past: ypast
								presentDerivative: ydot
								pastDerivative: ydotpast.
					dtpower := dtpower * dt.
					answer isReal
						ifTrue: [answer := answer + (diydti * dtpower * (OneOverFactorials at: i - n))]
						ifFalse: [answer equalSelfPlus: diydti times: dtpower * (OneOverFactorials at: i - n)]]].
	^answer</body>

<body package="xMath" selector="derivative:present:past:presentDerivative:pastDerivative:">derivative: n present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	"Answer nth derivative given present value, past values, present first derivative and past first 
	derivatives"

	self subclassResponsibility</body>

<body package="xMath" selector="valueAt:present:past:presentDerivative:pastDerivative:">valueAt: t present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	^self
		derivative: 0
		at: t
		present: y
		past: ypast
		presentDerivative: ydot
		pastDerivative: ydotpast</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMBackwardDifference</class-id> <category>calc</category>

<body package="xMath" selector="derivative:at:present:past:">derivative: n at: t present: y past: ypast 
	"Interpolate or extrapolate."
	"dfdt(t) = df0dt + d2f0dt2*(t - t0) + d3f0dt3*(t - t0)^2 / 2! + ..."

	| answer dt dtpower diydti |
	answer := self
				derivative: n
				present: y
				past: ypast.
	t = time
		ifFalse: 
			[dt := t - time.
			dtpower := 1.0d.
			n + 1 to: self order
				do: 
					[:i | 
					diydti := self
								derivative: i
								present: y
								past: ypast.
					dtpower := dtpower * dt.
					answer isReal
						ifTrue: [answer := answer + (diydti * dtpower * (OneOverFactorials at: i - n))]
						ifFalse: [answer equalSelfPlus: diydti times: dtpower * (OneOverFactorials at: i - n)]]].
	^answer</body>

<body package="xMath" selector="derivative:present:past:">derivative: i present: y past: ypast 
	"Answer ith derivative given present value and past values."

	| series |
	i == 0 ifTrue: [^y copy].
	series := StMArray new: order + 1.
	series at: 1 put: y.
	2 to: order + 1 do: [:j | series at: j put: (ypast at: j - 1)].
	^(operatorMatrix at: i + 1)
		dot: series</body>

<body package="xMath" selector="derivative:present:past:presentDerivative:pastDerivative:">derivative: n present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	^self
		derivative: n
		present: y
		past: ypast</body>

<body package="xMath" selector="derivative:with:">derivative: i with: series 
	"Answer ith derivative given present value and past values in series."

	i == 0 ifTrue: [^(series at: 1) copy].
	^super derivative: i with: series</body>

<body package="xMath" selector="formSmallerTaylorMatrix">formSmallerTaylorMatrix
	"
	This form is numerically more stable and is prefered over the full Taylor Matrix. 
	For method order 3: 
	|	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|	=	|q(t1) - q(t)	| 
	|	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	| 
	|	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3) - q(t)	| 
	"

	self instanciateSmallerTaylorMatrix.
	1 to: order do: [:i | self
			formSmallerTaylorRow: i
			withTimeNode: i
			derivative: 0]</body>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	"
	For method order 3: 
	|	1		0		0				0		|	|q(t)	|	=	|q(t)	| 
	|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1)	| 
	|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2)	| 
	|	1	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3)	| 
	"

	self instanciateTaylorMatrix.
	self formDegenerateTaylorRow: 1.
	2 to: order + 1 do: [:i | self
			formTaylorRow: i
			withTimeNode: i - 1
			derivative: 0]</body>

<body package="xMath" selector="pvdotpv">pvdotpv
	^operatorMatrix at: 2 and: 1</body>

<body package="xMath" selector="valueAt:present:past:">valueAt: t present: y past: ypast 
	^self
		derivative: 0
		at: t
		present: y
		past: ypast</body>

<body package="xMath" selector="valuedotWith:past:">valuedotWith: y past: ypast 
	^self
		derivative: 1
		present: y
		past: ypast</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStableBackwardDifference</class-id> <category>accessing</category>

<body package="xMath" selector="order:">order: integer 
	"Method order of formula."

	order := integer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStableBackwardDifference</class-id> <category>calc</category>

<body package="xMath" selector="derivative:at:present:past:">derivative: n at: t present: y past: ypast 
	"Interpolate or extrapolate."
	"dfdt(t) = df0dt + d2f0dt2*(t - t0) + d3f0dt3*(t - t0)^2 / 2! + ..."

	| answer dt dtpower diydti |
	answer := self
				derivative: n
				present: y
				past: ypast.
	t = time
		ifFalse: 
			[dt := t - time.
			dtpower := 1.0d.
			n + 1 to: self order
				do: 
					[:i | 
					diydti := self
								derivative: i
								present: y
								past: ypast.
					dtpower := dtpower * dt.
					answer isReal
						ifTrue: [answer := answer + (diydti * dtpower * (OneOverFactorials at: i - n))]
						ifFalse: [answer equalSelfPlus: diydti times: dtpower * (OneOverFactorials at: i - n)]]].
	^answer</body>

<body package="xMath" selector="derivative:present:past1:">derivative: i present: y past1: ypast 
	"Answer ith derivative given present value and past values."

	| series |
	i == 0 ifTrue: [^y copy].
	series := StMArray new: order.
	1 to: order do: [:j | series at: j put: (ypast at: j)
				- y].
	^(operatorMatrix at: i)
		dot: series</body>

<body package="xMath" selector="derivative:present:past:">derivative: i present: y past: ypast 
	"Answer ith derivative given present value and past values."

	| series |
	^i == 0
		ifTrue: [y copy]
		ifFalse: [i &lt;= order
				ifTrue: 
					[series := StMArray new: order.
					1 to: order do: [:j | series at: j put: (ypast at: j)
								- y].
					(operatorMatrix at: i)
						dot: series]
				ifFalse: [y zeroCopy]]</body>

<body package="xMath" selector="derivative:present:past:presentDerivative:pastDerivative:">derivative: n present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	^self
		derivative: n
		present: y
		past: ypast</body>

<body package="xMath" selector="derivative:with:">derivative: i with: series 
	| y ypast |
	y := series at: 1.
	ypast := series copyFrom: 2 to: order + 1.
	^self
		derivative: i
		present: y
		past: ypast</body>

<body package="xMath" selector="formSmallerTaylorMatrix">formSmallerTaylorMatrix
	"
	This form is numerically more stable and is prefered over the full Taylor Matrix. 
	For method order 3: 
	|	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|	=	|q(t1) - q(t)	| 
	|	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	| 
	|	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3) - q(t)	| 
	"

	self instanciateSmallerTaylorMatrix.
	1 to: order do: [:i | self
			formSmallerTaylorRow: i
			withTimeNode: i
			derivative: 0]</body>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	"
	This form is numerically more stable and is prefered over the full Taylor Matrix. 
	For method order 3: 
	|	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|	=	|q(t1) - q(t)	| 
	|	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	| 
	|	(t3 - t)	(t3 - t)^2/2!		(t3 - t)^3/3!	|	|qddd(t)|		|q(t3) - q(t)	| 
	"

	self instanciateTaylorMatrix.
	1 to: order do: [:i | self
			formTaylorRow: i
			withTimeNode: i
			derivative: 0]</body>

<body package="xMath" selector="formTaylorRow:withTimeNode:derivative:">formTaylorRow: i withTimeNode: ii derivative: k 
	| rowi hi hipower aij |
	rowi := taylorMatrix at: i.
	k &gt; 0
		ifTrue: 
			[1 to: k - 1 do: [:j | rowi at: j put: 0.0d].
			rowi at: k put: 1.0d].
	hi := (timeNodes at: ii)
				- time.
	hipower := 1.0d.
	k + 1 to: order
		do: 
			[:j | 
			hipower := hipower * hi.
			aij := hipower * (OneOverFactorials at: j - k).
			rowi at: j put: aij]</body>

<body package="xMath" selector="instanciateTaylorMatrix">instanciateTaylorMatrix
	(taylorMatrix isNil or: [taylorMatrix nrow ~= order])
		ifTrue: [taylorMatrix := StMFullMatrix new: order by: order]</body>

<body package="xMath" selector="pvdotpv">pvdotpv
	"pvdotpv := operatorMatrix timesColumn: #(-1.0d ... -1.0d)."

	| row1 sum |
	row1 := operatorMatrix at: 1.
	sum := 0.0d.
	1 to: order do: [:i | sum := sum - (row1 at: i)].
	^sum</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSingularMatrixError class</class-id> <category>testing</category>

<body package="xMath" selector="mayResume">mayResume
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSingularMatrixError class</class-id> <category>class initialization</category>

<body package="xMath" selector="initialize">initialize
	"StMSingularMatrixError initialize"

	StMSingularMatrixError 
		notifierString: #'Singular Matrix Error' &lt;&lt; #'CADSM.UI' 
				&gt;&gt; 'Singular Matrix Error'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMNewtonRaphson2</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	dxNorms := OrderedCollection new.
	dxTol := StMMachineAccuracy OfDoubleTimesFour.
	yNorms := OrderedCollection new.
	yNormTol := 1.0d-30 "StMMachineAccuracy OfDoubleTimesFour".
	iterMax := 100.
	twoAlp := 2.0d-4</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	"setIndices is a fast way of clearing anOrderedCollection."

	iterNo := 0.
	nDivergence := 0.
	nBackTracking := 0.
	dxNorms setIndices.
	yNorms setIndices.
	yNormOld := StMMachineAccuracy OfLargestDouble</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNewtonRaphson2</class-id> <category>accessing</category>

<body package="xMath" selector="dxTol:">dxTol: tol 
	dxTol := tol</body>

<body package="xMath" selector="iterMax:">iterMax: integer 
	iterMax := integer</body>

<body package="xMath" selector="system:">system: sys 
	system := sys</body>

<body package="xMath" selector="x">x
	^x</body>

<body package="xMath" selector="x:">x: aObject 
	x := aObject</body>

<body package="xMath" selector="yNormTol:">yNormTol: tol 
	yNormTol := tol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNewtonRaphson2</class-id> <category>solving</category>

<body package="xMath" selector="askSystemToUpdate">askSystemToUpdate
	system updateForNewtonRaphson</body>

<body package="xMath" selector="calcdxNorm">calcdxNorm
	self subclassResponsibility</body>

<body package="xMath" selector="calcDXNormImproveRootCalcYNorm">calcDXNormImproveRootCalcYNorm
	self calcdxNorm.
	dxNorms add: dxNorm.
	xold := x.
	self xEqualxoldPlusdx.
	self passRootToSystem.
	self askSystemToUpdate.
	Processor yield.
	self fillY.
	self calcyNorm.
	yNorms add: yNorm.
	yNormOld := yNorm</body>

<body package="xMath" selector="calcDXNormImproveRootMinimizeYNorm">calcDXNormImproveRootMinimizeYNorm
	self calcdxNorm.
	dxNorms add: dxNorm.
	xold := x.
	self xEqualxoldPlusdx.
	self passRootToSystem.
	self askSystemToUpdate.
	Processor yield.
	self fillY.
	self calcyNorm.
	yNorm &gt; yNormTol ifTrue: [yNorm / yNormOld &lt;= (1.0d - twoAlp) ifFalse: [self doBackTracking]].
	yNorms add: yNorm.
	yNormOld := yNorm</body>

<body package="xMath" selector="calcyNorm">calcyNorm
	self subclassResponsibility</body>

<body package="xMath" selector="doBackTracking">doBackTracking
	"Ref: Numerical Recipies in C, 2nd Ed. p. 383-5."
	"Use gprime(0) = -2*g(0)."

	| g0 glam lamPast glamPast rhs1 rhs2 factor lamSq lamPastSq a b lamMin lamMax |
	g0 := yNormOld.
	glam := yNorm.
	lamPast := 1.0d.
	nBackTracking := nBackTracking + 1.
	lam := g0 / (glam + g0).
	lam := lam max: 0.1d.
	self xEqualxoldPlusdxTimeslam.
	self passRootToSystem.
	self askSystemToUpdate.
	self fillY.
	self calcyNorm.
	[yNorm / yNormOld &lt;= (1.0d - (twoAlp * lam))]
		whileFalse: 
			[glamPast := glam.
			glam := yNorm.
			rhs1 := glam + (2.0d * lam - 1.0d * g0).
			rhs2 := glamPast + (2.0d * lamPast - 1.0d * g0).
			factor := 1.0d / (lam - lamPast).
			lamSq := lam * lam.
			lamPastSq := lamPast * lamPast.
			a := factor * (rhs1 / lamSq - (rhs2 / lamPastSq)).
			b := factor * (0.0d - rhs1 * lamPast / lamSq + (rhs2 * lam / lamPastSq)).
			lamPast := lam.
			nBackTracking := nBackTracking + 1.
			lam := 0.0d - b + (b * b + (6.0d * a * g0)) sqrt / (3.0d * a).
			lamMin := 0.1d * lamPast.
			lamMax := 0.5d * lamPast.
			lam &lt; lamMin
				ifTrue: [lam := lamMin]
				ifFalse: [lam &gt; lamMax ifTrue: [lam := lamMax]].
			self xEqualxoldPlusdxTimeslam.
			self passRootToSystem.
			self askSystemToUpdate.
			self fillY.
			self calcyNorm].
	self dxEqualdxTimeslam</body>

<body package="xMath" selector="dxEqualdxTimeslam">dxEqualdxTimeslam
	"New dx is found from backtracking."

	dxNorms removeLast.
	self calcdxNorm.
	dxNorms add: dxNorm</body>

<body package="xMath" selector="fillPyPx">fillPyPx
	self subclassResponsibility</body>

<body package="xMath" selector="fillY">fillY
	self subclassResponsibility</body>

<body package="xMath" selector="incrementIterNo">incrementIterNo
	iterNo := iterNo + 1.
	iterNo &gt; iterMax
		ifTrue: 
			[self reportStats.
			MaximumIterationError raiseSignal]</body>

<body package="xMath" selector="isConverged">isConverged
	^self isConvergedToNumericalLimit</body>

<body package="xMath" selector="isConvergedToNumericalLimit">isConvergedToNumericalLimit
	"worthIterating is less stringent with IterNo."

	"nDivergenceMax is the number of small divergences allowed."

	| tooLargeTol smallEnoughTol nDecade dxNormIterNo dxNormIterNoOld farTooLargeError worthIterating stillConverging nDivergenceMax |
	tooLargeTol := 1.0d-2.
	smallEnoughTol := StMMachineAccuracy OfDouble.
	nDecade := (tooLargeTol / smallEnoughTol) log.
	nDivergenceMax := 3.
	dxNormIterNo := dxNorms at: iterNo.
	^iterNo &gt; 1 
		ifTrue: 
			[dxNormIterNoOld := dxNorms at: iterNo - 1.
			farTooLargeError := dxNormIterNo &gt; tooLargeTol.
			worthIterating := dxNormIterNo 
						&gt; (smallEnoughTol * (10.0d raisedTo: (iterNo - 1) / iterMax * nDecade)).
			stillConverging := dxNormIterNo &lt; (0.5 * dxNormIterNoOld) 
						ifTrue: [true]
						ifFalse: 
							[farTooLargeError ifFalse: [nDivergence := nDivergence + 1].
							nDivergence &lt; nDivergenceMax].
			(farTooLargeError | (worthIterating &amp; stillConverging)) not]
		ifFalse: 
			[worthIterating := dxNormIterNo &gt; smallEnoughTol.
			worthIterating not]</body>

<body package="xMath" selector="isConvergedToNumericalLimit1">isConvergedToNumericalLimit1
	"worthIterating is less stringent with IterNo."
	"nDivergenceMax is the number of small divergences allowed."

	| tooLargeTol smallEnoughTol nDecade dxNormIterNo dxNormIterNoOld farTooLargeError worthIterating stillConverging nDivergenceMax |
	tooLargeTol := 1.0d.
	smallEnoughTol := 1.0d-18.
	nDecade := (tooLargeTol / smallEnoughTol) log.
	nDivergenceMax := 3.
	dxNormIterNo := dxNorms at: iterNo.
	^iterNo &gt; 1
		ifTrue: 
			[dxNormIterNoOld := dxNorms at: iterNo - 1.
			farTooLargeError := dxNormIterNo &gt; tooLargeTol.
			worthIterating := dxNormIterNo &gt; (smallEnoughTol * (10.0d raisedTo: iterNo - 1 / iterMax * nDecade)).
			stillConverging := dxNormIterNo &lt; dxNormIterNoOld
						ifTrue: [true]
						ifFalse: 
							[farTooLargeError ifFalse: [nDivergence := nDivergence + 1].
							nDivergence &lt; nDivergenceMax].
			(farTooLargeError | (worthIterating &amp; stillConverging)) not]
		ifFalse: 
			[worthIterating := dxNormIterNo &gt; smallEnoughTol.
			worthIterating not]</body>

<body package="xMath" selector="isConvergedToNumericalLimit2">isConvergedToNumericalLimit2
	"worthIterating is less stringent with IterNo."

	"nDivergenceMax is the number of small divergences allowed."

	| tooLargeTol smallEnoughTol nDecade dxNormIterNo dxNormIterNoOld farTooLargeError worthIterating stillConverging nDivergenceMax |
	tooLargeTol := 1.0d.
	smallEnoughTol := StMMachineAccuracy OfDouble.
	nDecade := (tooLargeTol / smallEnoughTol) log.
	nDivergenceMax := 3.
	dxNormIterNo := dxNorms at: iterNo.
	^iterNo &gt; 1 
		ifTrue: 
			[dxNormIterNoOld := dxNorms at: iterNo - 1.
			farTooLargeError := dxNormIterNo &gt; tooLargeTol.
			worthIterating := dxNormIterNo 
						&gt; (smallEnoughTol * (10.0d raisedTo: (iterNo - 1) / iterMax * nDecade)).
			stillConverging := dxNormIterNo &lt; (0.5 * dxNormIterNoOld) 
						ifTrue: [true]
						ifFalse: 
							[farTooLargeError ifFalse: [nDivergence := nDivergence + 1].
							nDivergence &lt; nDivergenceMax].
			(farTooLargeError | (worthIterating &amp; stillConverging)) not]
		ifFalse: 
			[worthIterating := dxNormIterNo &gt; smallEnoughTol.
			worthIterating not]</body>

<body package="xMath" selector="iterate">iterate
	"
	Do not skip matrix solution even when yNorm is very small. 
	This avoids unexpected behaviors when convergence is still 
	possible. 
	
	Do not skip redundant constraint removal even when yNorm is 
	zero. 
	"

	iterNo := 0.
	self fillY.
	self calcyNorm.
	yNorms add: yNorm.
	
	[self incrementIterNo.
	self fillPyPx.
	self solveEquations.
	self calcDXNormImproveRootCalcYNorm.
	self isConverged] whileFalse</body>

<body package="xMath" selector="iterateWithBackTracking">iterateWithBackTracking
	iterNo := 0.
	self fillY.
	self calcyNorm.
	yNorms add: yNorm.
	yNorm &lt; yNormTol ifTrue: ["Initial x is root."
		^self].
	
	[self incrementIterNo.
	self fillPyPx.
	self solveEquations.
	self calcDXNormImproveRootMinimizeYNorm.
	self isConverged] whileFalse</body>

<body package="xMath" selector="passRootToSystem">passRootToSystem
	system dx: dx x: x</body>

<body package="xMath" selector="postRun">postRun
	system postNewtonRaphson</body>

<body package="xMath" selector="preRun">preRun
	system preNewtonRaphson</body>

<body package="xMath" selector="reportStats">reportStats
	statistics at: #iterNo put: iterNo.
	system useNewtonRaphsonStats: statistics</body>

<body package="xMath" selector="run">run
	self preRun.
	self initializeLocally.
	self initializeGlobally.
	self iterate.
	self finalize.
	self reportStats.
	self postRun.
	^x</body>

<body package="xMath" selector="runWithBackTracking">runWithBackTracking
	self preRun.
	self initializeLocally.
	self initializeGlobally.
	self iterateWithBackTracking.
	self finalize.
	self reportStats.
	self postRun.
	^x</body>

<body package="xMath" selector="solveEquations">solveEquations
	self subclassResponsibility</body>

<body package="xMath" selector="xEqualxoldPlusdx">xEqualxoldPlusdx
	self subclassResponsibility</body>

<body package="xMath" selector="xEqualxoldPlusdxTimeslam">xEqualxoldPlusdxTimeslam
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMVectorNewtonRaphson2</class-id> <category>initialize-release</category>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	system fillVarVector: x</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVectorNewtonRaphson2</class-id> <category>solving</category>

<body package="xMath" selector="basicSolveEquations">basicSolveEquations
"	self toDebugTxtShowContextFrom: 1 to: 100."
	dx := matrixSolver 
				solve: pypx
				with: y negated
				saveOriginal: false</body>

<body package="xMath" selector="calcdxNorm">calcdxNorm
	"Subclasses can modify calculation of dxNorm."

	dxNorm := dx rootMeanSquare</body>

<body package="xMath" selector="calcyNorm">calcyNorm
	"Subclasses can modify calculation of yNorm."

	yNorm := 0.5d * y sumOfSquares</body>

<body package="xMath" selector="dxEqualdxTimeslam">dxEqualdxTimeslam
	dx magnifySelf: lam.
	super dxEqualdxTimeslam</body>

<body package="xMath" selector="fillPyPx">fillPyPx
	system fillJacobian: pypx</body>

<body package="xMath" selector="fillY">fillY
	system fillErrorVector: y</body>

<body package="xMath" selector="handleSingularMatrix">handleSingularMatrix
	self error: 'Singular matrix encountered.'</body>

<body package="xMath" selector="solveEquations">solveEquations
	| debug |
	debug := false.
	debug ifTrue: [self outputSpreadsheet].
	[self basicSolveEquations] on: StMSingularMatrixError
		do: [:ex | self handleSingularMatrix]</body>

<body package="xMath" selector="xEqualxoldPlusdx">xEqualxoldPlusdx
	x := xold plusFullColumn: dx</body>

<body package="xMath" selector="xEqualxoldPlusdxTimeslam">xEqualxoldPlusdxTimeslam
	x := xold plusFullColumn: dx times: lam</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVectorNewtonRaphson2</class-id> <category>accessing</category>

<body package="xMath" selector="matrixSolver:">matrixSolver: matSolver 
	matrixSolver := matSolver</body>

<body package="xMath" selector="matrixSolverClass">matrixSolverClass
	^StMGEFullMatParPv3</body>

<body package="xMath" selector="pypx:">pypx: mat 
	pypx := mat</body>

<body package="xMath" selector="x:">x: col 
	x := col asFullColumn</body>

<body package="xMath" selector="y:">y: col 
	y := col asFullColumn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVectorNewtonRaphson2</class-id> <category>printing</category>

<body package="xMath" selector="outputSpreadsheet">outputSpreadsheet
	| writeStream aij aijString yiString |
	writeStream := 'spreadsheetst.csv' asFilename writeStream.
	
	[1 to: pypx nrow
		do: 
			[:i | 
			1 to: pypx ncol
				do: 
					[:j | 
					aij := pypx at: i and: j.
					aij == nil ifTrue: [aij := 0.0d].
					aijString := aij printStringMax.
					aijString last == $d 
						ifTrue: [aijString := aijString copyUpTo: $d]
						ifFalse: [aijString replaceAll: $d with: $e].
					writeStream nextPutAll: aijString.
					writeStream tab].
			writeStream tab.
			yiString := (y at: i) printStringMax.
			yiString last == $d 
				ifTrue: [yiString replaceAll: $d with: Character space]
				ifFalse: [yiString replaceAll: $d with: $e].
			writeStream nextPutAll: yiString.
			writeStream cr]] 
			ensure: 
				[writeStream
					flush;
					close]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSpecialLinearAlgebra</class-id> <category>accessing</category>

<body package="xMath" selector="at:and:put:">at: i and: j put: aNumber 
	"Special vectors and matrices are to be read only."

	self shouldNotImplement</body>

<body package="xMath" selector="at:put:">at: i put: aNumber 
	"Special vectors and matrices are to be read only."

	self shouldNotImplement</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMVerySparseVector</class-id> <category>accessing</category>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^fullsize</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMZeroVector class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:">new: aInteger 
	^(super basicNew: 0)
		initialize: aInteger</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMZeroVector</class-id> <category>initialize - release</category>

<body package="xMath" selector="initialize:">initialize: aInteger 
	size := aInteger</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroVector</class-id> <category>accessing</category>

<body package="xMath" selector="at:">at: aInteger 
	^self elementClass zero</body>

<body package="xMath" selector="size">size
	^size</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroVector</class-id> <category>basic ops *</category>

<body package="xMath" selector="productFromTranspose:">productFromTranspose: aObject 
	^aObject transposeTimesZeroVector: self</body>

<body package="xMath" selector="transposeTimesDiagonalMatrix:">transposeTimesDiagonalMatrix: aDiagonalMatrix 
	"aTb := a(i)b(i,j) sum i."

	^self class new: aDiagonalMatrix ncol</body>

<body package="xMath" selector="transposeTimesFullMatrix:">transposeTimesFullMatrix: aFullMatrix 
	"aTb := a(i)b(i,j) sum i."

	^self class new: aFullMatrix ncol</body>

<body package="xMath" selector="transposeTimesZeroMatrix:">transposeTimesZeroMatrix: aZeroMatrix 
	"aT*b = a(i)b(i,j) sum i."

	^self class new: aZeroMatrix ncol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroVector</class-id> <category>ops on self</category>

<body package="xMath" selector="magnifySelf:">magnifySelf: aNumber 
	"Do nothing."</body>

<body package="xMath" selector="replaceElementsFrom:to:withArray:startingAt:">replaceElementsFrom: i1 to: i2 withArray: aArray startingAt: ii1 
	| newArray |
	i2 - i1 + 1 == size
		ifTrue: [newArray := aArray copyFrom: ii1 to: ii1 + size - 1]
		ifFalse: 
			[newArray := aArray class new: size.
			newArray zeroSelf.
			newArray
				replaceFrom: i1
				to: i2
				with: aArray
				startingAt: ii1].
	self become: newArray</body>

<body package="xMath" selector="replaceFrom:to:with:startingAt:">replaceFrom: start to: stop with: replacement startingAt: repStart 
	"This destructively replaces elements from start to stop in the 
	receiver starting at index, repStart, in the collection, replacement. 
	Answer the receiver. No range checks are performed, but 
	overlapping replacements are handled correctly."

	^replacement
		startingAt: repStart
		replaceElementsIn: self
		from: start
		to: stop</body>

<body package="xMath" selector="startingAt:times:replaceElementsIn:from:to:">startingAt: i3 times: aNumber replaceElementsIn: aVector from: i1 to: i2 
	"Used for double dispatching."
	"See its sender and the message it sends."

	^aVector
		replaceFrom: i1
		to: i2
		withZeroVector: self
		startingAt: i3
		times: aNumber</body>

<body package="xMath" selector="startingAt:times:sumFromThenReplaceElementsIn:from:to:">startingAt: ii1 times: aNumber sumFromThenReplaceElementsIn: aVector from: i1 to: i2 
	"Do nothing."</body>

<body package="xMath" selector="startingAt:to:times:replaceElementsIn:from:and:">startingAt: i3 to: i4 times: aNumber replaceElementsIn: aMatrix from: i1 and: j1 
	"Used for double dispatching."
	"See its sender and the message it sends."

	^aMatrix
		replaceFrom: i1
		and: j1
		withZeroVector: self
		startingAt: i3
		to: i4
		times: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroVector</class-id> <category>converting</category>

<body package="xMath" selector="asZeroVector">asZeroVector
	^self</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSpecialMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^self nrow * self ncol</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTransposeMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^originalMatrix numberOfElements</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIdentityMatrix class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:">new: aInteger 
	^(super basicNew: 0)
		initialize: aInteger</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>initialize - release</category>

<body package="xMath" selector="initialize:">initialize: aInteger 
	nrow := aInteger</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="at:and:">at: i and: j 
	^i == j
		ifTrue: [self elementClass unity]
		ifFalse: [self elementClass zero]</body>

<body package="xMath" selector="ncol">ncol
	^nrow</body>

<body package="xMath" selector="nrow">nrow
	^nrow</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^nrow * nrow</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>basic ops *</category>

<body package="xMath" selector="*">* anObject 
	^anObject</body>

<body package="xMath" selector="productFromTranspose:">productFromTranspose: aObject 
	^aObject transpose</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>testing</category>

<body package="xMath" selector="isDiagonal">isDiagonal
	^true</body>

<body package="xMath" selector="isIdentity">isIdentity
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>converting</category>

<body package="xMath" selector="asIdentityMatrix">asIdentityMatrix
	^self</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIdentityMatrix</class-id> <category>ops on self</category>

<body package="xMath" selector="startingAt:and:replaceElementsIn:from:to:">startingAt: i3 and: j3 replaceElementsIn: aVector from: i1 to: i2 
	"OK to use FullMatrix version."

	^aVector
		replaceFrom: i1
		to: i2
		withFullMatrix: self
		startingAt: i3
		and: j3</body>

<body package="xMath" selector="startingAt:and:sumFromThenReplaceElementsIn:from:and:to:and:">startingAt: ii1 and: jj1 sumFromThenReplaceElementsIn: aMatrix from: i1 and: j1 to: i2 and: j2 
	"This destructively replaces elements from start to stop in the 
	collection starting at index, repStart, in the receiver. 
	Answer the collection."

	^aMatrix
		replaceFrom: i1
		and: j1
		to: i2
		and: j2
		withSelfPlusIdentityMatrix: self
		startingAt: ii1
		and: jj1
		times: self elementClass unity</body>

<body package="xMath" selector="startingAt:and:times:replaceElementsIn:from:to:">startingAt: i3 and: j3 times: aNumber replaceElementsIn: aVector from: i1 to: i2 
	"OK to use FullMatrix version."

	^aVector
		replaceFrom: i1
		to: i2
		withFullMatrix: self
		startingAt: i3
		and: j3
		times: aNumber</body>

<body package="xMath" selector="startingAt:and:times:sumFromThenReplaceElementsIn:from:and:to:and:">startingAt: i3 and: j3 times: aNumber sumFromThenReplaceElementsIn: aMatrix from: i1 and: j1 to: i2 and: j2 
	"This destructively replaces elements from start to stop in the 
	collection starting at index, repStart, in the receiver. 
	Answer the collection."

	^aMatrix
		replaceFrom: i1
		and: j1
		to: i2
		and: j2
		withSelfPlusIdentityMatrix: self
		startingAt: i3
		and: j3
		times: aNumber</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArray class</class-id> <category>examples</category>

<body package="xMath" selector="aaaa">aaaa
	"self halt. StMArray aaaa."

	| vector copy |
"	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d)."
	vector := #($a 2.0d 'aaaa' 4.0d).
	copy := vector copy.
	copy at: 1 put: 11111.
	^copy = vector</body>

<body package="xMath" selector="example0">example0
	"self halt. self example0."

	| n vector |
	n := 10.
	vector := StMFullColumn new: n.
	vector size = n ifFalse: [self error: 'Check this.'].
	vector nrow = n ifFalse: [self error: 'Check this.'].
	vector ncol = 1 ifFalse: [self error: 'Check this.'].
	vector numberOfElements = n ifFalse: [self error: 'Check this.'].
	1 to: n do: [:i | vector at: i put: i asDouble].
	vector maxElement = n asDouble ifFalse: [self error: 'Check this.'].
	vector minAndMaxValues = (Array with: 1 with: n) ifFalse: [self error: 'Check this.'].
	vector sumOfElements = (vector inject: 0.0d into: [:sum :element | sum + element]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector inject: 0.0d into: [:ssq :element | ssq + (element * element)]) ifFalse: [self error: 'Check this.'].
	vector sumOfSquares = (vector sumOfElementsRaisedTo: 2) ifFalse: [self error: 'Check this.'].
	vector rootMeanSquare = (vector sumOfSquares / n) sqrt ifFalse: [self error: 'Check this.'].
	vector length = (vector normL: 2) ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="example0a">example0a
	"self halt. self example0a."

	| vector vector2 vector3 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf isZero ifFalse: [self error: 'Check this.'].
	(vector3 magnifySelf: 0.0d) isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector at: 1.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector at: 1.
	vector2 = vector negated ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="example1">example1
	"self halt. self example1."

	| vector vector2 vector3 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn new: 4.
	vector2 at: 1 put: 1.0d.
	vector2 at: 2 put: 2.0d.
	vector2 at: 3 put: 3.0d.
	vector2 at: 4 put: 4.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector3 := vector copy.
	vector2 = vector3 ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 putFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 plusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 plusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfPlusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfPlusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d plusFullVector: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d plusFullVector: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d plusFullVector: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 at: 1 minusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 at: 1 minusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfMinusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfMinusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 equalSelfTimes: 1.0d minusFullVector: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 1.0d minusFullVector: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 equalSelfTimes: 2.0d minusFullVector: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="example2">example2
	"self halt. self example2."

	| vector vector2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 plusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 plusFullColumn: vector times: 1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 0.0d plusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d plusFullColumn: vector times: -1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullColumn: vector.
	vector2 = vector negated ifFalse: [self error: 'Check this.'].
	vector2 zeroSelf.
	vector2 := vector2 minusFullColumn: vector times: 0.0d.
	vector2 isZero ifFalse: [self error: 'Check this.'].
	vector2 := vector2 minusFullColumn: vector times: -1.0d.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 2.0d minusFullColumn: vector.
	vector2 = vector ifFalse: [self error: 'Check this.'].
	vector2 := vector2 times: 1.0d minusFullColumn: vector times: 1.0d.
	vector2 isZero ifFalse: [self error: 'Check this.']</body>

<body package="xMath" selector="example2a">example2a
	"self halt. self example2a."
	"StMFullColumn(-5.5d -3.5d -1.5d 0.5d)"

	| fullCol fullCol2 dum |
	fullCol := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	fullCol2 := StMFullColumn newWithElements: #(4.0d 3.0d 2.0d 1.0d).
	dum := (StMFullColumn zero: 4).
	dum := (fullCol times: 0.5d)
				minusFullColumn: dum.
	dum := (fullCol2 times: 0.5d)
				minusFullColumn: dum.
	dum := fullCol2 negated minusFullColumn: dum.
	^dum</body>

<body package="xMath" selector="example2b">example2b
	"self halt. self example2b."
	"StMFullColumn(-5.5d -3.5d -1.5d 0.5d)"

	| fullCol fullCol2 dum |
	fullCol := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	fullCol2 := StMFullColumn newWithElements: #(4.0d 3.0d 2.0d 1.0d).
	dum := (StMFullColumn zero: 4).
	dum equalSelfPlusFullColumn: fullCol.
	dum equalSelfMinusFullColumn: fullCol.
	dum equalSelfPlusFullColumn: fullCol2 times: 2.0d.
	dum equalSelfMinusFullColumn: fullCol2 times: 2.0d.
	^dum</body>

<body package="xMath" selector="example3">example3
	"self halt. self example3."
	"84.720732530713d"

	| matrix matrix2 dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	matrix2 := StMFullMatrix new: 3 by: 3.
	1 to: matrix2 nrow do: [:i | 1 to: matrix2 ncol do: [:j | matrix2 at: i and: j put: (matrix at: i and: j)]].
	matrix2 magnifySelf: 1.5d.
	dum := 0.0d.
	dum := matrix2 rootMeanSquare + dum.
	dum := matrix2 maxElement + dum.
	^dum</body>

<body package="xMath" selector="example4">example4
	"self halt. self example4."
	"#(#(181.5d 198.0d 214.5d) #(346.5d 363.0d 379.5d) #(511.5d 528.0d 544.5d))"

	| matrix matrix2 dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(110.0d 120.0d 130.0d) #(210.0d 220.0d 230.0d) #(310.0d 320.0d 330.0d)).
	dum := StMFullMatrix newWithElements: #(#(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d)).
	dum := ((matrix times: 1.0d/ 2.0d) plusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := ((matrix times: 1.0d/ 2.0d) plusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := ((matrix times: 1.0d/ 2.0d) plusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	dum := (matrix plusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := (matrix plusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := (matrix plusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	dum := (matrix negated plusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := (matrix negated plusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := (matrix negated plusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	^dum</body>

<body package="xMath" selector="example4a">example4a
	"self halt. self example4a."
	"#(#(-148.5d -162.0d -175.5d) #(-283.5d -297.0d -310.5d) #(-418.5d -432.0d -445.5d))"

	| matrix matrix2 dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(110.0d 120.0d 130.0d) #(210.0d 220.0d 230.0d) #(310.0d 320.0d 330.0d)).
	dum := StMFullMatrix newWithElements: #(#(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d)).
	dum := ((matrix times: 1.0d/ 2.0d) minusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := ((matrix times: 1.0d/ 2.0d) minusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := ((matrix times: 1.0d/ 2.0d) minusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	dum := (matrix minusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := (matrix minusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := (matrix minusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	dum := (matrix negated minusFullMatrix: (matrix2 times: 1.0d/ 2.0d)) plusFullMatrix: dum.
	dum := (matrix negated minusFullMatrix: matrix2) plusFullMatrix: dum.
	dum := (matrix negated minusFullMatrix: matrix2 negated) plusFullMatrix: dum.
	^dum</body>

<body package="xMath" selector="example5">example5
	"self halt. self example5."
	" StMFullMatrix(StMFullRow(227.33333333333d 254.0d 280.66666666667d) StMFullRow(428.0d 454.66666666667d 481.33333333333d) StMFullRow(628.66666666667d 655.33333333333d 682.0d))"

	| matrix matrix2 matrix3 dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(110.0d 120.0d 130.0d) #(210.0d 220.0d 230.0d) #(310.0d 320.0d 330.0d)).
	matrix3 := matrix transpose.
	dum := StMFullMatrix newWithElements: #(#(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d) #(0.0d 0.0d 0.0d)).
	dum := ((matrix3 times: 1.0d / 3.0d) plusFullMatrix: (matrix2 times: 1.0d / 3.0d)) plusFullMatrix: dum.
	dum := (matrix2 plusFullMatrix: matrix3) plusFullMatrix: dum.
	dum := ((matrix3 times: 1.0d / 3.0d) minusFullMatrix: (matrix2 times: 1.0d / 3.0d)) plusFullMatrix: dum.
	dum := (matrix2 minusFullMatrix: matrix3) plusFullMatrix: dum.
	^dum</body>

<body package="xMath" selector="example6">example6
	"self halt. self example6."

	| vector matrix answer1 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesFullColumn: vector.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d) #(21.0d) #(31.0d) #(41.0d)).
	answer1 := matrix timesFullRow: vector transpose.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix transpose timesFullColumn: vector.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := matrix transpose timesFullRow: vector transpose.
	^answer1</body>

<body package="xMath" selector="example7">example7
	"self halt. self example7."

	| vector vector2 answer1 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	vector2 := StMFullColumn newWithElements: #(1 2 3 4).
	answer1 := vector2 timesFullColumn: vector.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	vector2 := StMFullColumn newWithElements: #(1 2 3 4).
	answer1 := vector2 timesFullRow: vector transpose.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn newWithElements: #(1 2 3 4).
	answer1 := vector2 transpose timesFullColumn: vector.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	vector2 := StMFullColumn newWithElements: #(1 2 3 4).
	answer1 := vector2 transpose timesFullRow: vector transpose.
	^answer1</body>

<body package="xMath" selector="example8">example8
	"self halt. self example8."

	| matrix matrix2 answer1 |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	answer1 := matrix timesFullMatrix: matrix2.
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix timesFullMatrix: matrix2 transpose.
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix transpose timesFullMatrix: matrix2.
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d)).
	matrix2 := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := matrix transpose timesFullMatrix: matrix2 transpose.
	^answer1</body>

<body package="xMath" selector="example9">example9
	"self halt. self example9."

	| vector matrix answer1 answer2 |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := vector timesFullMatrix: matrix.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d) #(21.0d) #(31.0d) #(41.0d)).
	answer1 := vector timesFullMatrix: matrix transpose.
	answer2 := vector timesTransposeFullMatrix: matrix.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d) #(21.0d 22.0d 23.0d) #(31.0d 32.0d 33.0d) #(41.0d 42.0d 43.0d)).
	answer1 := vector transpose timesFullMatrix: matrix.
	answer2 := vector transposeTimesFullMatrix: matrix.
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d).
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d)).
	answer1 := vector transpose timesFullMatrix: matrix transpose.
	^answer1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray class</class-id> <category>examples2</category>

<body package="xMath" selector="example10">example10
	"self halt. self example10."
	"#(0.5d 1.0d 1.5d 2.0d 1.0d 2.0d 3.0d 4.0d 5.0d)"

	| vector vector2 dum |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d 5.0d).
	dum := StMFullColumn new: 9.
	dum at: 1 putFullColumn: vector.
	dum at: 5 putFullColumn: vector2.
	dum at: 1 putFullColumn: vector times: 1.0d / 2.0d.
	dum at: 5 putFullColumn: vector2.
	dum at: 1 plusFullColumn: vector times: 1.0d / 2.0d.
	dum at: 5 plusFullColumn: vector.
	dum at: 1 minusFullColumn: vector times: 1.0d / 2.0d.
	dum at: 5 minusFullColumn: vector.
	^dum</body>

<body package="xMath" selector="example11">example11
	"self halt. self example11."
	"#(2.0d 3.0d 4.0d)"

	| vector vector2 dum |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	vector2 := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d 5.0d).
	dum := StMFullColumn new: 3.
	dum equalFullColumn: vector at: 2.
	dum equalSelfPlusFullColumn: vector2 at: 2.
	dum equalSelfMinusFullColumn: vector2 at: 2.
	^dum</body>

<body package="xMath" selector="example11b">example11b
	"self halt. self example11b."
	"#(22.0d 32.0d 42.0d)"

	| matrix dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	dum := StMFullColumn new: 3.
	dum equalFullMatrix: matrix at: 2 and: 2.
	dum equalSelfPlusFullMatrix: matrix at: 2 and: 2.
	dum equalSelfMinusFullMatrix: matrix at: 2 and: 2.
	^dum</body>

<body package="xMath" selector="example11d">example11d
	"self halt. self example11d."
	"#(22.0d 23.0d 24.0d)"

	| matrix dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	dum := StMFullColumn new: 3.
	dum equalFullMatrix: matrix transpose at: 2 and: 2.
	dum equalSelfPlusFullMatrix: matrix transpose at: 2 and: 2.
	dum equalSelfMinusFullMatrix: matrix transpose at: 2 and: 2.
	^dum</body>

<body package="xMath" selector="example12">example12
	"self halt. self example12."
	"StMFullMatrix(StMFullRow(-1.0d 0.5d nil nil nil) StMFullRow(-2.0d 1.0d nil nil nil) StMFullRow(-3.0d 
	1.5d nil nil nil) StMFullRow(-4.0d 2.0d nil nil nil) StMFullRow(-1.0d -2.0d -3.0d -4.0d nil))"

	| vector dum |
	vector := StMFullColumn newWithElements: #(1.0d 2.0d 3.0d 4.0d).
	dum := StMFullMatrix new: 5 by: 5.
	dum at: 1 and: 1 putFullColumn: vector.
	dum at: 1 and: 2 putFullColumn: (vector times: 1.0d / 2.0d).
	dum at: 1 and: 1 putFullColumn: vector negated.
	dum at: 5 and: 1 putFullRow: vector transpose.
	dum at: 5 and: 1 putFullRow: (vector transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 putFullRow: vector transpose negated.
	dum at: 1 and: 1 plusFullColumn: vector.
	dum at: 1 and: 1 plusFullColumn: (vector times: 1.0d / 2.0d).
	dum at: 1 and: 1 plusFullColumn: vector negated.
	dum at: 5 and: 1 plusFullRow: vector transpose.
	dum at: 5 and: 1 plusFullRow: (vector transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 plusFullRow: vector transpose negated.
	dum at: 1 and: 1 minusFullColumn: vector.
	dum at: 1 and: 1 minusFullColumn: (vector times: 1.0d / 2.0d).
	dum at: 1 and: 1 minusFullColumn: vector negated.
	dum at: 5 and: 1 minusFullRow: vector transpose.
	dum at: 5 and: 1 minusFullRow: (vector transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 minusFullRow: vector transpose negated.
	^dum</body>

<body package="xMath" selector="example12a">example12a
	"self halt. self example12a."

	| matrix dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	dum := StMFullMatrix new: 8 by: 8.
	dum at: 1 and: 1 putFullMatrix: matrix.
	dum at: 5 and: 5 putFullMatrix: (matrix times: 1.0d / 2.0d).
	dum at: 1 and: 1 putFullMatrix: matrix negated.
	dum at: 5 and: 1 putFullMatrix: matrix transpose.
	dum at: 5 and: 1 putFullMatrix: (matrix transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 putFullMatrix: matrix transpose negated.
	dum at: 1 and: 1 plusFullMatrix: matrix.
	dum at: 1 and: 1 plusFullMatrix: (matrix times: 1.0d / 2.0d).
	dum at: 1 and: 1 plusFullMatrix: matrix negated.
	dum at: 5 and: 1 plusFullMatrix: matrix transpose.
	dum at: 5 and: 1 plusFullMatrix: (matrix transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 plusFullMatrix: matrix transpose negated.
	dum at: 1 and: 1 minusFullMatrix: matrix.
	dum at: 1 and: 1 minusFullMatrix: (matrix times: 1.0d / 2.0d).
	dum at: 1 and: 1 minusFullMatrix: matrix negated.
	dum at: 5 and: 1 minusFullMatrix: matrix transpose.
	dum at: 5 and: 1 minusFullMatrix: (matrix transpose times: 1.0d / 2.0d).
	dum at: 5 and: 1 minusFullMatrix: matrix transpose negated.
	^dum</body>

<body package="xMath" selector="example13">example13
	"self halt. self example13."

	| matrix dum |
	matrix := StMFullMatrix newWithElements: #(#(11.0d 12.0d 13.0d 14.0d) #(21.0d 22.0d 23.0d 24.0d) #(31.0d 32.0d 33.0d 34.0d) #(41.0d 42.0d 43.0d 44.0d)).
	dum := StMFullMatrix new: 3 by: 3.
	dum equalFullMatrix: matrix at: 1 and: 1.
	dum equalFullMatrix: (matrix times: 1.0d / 2.0d) at: 1 and: 2.
	dum equalFullMatrix: matrix negated at: 1 and: 1.
	dum equalFullMatrix: matrix transpose at: 2 and: 1.
	dum equalSelfPlusFullMatrix: matrix at: 1 and: 1.
	dum equalSelfPlusFullMatrix: (matrix times: 1.0d / 2.0d) at: 1 and: 1.
	dum equalSelfPlusFullMatrix: matrix negated at: 1 and: 1.
	dum equalSelfPlusFullMatrix: matrix transpose at: 2 and: 1.
	dum equalSelfMinusFullMatrix: matrix at: 2 and: 1.
	dum equalSelfMinusFullMatrix: (matrix times: 1.0d / 2.0d) at: 1 and: 1.
	dum equalSelfMinusFullMatrix: matrix negated at: 1 and: 1.
	dum equalSelfMinusFullMatrix: matrix transpose at: 2 and: 1.
	^dum</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray class</class-id> <category>examples3</category>

<body package="xMath" selector="example31">example31
	"self halt. self example31"
	"2 -1 3"

	| aA b |
	aA := StMSparseMatrix new: 3 by: 3.
	aA at: 1 and: 1 put: 2.0d.
	aA at: 1 and: 2 put: -5.0d.
	aA at: 1 and: 3 put: 1.0d.
	aA at: 2 and: 1 put: -1.0d.
	aA at: 2 and: 2 put: 3.0d.
	aA at: 2 and: 3 put: -1.0d.
	aA at: 3 and: 1 put: 3.0d.
	aA at: 3 and: 2 put: -4.0d.
	aA at: 3 and: 3 put: 2.0d.
	b := StMFullColumn new: 3.
	b at: 1 put: 12.0d.
	b at: 2 put: -8.0d.
	b at: 3 put: 16.0d</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray class</class-id> <category>instance creation</category>

<body package="xMath" selector="newWithElements:">newWithElements: aArray 
	| answer |
	answer := aArray shallowCopy.
	(answer isKindOf: StMArray)
		ifFalse: [answer := answer changeClassToThatOf: (self new: 0)].
	(answer at: 1) isReal
		ifTrue: [1 to: answer size do: [:i | answer at: i put: (aArray at: i) asDouble]]
		ifFalse: [1 to: answer size do: [:i | answer at: i put: (self newWithElements: (aArray at: i))]].
	^answer</body>

<body package="xMath" selector="zero:">zero: n 
	^(self new: n) zeroSelf</body>

<body package="xMath" selector="zero:unitAt:">zero: n unitAt: i 
	"StMFullColumn zero: 3 unitAt: 1"

	| answer |
	answer := self zero: n.
	answer at: i put: 1.0d.
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray class</class-id> <category>accessing</category>

<body package="xMath" selector="veryShortName">veryShortName
	^self shortName</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>accessing</category>

<body package="xMath" selector="elementClass">elementClass
	"Vector and Matrix are intended to store numbers of the same class."

	^Double</body>

<body package="xMath" selector="numberClass">numberClass
	"Vector and Matrix are intended to store numbers of the same class."

	^Double</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	self subclassResponsibility</body>

<body package="xMath" selector="numberOfNonZeros">numberOfNonZeros
	"Answer the number of non-zeros in the full vector or matrix."

	self subclassResponsibility</body>

<body package="xMath" selector="numberOfStorageLocations">numberOfStorageLocations
	"Answer the total number of numbers 'values' can hold."

	self subclassResponsibility</body>

<body package="xMath" selector="numberOfStoredElements">numberOfStoredElements
	"Answer the actual number of numbers 'values' is holding."

	self subclassResponsibility</body>

<body package="xMath" selector="numberOfStoredNonZeros">numberOfStoredNonZeros
	"Vector or matrix must store all the non zeros."

	self numberOfNonZeros</body>

<body package="xMath" selector="numberOfStoredZeros">numberOfStoredZeros
	"Answer the actual number of zeros 'values' is holding."

	self subclassResponsibility</body>

<body package="xMath" selector="numberOfZeros">numberOfZeros
	"Answer the number of zeros in the full vector or matrix."

	self subclassResponsibility</body>

<body package="xMath" selector="standardDeviation">standardDeviation
	"
	sigma := sqrt(sum((x - xbar)^2)/n)
	sigma := sqrt(sum((x^2 - 2*x*xbar + xbar^2))/n)
	sigma := sqrt((sum(x^2) - sum(2*x*xbar) + sum(xbar^2))/n)
	sigma := sqrt((sum(x^2) - 2*sum(x)*xbar + n*xbar^2)/n)
	sigma := sqrt((sum(x^2) - 2*sum(x)^2/n + n*sum(x)^2/n^2)/n)
	sigma := sqrt((sum(x^2) - sum(x)^2/n)/n)
	sigma := sqrt((n*sum(x^2) - sum(x)^2)/n^2)
	"

	| n cNumber sum ssq aNumber |
	n := self numberOfNumbers.
	cNumber := (SortedCollection new: n) sortBlock: [:x :y | x abs &lt;= y abs].
	self addTo: cNumber.
	sum := ssq := 0.0d.
	1 to: n
		do: 
			[:i | 
			aNumber := cNumber at: i.
			sum := sum + aNumber.
			ssq := ssq + (aNumber * aNumber)].
	^((n * ssq - (sum * sum)) / (n * n)) sqrt</body>

<body package="xMath" selector="u">u
	^self at: 1</body>

<body package="xMath" selector="u:">u: object 
	^self at: 1 put: object</body>

<body package="xMath" selector="v">v
	^self at: 2</body>

<body package="xMath" selector="v:">v: object 
	^self at: 2 put: object</body>

<body package="xMath" selector="w">w
	^self at: 3</body>

<body package="xMath" selector="x">x
	^self at: 1</body>

<body package="xMath" selector="x:">x: object 
	^self at: 1 put: object</body>

<body package="xMath" selector="y">y
	^self at: 2</body>

<body package="xMath" selector="y:">y: object 
	^self at: 2 put: object</body>

<body package="xMath" selector="z">z
	^self at: 3</body>

<body package="xMath" selector="z:">z: object 
	^self at: 3 put: object</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>norms</category>

<body package="xMath" selector="addTo:">addTo: cNumber 
	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal 
		ifTrue: [cNumber addAll: self]
		ifFalse: [1 to: self size do: [:i | (self at: i) addTo: cNumber]]</body>

<body package="xMath" selector="length">length
	"Euclidean norm."
	"Square root of the sum of squares."

	^self sumOfSquares sqrt</body>

<body package="xMath" selector="maxElement">maxElement
	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self maxElementOfVector]
		ifFalse: 
			[| answer |
			answer := selfAt1 maxElement.
			2 to: self size
				do: 
					[:i | 
					| element |
					element := (self at: i) maxElement.
					answer &lt; element ifTrue: [answer := element]].
			answer]</body>

<body package="xMath" selector="maxElementOfVector">maxElementOfVector
	| selfAt1 answer |
	selfAt1 := self at: 1.
	selfAt1 &lt; 0.0d ifTrue: [selfAt1 := 0.0d - selfAt1].
	answer := selfAt1.
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			selfAti &lt; 0.0d ifTrue: [selfAti := 0.0d - selfAti].
			answer &lt; selfAti ifTrue: [answer := selfAti]].
	^answer</body>

<body package="xMath" selector="minAndMaxValues">minAndMaxValues
	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self minAndMaxValuesOfVector]
		ifFalse: 
			[| rowMinAndMaxValues min max |
			rowMinAndMaxValues := selfAt1 minAndMaxValues.
			min := rowMinAndMaxValues at: 1.
			max := rowMinAndMaxValues at: 2.
			2 to: self size
				do: 
					[:i | 
					| rowMin rowMax |
					rowMinAndMaxValues := (self at: i) minAndMaxValues.
					rowMin := rowMinAndMaxValues at: 1.
					rowMax := rowMinAndMaxValues at: 2.
					min &lt; rowMin ifFalse: [min := rowMin].
					max &gt; rowMax ifFalse: [max := rowMax]].
			Array with: min with: max]</body>

<body package="xMath" selector="minAndMaxValuesOfVector">minAndMaxValuesOfVector
	"Answer array of min value and max value."

	| min max |
	min := self at: 1.
	max := min.
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			min &lt; selfAti ifFalse: [min := selfAti].
			max &gt; selfAti ifFalse: [max := selfAti]].
	^Array with: min with: max</body>

<body package="xMath" selector="minValue">minValue
	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal 
		ifTrue: [self minValueOfVector]
		ifFalse: 
			[| answer |
			answer := selfAt1 minValue.
			2 to: self size
				do: 
					[:i | 
					| element |
					element := (self at: i) minValue.
					answer &gt; element ifTrue: [answer := element]].
			answer]</body>

<body package="xMath" selector="minValueOfVector">minValueOfVector
	| answer |
	answer := self at: 1.
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			answer &gt; selfAti ifTrue: [answer := selfAti]].
	^answer</body>

<body package="xMath" selector="numberOfNumbers">numberOfNumbers
	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal 
		ifTrue: [self size]
		ifFalse: 
			[| sum |
			sum := selfAt1 numberOfNumbers.
			2 to: self size do: [:i | sum := sum + (self at: i) numberOfNumbers].
			sum]</body>

<body package="xMath" selector="rootMeanSquare">rootMeanSquare
	"(sumOfSquares / numberOfElements) sqrt"

	^(self sumOfSquares / self numberOfElements) sqrt</body>

<body package="xMath" selector="sumOfAbsElements">sumOfAbsElements
	"Sum of all element abs values."

	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self sumOfAbsElementsOfVector]
		ifFalse: 
			[| sum |
			sum := selfAt1 sumOfAbsElements.
			2 to: self size do: [:i | sum := sum + (self at: i) sumOfAbsElements].
			sum]</body>

<body package="xMath" selector="sumOfAbsElementsOfVector">sumOfAbsElementsOfVector
	| sum selfAt1 |
	selfAt1 := self at: 1.
	sum := selfAt1 &gt; 0.0d
				ifTrue: [selfAt1]
				ifFalse: [0.0d - selfAt1].
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			sum := selfAti &gt; 0.0d
						ifTrue: [sum + selfAti]
						ifFalse: [sum - selfAti]].
	^sum</body>

<body package="xMath" selector="sumOfElements">sumOfElements
	"Sum of all elements."

	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self sumOfElementsOfVector]
		ifFalse: 
			[| sum |
			sum := selfAt1 sumOfElements.
			2 to: self size do: [:i | sum := sum + (self at: i) sumOfElements].
			sum]</body>

<body package="xMath" selector="sumOfElementsOfVector">sumOfElementsOfVector
	| sum |
	sum := self at: 1.
	2 to: self size do: [:i | sum := sum + (self at: i)].
	^sum</body>

<body package="xMath" selector="sumOfElementsOfVectorRaisedTo:">sumOfElementsOfVectorRaisedTo: number 
	"For each element abs it, raised it to the power of number."
	"Then sum them all."

	| selfAt1 sum |
	selfAt1 := self at: 1.
	selfAt1 &lt; 0.0d ifTrue: [selfAt1 := 0.0d - selfAt1].
	sum := selfAt1 raisedTo: number.
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			selfAti &lt; 0.0d ifTrue: [selfAti := 0.0d - selfAti].
			sum := sum + (selfAti raisedTo: number)].
	^sum</body>

<body package="xMath" selector="sumOfElementsRaisedTo:">sumOfElementsRaisedTo: number 
	"For each element abs it, raised it to the power of number."
	"Then sum them all."

	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self sumOfElementsOfVectorRaisedTo: number]
		ifFalse: 
			[| sum |
			sum := selfAt1 sumOfElementsRaisedTo: number.
			2 to: self size do: [:i | sum := sum + ((self at: i)
								sumOfElementsRaisedTo: number)].
			sum]</body>

<body package="xMath" selector="sumOfSquares">sumOfSquares
	"Sum of squares of all elements."

	| selfAt1 |
	selfAt1 := self at: 1.
	^selfAt1 isReal
		ifTrue: [self sumOfSquaresOfVector]
		ifFalse: 
			[| sum |
			sum := selfAt1 sumOfSquares.
			2 to: self size do: [:i | sum := sum + (self at: i) sumOfSquares].
			sum]</body>

<body package="xMath" selector="sumOfSquaresOfVector">sumOfSquaresOfVector
	"Sum of squares of all elements."

	| selfAt1 sum |
	selfAt1 := self at: 1.
	sum := selfAt1 * selfAt1.
	2 to: self size
		do: 
			[:i | 
			| selfAti |
			selfAti := self at: i.
			sum := sum + (selfAti * selfAti)].
	^sum</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>basic ops</category>

<body package="xMath" selector="*">* aNumber 
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* aNumber].
	^answer</body>

<body package="xMath" selector="+">+ array 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				+ (array at: i)].
	^answer</body>

<body package="xMath" selector="-">- array 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				- (array at: i)].
	^answer</body>

<body package="xMath" selector="/">/ aNumber 
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				/ aNumber].
	^answer</body>

<body package="xMath" selector="arrangeElementsAccordingTo:">arrangeElementsAccordingTo: arrayOfOriginalPositions 
	| n answer elementi |
	n := self size.
	answer := self class new: n.
	1 to: n
		do: 
			[:i | 
			elementi := self at: (arrayOfOriginalPositions at: i).
			answer at: i put: elementi].
	^answer</body>

<body package="xMath" selector="conditioned">conditioned
	"Answer a fresh vector with insignificant elements set to zeros."

	^self copy conditionSelf</body>

<body package="xMath" selector="conditionedWithTol:">conditionedWithTol: tol 
	"Answer a fresh vector with insignificant elements set to zeros."

	^self copy conditionSelfWithTol: tol</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: aVar 
	^self collect: [:item | item differentiateWRT: aVar]</body>

<body package="xMath" selector="dot1:">dot1: stmArray 
	"Either receiver or argument must be a one dimensional array."
	"Assume the same first dimensions."

	| array1D array answer |
	(self at: 1) isReal
		ifTrue: 
			[array1D := self.
			array := stmArray]
		ifFalse: [(stmArray at: 1) isReal
				ifTrue: 
					[array1D := stmArray.
					array := self]
				ifFalse: [self error: 'Dot product requires either receiver or argument to be one dimensional.']].
	answer := (array at: 1)
				* (array1D at: 1).
	answer isReal
		ifTrue: [2 to: array1D size do: [:i | answer := answer + ((array at: i)
								* (array1D at: i))]]
		ifFalse: [2 to: array1D size do: [:i | answer equalSelfPlus: (array at: i)
						* (array1D at: i)]].
	^answer</body>

<body package="xMath" selector="dot:">dot: stmArray 
	"Either receiver or argument must be a one dimensional array."

	"Assume the same first dimensions."

	| array1D array answer |
	self is1D 
		ifTrue: 
			[array1D := self.
			array := stmArray]
		ifFalse: 
			[stmArray is1D 
				ifTrue: 
					[array1D := stmArray.
					array := self]
				ifFalse: 
					[self 
						error: 'Dot product requires either receiver or argument to be one dimensional.']].
	answer := (array at: 1) * (array1D at: 1).
	answer isSequenceable 
		ifTrue: 
			[2 to: array1D size
				do: [:i | answer equalSelfPlus: (array at: i) * (array1D at: i)]]
		ifFalse: 
			[2 to: array1D size
				do: [:i | answer := answer + ((array at: i) * (array1D at: i))]].
	^answer</body>

<body package="xMath" selector="elementTimesElementOf:">elementTimesElementOf: stmArray 
	"Element by element multiplication."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* (stmArray at: i)].
	^answer</body>

<body package="xMath" selector="max:">max: array 
	| answer |
	answer := self shallowCopy.
	1 to: self size do: [:i | answer at: i put: ((self at: i)
				max: (array at: i))].
	^answer</body>

<body package="xMath" selector="min:">min: array 
	| answer |
	answer := self shallowCopy.
	1 to: self size do: [:i | answer at: i put: ((self at: i)
				min: (array at: i))].
	^answer</body>

<body package="xMath" selector="minus:times:">minus: stmArray times: aNumber 
	^self plus: stmArray times: aNumber negated</body>

<body package="xMath" selector="minusNumber:">minusNumber: aNumber 
	"Minus aNumber from each element."

	^self plusNumber: aNumber negated</body>

<body package="xMath" selector="moveElementsToPositionsSpecifiedBy:">moveElementsToPositionsSpecifiedBy: arrayOfNewPositions 
	| n answer newi |
	n := self size.
	answer := self class new: n.
	1 to: n
		do: 
			[:i | 
			newi := arrayOfNewPositions at: i.
			answer at: newi put: (self at: i)].
	^answer</body>

<body package="xMath" selector="negated">negated
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i) negated].
	^answer</body>

<body package="xMath" selector="plus:times:">plus: stmArray times: aNumber 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	(self at: 1) isSequenceable
		ifTrue: [1 to: n do: [:i | answer at: i put: ((self at: i)
						plus: (stmArray at: i)
						times: aNumber)]]
		ifFalse: [1 to: n do: [:i | answer at: i put: (self at: i)
						+ ((stmArray at: i)
								* aNumber)]].
	^answer</body>

<body package="xMath" selector="plusNumber:">plusNumber: aNumber 
	"Plus aNumber from each element."

	| n answer |
	n := self size.
	answer := self class new: n.
	(self at: 1) isSequenceable
		ifTrue: [1 to: n do: [:i | answer at: i put: ((self at: i)
						plusNumber: aNumber)]]
		ifFalse: [1 to: n do: [:i | answer at: i put: (self at: i)
						+ aNumber]].
	^answer</body>

<body package="xMath" selector="productFromDouble:">productFromDouble: aNumber 
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* aNumber].
	^answer</body>

<body package="xMath" selector="productFromInteger:">productFromInteger: aInteger 
	^self productFromDouble: aInteger asDouble</body>

<body package="xMath" selector="rounded">rounded
	^self collect: [:item | item rounded]</body>

<body package="xMath" selector="roundTo:">roundTo: aDouble 
	^self collect: [:arg | arg roundTo: aDouble]</body>

<body package="xMath" selector="simplified">simplified
	^self collect: [:item | item simplified]</body>

<body package="xMath" selector="times:">times: aNumber 
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: ((self at: i)
				times: aNumber)].
	^answer</body>

<body package="xMath" selector="times:minus:">times: alpha minus: stmArray 
	"a*alpha - b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	(self at: 1) isSequenceable
		ifTrue: [1 to: n do: [:i | answer at: i put: ((self at: i)
						times: alpha minus: (stmArray at: i))]]
		ifFalse: [1 to: n do: [:i | answer at: i put: (self at: i)
						* alpha - (stmArray at: i)]].
	^answer</body>

<body package="xMath" selector="times:minus:times:">times: beta minus: stmArray times: alpha 
	^self
		times: beta
		plus: stmArray
		times: alpha negated</body>

<body package="xMath" selector="times:plus:">times: alpha plus: stmArray 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	^stmArray plus: self times: alpha</body>

<body package="xMath" selector="times:plus:times:">times: beta plus: stmArray times: alpha 
	"a*alpha + b*beta = b*beta + a*alpha."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	(self at: 1) isSequenceable
		ifTrue: [1 to: n do: [:i | answer at: i put: ((self at: i)
						times: beta
						plus: (stmArray at: i)
						times: alpha)]]
		ifFalse: [1 to: n do: [:i | answer at: i put: (self at: i)
						* beta + ((stmArray at: i)
							* alpha)]].
	^answer</body>

<body package="xMath" selector="transpose">transpose
	"Answer the transpose of self."

	self subclassResponsibility</body>

<body package="xMath" selector="zeroCopy">zeroCopy
	^(self at: 1) isReal
		ifTrue: [self zeroCopyOfVector]
		ifFalse: 
			[| answer |
			answer := self shallowCopy.
			1 to: answer size do: [:i | answer at: i put: (answer at: i) zeroCopy].
			answer]</body>

<body package="xMath" selector="zeroCopyOfVector">zeroCopyOfVector
	| answer |
	answer := self shallowCopy.
	1 to: answer size do: [:i | answer at: i put: 0.0d].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>ops on self</category>

<body package="xMath" selector="at:times:">at: i times: aNumber 
	self at: i put: ((self at: i)
			times: aNumber)</body>

<body package="xMath" selector="conditionSelf">conditionSelf
	"Answer a self with insignificant elements set to zeros."

	| tol |
	tol := self maxElement * StMMachineAccuracy OfDouble.
	self conditionSelfWithTol: tol</body>

<body package="xMath" selector="conditionSelfVectorWithTol:">conditionSelfVectorWithTol: tol 
	| element |
	1 to: self size
		do: 
			[:i | 
			element := self at: i.
			element &lt; 0.0d ifTrue: [element := 0.0d - element].
			element &lt; tol ifTrue: [self at: i put: 0.0d]]</body>

<body package="xMath" selector="conditionSelfWithTol:">conditionSelfWithTol: tol 
	(self at: 1) isReal
		ifTrue: [self conditionSelfVectorWithTol: tol]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					conditionSelfWithTol: tol]]</body>

<body package="xMath" selector="equal:">equal: stmArray 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (stmArray at: i)]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equal: (stmArray at: i)]]</body>

<body package="xMath" selector="equal:at:">equal: stmArray at: ii1 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | self at: i put: (stmArray at: iiOffset + i)]]
		ifFalse: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | (self at: i)
					equal: (stmArray at: iiOffset + i)]]</body>

<body package="xMath" selector="equal:at:and:">equal: stmArray at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equal: (stmArray at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equal:times:">equal: stmArray times: number 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (stmArray at: i)
						* number]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equal: (stmArray at: i)
					times: number]]</body>

<body package="xMath" selector="equalSelfMinus:">equalSelfMinus: stmArray 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (self at: i)
						- (stmArray at: i)]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equalSelfMinus: (stmArray at: i)]]</body>

<body package="xMath" selector="equalSelfMinus:at:">equalSelfMinus: stmArray at: ii1 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | self at: i put: (self at: i)
						- (stmArray at: iiOffset + i)]]
		ifFalse: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | (self at: i)
					equalSelfMinus: (stmArray at: iiOffset + i)]]</body>

<body package="xMath" selector="equalSelfMinus:at:and:">equalSelfMinus: stmArray at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equalSelfMinus: (stmArray at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equalSelfMinus:times:">equalSelfMinus: stmArray times: number 
	"Assume self and stmArray are same type and dimensions."

	self equalSelfPlus: stmArray times: number negated</body>

<body package="xMath" selector="equalSelfPlus:">equalSelfPlus: stmArray 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (self at: i)
						+ (stmArray at: i)]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equalSelfPlus: (stmArray at: i)]]</body>

<body package="xMath" selector="equalSelfPlus:at:">equalSelfPlus: stmArray at: ii1 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | self at: i put: (self at: i)
						+ (stmArray at: iiOffset + i)]]
		ifFalse: 
			[| iiOffset |
			iiOffset := ii1 - 1.
			1 to: self size do: [:i | (self at: i)
					equalSelfPlus: (stmArray at: iiOffset + i)]]</body>

<body package="xMath" selector="equalSelfPlus:at:and:">equalSelfPlus: stmArray at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equalSelfPlus: (stmArray at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equalSelfPlus:times:">equalSelfPlus: stmArray times: number 
	"Assume self and stmArray are same type and dimensions."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (self at: i)
						+ ((stmArray at: i)
								* number)]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equalSelfPlus: (stmArray at: i)
					times: number]]</body>

<body package="xMath" selector="equalSelfTimes:minus:times:">equalSelfTimes: alpha minus: stmArray times: beta 
	self
		equalSelfTimes: alpha
		plus: stmArray
		times: beta negated</body>

<body package="xMath" selector="equalSelfTimes:plus:times:">equalSelfTimes: alpha plus: stmArray times: beta 
	"Assume self and stmArray are same type and dimensions."
	"alpha and beta are numbers."

	(self at: 1) isReal
		ifTrue: [1 to: self size do: [:i | self at: i put: (self at: i)
						* alpha + ((stmArray at: i)
							* beta)]]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					equalSelfTimes: alpha
					plus: (stmArray at: i)
					times: beta]]</body>

<body package="xMath" selector="magnifySelf:">magnifySelf: aNumber 
	"Magnify every number in the receiver by aNumber."

	aNumber = 1 ifTrue: [^self].
	(self at: 1) isReal
		ifTrue: [self magnifySelfVector: aNumber]
		ifFalse: [1 to: self size do: [:i | (self at: i)
					magnifySelf: aNumber]]</body>

<body package="xMath" selector="magnifySelfVector:">magnifySelfVector: aNumber 
	"Magnify every number in the receiver by aNumber."

	aNumber = 1 ifTrue: [^self].
	1 to: self size do: [:i | self at: i put: (self at: i)
				* aNumber]</body>

<body package="xMath" selector="mostNegativeSelf">mostNegativeSelf
	(self at: 1) isSequenceable
		ifTrue: [1 to: self size do: [:i | (self at: i) mostNegativeSelf]]
		ifFalse: [self mostNegativeSelfOfVector]</body>

<body package="xMath" selector="mostNegativeSelfOfVector">mostNegativeSelfOfVector
	| largestNegative |
	largestNegative := StMMachineAccuracy OfLargestDouble negated.
	1 to: self size do: [:i | self at: i put: largestNegative]</body>

<body package="xMath" selector="mostPositiveSelf">mostPositiveSelf
	(self at: 1) isSequenceable
		ifTrue: [1 to: self size do: [:i | (self at: i) mostPositiveSelf]]
		ifFalse: [self mostPositiveSelfOfVector]</body>

<body package="xMath" selector="mostPositiveSelfOfVector">mostPositiveSelfOfVector
	| largest |
	largest := StMMachineAccuracy OfLargestDouble.
	1 to: self size do: [:i | self at: i put: largest]</body>

<body package="xMath" selector="negateSelf">negateSelf
	"Negate every number in the array."

	self magnifySelf: -1.0d</body>

<body package="xMath" selector="scaleSelfBy:">scaleSelfBy: aFullColumn 
	"Magnify every element in the receiver by corresponding element in aFullColumn."

	(self at: 1) isReal 
		ifTrue: [1 to: self size do: [:i | self at: i times: (aFullColumn at: i)]]
		ifFalse: 
			[1 to: self size do: [:i | (self at: i) magnifySelf: (aFullColumn at: i)]]</body>

<body package="xMath" selector="zeroSelf">zeroSelf
	"Zero all stored numbers in array."

	(self at: 1) isSequenceable
		ifTrue: [1 to: self size do: [:i | (self at: i) zeroSelf]]
		ifFalse: [self zeroSelfOfVector]</body>

<body package="xMath" selector="zeroSelfOfVector">zeroSelfOfVector
	"Zero all stored numbers in array."

	1 to: self size do: [:i | self at: i put: 0.0d]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>converting</category>

<body package="xMath" selector="asFullColumn">asFullColumn
	self subclassResponsibility</body>

<body package="xMath" selector="asFullMatrix">asFullMatrix
	self subclassResponsibility</body>

<body package="xMath" selector="asFullRow">asFullRow
	self subclassResponsibility</body>

<body package="xMath" selector="asSparseColumn">asSparseColumn
	self subclassResponsibility</body>

<body package="xMath" selector="asSparseMatrix">asSparseMatrix
	self subclassResponsibility</body>

<body package="xMath" selector="asSparseRow">asSparseRow
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	"Append to the argument, aStream, the elements of the Array 
	enclosed by parentheses."

	| tooMany |
	tooMany := aStream position + self maxPrint.
	aStream
		nextPutAll: self class veryShortName;
		nextPutAll: '('.
	self do: 
			[:element | 
			element isSequenceable ifTrue: [aStream cr].
			aStream position &gt; tooMany 
				ifTrue: 
					[aStream nextPutAll: '...(more)...)'.
					^self].
			element printOn: aStream]
		separatedBy: [aStream space].
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>testing</category>

<body package="xMath" selector="&lt;">&lt; aStMArray 
	1 to: self size
		do: [:i | (self at: i) &lt; (aStMArray at: i) ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="&lt;=">&lt;= aStMArray 
	1 to: self size
		do: [:i | (self at: i) &lt;= (aStMArray at: i) ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="=">= aObject 
	^self == aObject or: 
			[self class == aObject class and: 
					[self basicSize == aObject basicSize and: 
							[1 to: self size do: [:i | (self at: i) = (aObject at: i) ifFalse: [^false]].
							true]]]</body>

<body package="xMath" selector="&gt;">&gt; aStMArray 
	1 to: self size
		do: [:i | (self at: i) &gt; (aStMArray at: i) ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="&gt;=">&gt;= aStMArray 
	1 to: self size
		do: [:i | (self at: i) &gt;= (aStMArray at: i) ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="is1D">is1D
	"^first isSequenceable not"

	| first |
	first := self at: 1.
	^first isReal or: [first isSymbolic]</body>

<body package="xMath" selector="isZero">isZero
	1 to: self size do: [:i | (self at: i) isZero ifFalse: [^false]].
	^true</body>

<body package="xMath" selector="positive">positive
	1 to: self size do: [:i | (self at: i) positive ifFalse: [^false]].
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMArray</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	(self at: 1) isReal ifFalse: [1 to: self size do: [:i | self at: i put: (self at: i) copy]]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix class</class-id> <category>instance creation</category>

<body package="xMath" selector="identity:">identity: n 
	^(self square: n) identity</body>

<body package="xMath" selector="new:by:">new: nrow by: ncol 
	"Creates the row dimension of a matrix and send a message to create the column 
	dimension."
	"StMFullMatrix new: 3 by: 4."

	^(super new: nrow)
		by: ncol</body>

<body package="xMath" selector="square:">square: n 
	^self new: n by: n</body>

<body package="xMath" selector="zero:">zero: n 
	self shouldNotImplement</body>

<body package="xMath" selector="zero:by:">zero: nrow by: ncol 
	"Creates the row dimension of a matrix and send a message to create the column 
	dimension."

	"StMFullMatrix zero: 3 by: 4."

	^(self new: nrow by: ncol) zeroSelf</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>instance creation</category>

<body package="xMath" selector="by:">by: ncol 
	"Add second dimension to matrix. Used by new:by: only."

	1 to: self nrow do: [:i | self at: i put: (self secondDimensionClass new: ncol)]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>initialize-release</category>

<body package="xMath" selector="validateElements">validateElements
	"Check that all the arrays have the same second dimension size."

	| ncol secondDimensionClass |
	ncol := self ncol.
	secondDimensionClass := self secondDimensionClass.
	1 to: self nrow
		do: 
			[:i | 
			| array newArray |
			array := self at: i.
			newArray := (array isMemberOf: secondDimensionClass)
						ifTrue: [array]
						ifFalse: [array shallowCopy changeClassToThatOf: (secondDimensionClass new: 0)].
			newArray size == ncol ifFalse: [self error: 'StM: Matrix must have newArrays equal to the second dimension.'].
			newArray validateElements.
			self at: i put: newArray]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="at:and:">at: i and: j 
	"Return element aij."

	^(self at: i)
		at: j</body>

<body package="xMath" selector="at:and:put:">at: i and: j put: value 
	"Set element aij."

	(self at: i)
		at: j put: value</body>

<body package="xMath" selector="column:">column: j 
	"Returns the column of a matrix."

	| n column |
	n := self nrow.
	column := StMFullColumn new: n.
	1 to: n do: [:i | column at: i put: (self at: i and: j)].
	^column</body>

<body package="xMath" selector="fullColumn:">fullColumn: j 
	"Returns the fullColumn of a matrix."

	| nrow fullColumn |
	nrow := self nrow.
	fullColumn := StMFullColumn new: nrow.
	1 to: nrow do: [:i | fullColumn at: i put: (self at: i and: j)].
	^fullColumn</body>

<body package="xMath" selector="matrixSolverClass">matrixSolverClass
	self subclassResponsibility</body>

<body package="xMath" selector="ncol">ncol
	^(self at: 1) ncol</body>

<body package="xMath" selector="nrow">nrow
	"Answer the number of indexable fields in the receiver. This value is the 
	same as the largest legal subscript. Primitive is specified here to override 
	SequenceableCollection size."

	&lt;primitive: 62&gt;
	^self basicSize</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^self nrow * self ncol</body>

<body package="xMath" selector="row:">row: i 
	^(self at: i) copy</body>

<body package="xMath" selector="secondDimensionClass">secondDimensionClass
	self subclassResponsibility</body>

<body package="xMath" selector="sparseColumn:">sparseColumn: j 
	"Returns the sparseColumn of a matrix."

	| nrow sparseColumn aij |
	nrow := self nrow.
	sparseColumn := StMSparseColumn new: nrow.
	1 to: nrow
		do: 
			[:i | 
			aij := self at: i and: j.
			(aij isNil or: [aij isZero])
				ifFalse: [sparseColumn at: i put: aij]].
	^sparseColumn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>testing</category>

<body package="xMath" selector="isDiagonal">isDiagonal
	| m n |
	m := self nrow.
	n := self ncol.
	m == n ifFalse: [^false].
	1 to: m
		do: 
			[:i | 
			| arrayi |
			arrayi := self at: i.
			1 to: n do: [:j | i == j ifFalse: [(arrayi at: j)
						= 0 ifFalse: [^false]]]].
	^true</body>

<body package="xMath" selector="isIdentity">isIdentity
	| n identicalElement m |
	m := self nrow.
	n := self ncol.
	m == n ifFalse: [^false].
	identicalElement := self at: 1 and: 1.
	1 to: m
		do: 
			[:i | 
			| arrayi |
			arrayi := self at: i.
			1 to: n do: [:j | i == j
					ifTrue: [(arrayi at: j)
							= identicalElement ifFalse: [^false]]
					ifFalse: [(arrayi at: j)
							= 0 ifFalse: [^false]]]].
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>basic ops</category>

<body package="xMath" selector="conditionedByRow">conditionedByRow
	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: (self at: i) conditioned].
	^answer</body>

<body package="xMath" selector="identity">identity
	self nrow == self ncol ifFalse: [self error: 'Matrix is not square'].
	self zeroSelf.
	1 to: self nrow do: [:i | self at: i and: i put: 1.0d]</body>

<body package="xMath" selector="scaledWith:forRows:to:">scaledWith: scalingVector forRows: i1 to: i2 
	i1 to: i2 do: [:i | (self at: i)
			magnifySelf: (scalingVector at: i)]</body>

<body package="xMath" selector="scalingVectorForRows:to:">scalingVectorForRows: i1 to: i2 
	"Row element * scaling &lt;= 1.0."

	| scalingVector maxElement |
	scalingVector := StMFullColumn new: self nrow.
	i1 to: i2
		do: 
			[:i | 
			maxElement := (self at: i) maxElement.
			scalingVector at: i put: 1.0d / maxElement].
	^scalingVector</body>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	"a*b = a(i,j)b(j) sum j."

	| nrow answer |
	nrow := self nrow.
	answer := StMFullColumn new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				timesFullColumn: aFullColumn)].
	^answer</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: aFullMatrix 
	"a*b = a(i,j)b(j,k)"

	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				timesFullMatrix: aFullMatrix)].
	^answer</body>

<body package="xMath" selector="timesFullRow:">timesFullRow: aFullRow 
	"a*b = a(i,1)b(1,j) sum j."

	| nrow answer |
	self ncol == 1 ifFalse: [self error: 'Matrix has wrong dimension for product with row.'].
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (aFullRow times: (self at: i and: 1))].
	^answer</body>

<body package="xMath" selector="timesSparseMatrix:">timesSparseMatrix: aSparseMatrix 
	"a*b = a(i,j)b(j,k)"

	| nrow answer |
	nrow := self nrow.
	answer := StMSparseMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				timesSparseMatrix: aSparseMatrix)].
	^answer</body>

<body package="xMath" selector="timesTransposeFullColumn:">timesTransposeFullColumn: aFullColumn 
	"a*bT = a(i,1)b(j)"

	^self timesFullRow: aFullColumn transpose</body>

<body package="xMath" selector="timesTransposeFullMatrix:">timesTransposeFullMatrix: aFullMatrix 
	"a*bT = a(i,j)b(k,j)"

	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				timesTransposeFullMatrix: aFullMatrix)].
	^answer</body>

<body package="xMath" selector="timesTransposeSparseMatrix:">timesTransposeSparseMatrix: aSparseMatrix 
	"a*bT = a(i,j)b(k,j)"

	| nrow answer |
	nrow := self nrow.
	answer := StMSparseMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				timesTransposeSparseMatrix: aSparseMatrix)].
	^answer</body>

<body package="xMath" selector="trace">trace
	"No checking."

	| trace |
	trace := self at: 1 and: 1.
	2 to: self nrow do: [:i | trace := trace + (self at: i and: i)].
	^trace</body>

<body package="xMath" selector="transposeTimes:">transposeTimes: aNumber 
	self subclassResponsibility</body>

<body package="xMath" selector="transposeTimesFullColumn:">transposeTimesFullColumn: aFullColumn 
	"aT*b = a(i,j)b(i) sum i."

	self subclassResponsibility</body>

<body package="xMath" selector="transposeTimesFullColumn:times:">transposeTimesFullColumn: aFullColumn times: aNumber 
	"aT*b = a(i,j)b(i) sum i."

	| nrow ncol answer |
	nrow := self nrow.
	ncol := self ncol.
	answer := (StMFullColumn zero: ncol).
	1 to: nrow do: [:i | answer equalSelfPlusFullColumn: (self at: i)
			times: (aFullColumn at: i)
					* aNumber].
	^answer</body>

<body package="xMath" selector="transposeTimesFullMatrix:">transposeTimesFullMatrix: aFullMatrix 
	^self transpose timesFullMatrix: aFullMatrix</body>

<body package="xMath" selector="transposeTimesSparseMatrix:">transposeTimesSparseMatrix: aSparseMatrix 
	^self transpose timesSparseMatrix: aSparseMatrix</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>ops on self</category>

<body package="xMath" selector="at:and:minusDiagonalMatrix:">at: i1 and: j1 minusDiagonalMatrix: aDiagonalMatrix 
	| n iOffset jOffset |
	n := aDiagonalMatrix nrow.
	iOffset := i1 - 1.
	jOffset := j1 - 1.
	1 to: n do: [:ii | (self at: iOffset + ii)
			at: jOffset + ii minusNumber: (aDiagonalMatrix at: ii)]</body>

<body package="xMath" selector="at:and:minusFullColumn:">at: i1 and: j1 minusFullColumn: aFullColumn 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullColumn size do: [:ii | (self at: iOffset + ii)
			at: j1 minusNumber: (aFullColumn at: ii)]</body>

<body package="xMath" selector="at:and:minusFullColumn:times:">at: i1 and: j1 minusFullColumn: aFullColumn times: aNumber 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullColumn size do: [:ii | (self at: iOffset + ii)
			at: j1 minusNumber: (aFullColumn at: ii)
				* aNumber]</body>

<body package="xMath" selector="at:and:minusFullMatrix:">at: i1 and: j1 minusFullMatrix: aFullMatrix 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1 minusFullRow: (aFullMatrix at: ii)]</body>

<body package="xMath" selector="at:and:minusFullMatrix:times:">at: i1 and: j1 minusFullMatrix: aFullMatrix times: aNumber 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1
			minusFullRow: (aFullMatrix at: ii)
			times: aNumber]</body>

<body package="xMath" selector="at:and:minusFullRow:">at: i1 and: j1 minusFullRow: aFullRow 
	(self at: i1)
		at: j1 minusFullRow: aFullRow</body>

<body package="xMath" selector="at:and:minusFullRow:times:">at: i1 and: j1 minusFullRow: aFullRow times: aNumber 
	(self at: i1)
		at: j1
		minusFullRow: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:and:minusSparseMatrix:">at: i1 and: j1 minusSparseMatrix: aSparseMatrix 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aSparseMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1 minusSparseRow: (aSparseMatrix at: ii)]</body>

<body package="xMath" selector="at:and:minusTransposeFullMatrix:">at: i1 and: j1 minusTransposeFullMatrix: aFullMatrix 
	| jOffset |
	jOffset := j1 - 1.
	1 to: aFullMatrix nrow do: [:jj | self
			at: i1
			and: jOffset + jj
			minusFullColumn: (aFullMatrix at: jj) transpose]</body>

<body package="xMath" selector="at:and:minusTransposeFullMatrix:times:">at: i1 and: j1 minusTransposeFullMatrix: aFullMatrix times: aNumber 
	| jOffset |
	jOffset := j1 - 1.
	1 to: aFullMatrix nrow do: [:jj | self
			at: i1
			and: jOffset + jj
			minusFullColumn: (aFullMatrix at: jj) transpose
			times: aNumber]</body>

<body package="xMath" selector="at:and:plusDiagonalMatrix:">at: i1 and: j1 plusDiagonalMatrix: aDiagonalMatrix 
	| n iOffset jOffset |
	n := aDiagonalMatrix nrow.
	iOffset := i1 - 1.
	jOffset := j1 - 1.
	1 to: n do: [:ii | (self at: iOffset + ii)
			at: jOffset + ii plusNumber: (aDiagonalMatrix at: ii)]</body>

<body package="xMath" selector="at:and:plusFullColumn:">at: i1 and: j1 plusFullColumn: aFullColumn 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullColumn size do: [:ii | (self at: iOffset + ii)
			at: j1 plusNumber: (aFullColumn at: ii)]</body>

<body package="xMath" selector="at:and:plusFullColumn:times:">at: i1 and: j1 plusFullColumn: aFullColumn times: aNumber 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullColumn size do: [:ii | (self at: iOffset + ii)
			at: j1 plusNumber: (aFullColumn at: ii)
				* aNumber]</body>

<body package="xMath" selector="at:and:plusFullMatrix:">at: i1 and: j1 plusFullMatrix: aFullMatrix 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1 plusFullRow: (aFullMatrix at: ii)]</body>

<body package="xMath" selector="at:and:plusFullMatrix:times:">at: i1 and: j1 plusFullMatrix: aFullMatrix times: aNumber 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1
			plusFullRow: (aFullMatrix at: ii)
			times: aNumber]</body>

<body package="xMath" selector="at:and:plusFullRow:">at: i1 and: j1 plusFullRow: aFullRow 
	(self at: i1)
		at: j1 plusFullRow: aFullRow</body>

<body package="xMath" selector="at:and:plusFullRow:times:">at: i1 and: j1 plusFullRow: aFullRow times: aNumber 
	(self at: i1)
		at: j1
		plusFullRow: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:and:plusNumber:">at: i and: j plusNumber: aNumber 
	^(self at: i)
		at: j plusNumber: aNumber</body>

<body package="xMath" selector="at:and:plusSparseMatrix:">at: i1 and: j1 plusSparseMatrix: aSparseMatrix 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aSparseMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1 plusSparseRow: (aSparseMatrix at: ii)]</body>

<body package="xMath" selector="at:and:plusTransposeFullMatrix:">at: i1 and: j1 plusTransposeFullMatrix: aFullMatrix 
	| jOffset |
	jOffset := j1 - 1.
	1 to: aFullMatrix nrow do: [:jj | self
			at: i1
			and: jOffset + jj
			plusFullColumn: (aFullMatrix at: jj) transpose]</body>

<body package="xMath" selector="at:and:plusTransposeFullMatrix:times:">at: i1 and: j1 plusTransposeFullMatrix: aFullMatrix times: aNumber 
	| jOffset |
	jOffset := j1 - 1.
	1 to: aFullMatrix nrow do: [:jj | self
			at: i1
			and: jOffset + jj
			plusFullColumn: (aFullMatrix at: jj) transpose
			times: aNumber]</body>

<body package="xMath" selector="at:and:putFullColumn:">at: i1 and: j1 putFullColumn: aFullColumn 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullColumn size do: [:ii | self
			at: iOffset + ii
			and: j1
			put: (aFullColumn at: ii)]</body>

<body package="xMath" selector="at:and:putFullMatrix:">at: i1 and: j1 putFullMatrix: aFullMatrix 
	"Put aFullMatrix into a submatrix of self."

	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1 putFullRow: (aFullMatrix at: ii)]</body>

<body package="xMath" selector="at:and:putFullMatrix:times:">at: i1 and: j1 putFullMatrix: aFullMatrix times: aNumber 
	"Put aFullMatrix into a submatrix of self."

	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullMatrix nrow do: [:ii | (self at: iOffset + ii)
			at: j1
			putFullRow: (aFullMatrix at: ii)
			times: aNumber]</body>

<body package="xMath" selector="at:and:putFullRow:">at: i1 and: j1 putFullRow: aFullRow 
	(self at: i1)
		at: j1 putFullRow: aFullRow</body>

<body package="xMath" selector="conditionSelfByRow">conditionSelfByRow
	1 to: self nrow do: [:i | self at: i put: (self at: i) conditioned]</body>

<body package="xMath" selector="equalFullMatrix:">equalFullMatrix: aFullMatrix 
	1 to: self nrow do: [:i | (self at: i)
			equalFullRow: (aFullMatrix at: i)]</body>

<body package="xMath" selector="equalFullMatrix:at:and:">equalFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equalFullRow: (aFullMatrix at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equalFullMatrix:times:">equalFullMatrix: aFullMatrix times: aNumber 
	1 to: self nrow do: [:i | (self at: i)
			equalFullRow: (aFullMatrix at: i)
			times: aNumber]</body>

<body package="xMath" selector="equalSelfMinusFullMatrix:">equalSelfMinusFullMatrix: aFullMatrix 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfMinusFullRow: (aFullMatrix at: i)]</body>

<body package="xMath" selector="equalSelfMinusFullMatrix:at:and:">equalSelfMinusFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equalSelfMinusFullRow: (aFullMatrix at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equalSelfMinusFullMatrix:times:">equalSelfMinusFullMatrix: aFullMatrix times: aNumber 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfMinusFullRow: (aFullMatrix at: i)
			times: aNumber]</body>

<body package="xMath" selector="equalSelfPlusFullMatrix:">equalSelfPlusFullMatrix: aFullMatrix 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfPlusFullRow: (aFullMatrix at: i)]</body>

<body package="xMath" selector="equalSelfPlusFullMatrix:at:and:">equalSelfPlusFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self nrow do: [:i | (self at: i)
			equalSelfPlusFullRow: (aFullMatrix at: iiOffset + i)
			at: jj1]</body>

<body package="xMath" selector="equalSelfPlusFullMatrix:times:">equalSelfPlusFullMatrix: aFullMatrix times: aNumber 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfPlusFullRow: (aFullMatrix at: i)
			times: aNumber]</body>

<body package="xMath" selector="equalSelfTimes:minusFullMatrix:times:">equalSelfTimes: alpha minusFullMatrix: aFullMatrix times: beta 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfTimes: alpha
			minusFullRow: (aFullMatrix at: i)
			times: beta]</body>

<body package="xMath" selector="equalSelfTimes:plusFullMatrix:times:">equalSelfTimes: alpha plusFullMatrix: aFullMatrix times: beta 
	1 to: self nrow do: [:i | (self at: i)
			equalSelfTimes: alpha
			plusFullRow: (aFullMatrix at: i)
			times: beta]</body>

<body package="xMath" selector="symLowerWithUpper">symLowerWithUpper
	"Upper triangle is given."
	"Fill lower triangle with upper triangle to make matrix symmetric."

	| nrow ncol |
	nrow := self nrow.
	ncol := self ncol.
	nrow == ncol ifFalse: [self error: 'StM: Matrix must be square to be made symmetric.'].
	1 to: ncol
		do: 
			[:i | 
			| row |
			row := self at: i.
			i + 1 to: ncol do: [:j | self
					at: j
					and: i
					put: (row at: j)]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>converting</category>

<body package="xMath" selector="asDiagonalMatrix">asDiagonalMatrix
	| nrow answer |
	nrow := self nrow.
	answer := StMDiagonalMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (self at: i and: i)].
	^answer</body>

<body package="xMath" selector="asFullColumn">asFullColumn
	self ncol == 1 ifFalse: [self error: 'Matrix cannot be converted into a column.'].
	^self fullColumn: 1</body>

<body package="xMath" selector="asIdentityMatrix">asIdentityMatrix
	^StMIdentityMatrix new: self nrow</body>

<body package="xMath" selector="asSparseColumn">asSparseColumn
	self ncol == 1 ifFalse: [self error: 'Matrix cannot be converted into a column.'].
	^self sparseColumn: 1</body>

<body package="xMath" selector="asZeroMatrix">asZeroMatrix
	^StMZeroMatrix new: self nrow by: self ncol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>norms</category>

<body package="xMath" selector="rowSumNorm">rowSumNorm
	| rowsum answer |
	answer := (self at: 1) sumOfAbsElements.
	2 to: self size
		do: 
			[:i | 
			rowsum := (self at: i) sumOfAbsElements.
			answer &lt; rowsum ifTrue: [answer := rowsum]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>printing</category>

<body package="xMath" selector="outputOnFile:">outputOnFile: aString 
	| writeStream aij aijString |
	writeStream := aString asFilename writeStream.
	1 to: self nrow
		do: 
			[:i | 
			1 to: self ncol
				do: 
					[:j | 
					aij := self at: i and: j.
					aij == nil ifTrue: [aij := 0.0d].
					aijString := aij printString.
					aijString last == $d
						ifTrue: [aijString replaceAll: $d with: Character space]
						ifFalse: [aijString replaceAll: $d with: $e].
					writeStream nextPutAll: aijString.
					writeStream tab].
			writeStream cr].
	writeStream flush; close</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullMatrix class</class-id> <category>instance creation</category>

<body package="xMath" selector="a4by4MatrixFromA:r:">a4by4MatrixFromA: aA r: rxyz 
	| answer |
	answer := self new: 4 by: 4.
	answer 
		at: 1
		and: 1
		putFullMatrix: aA.
	answer 
		at: 1
		and: 4
		putFullColumn: rxyz.
	(answer at: 4) zeroSelf at: 4 put: 1.0d.
	^answer</body>

<body package="xMath" selector="fromCollection:aBlock:">fromCollection: aCollection aBlock: aBlock 
	| nrow ncol aFullMatrix |
	nrow := aCollection size.
	ncol := aCollection first size.
	aFullMatrix := self new: nrow.
	1 to: nrow
		do: 
			[:i | 
			| rowi browi |
			rowi := StMFullRow new: ncol.
			browi := aCollection at: i.
			1 to: ncol do: [:j | rowi at: j put: (aBlock value: (browi at: j))].
			aFullMatrix at: i put: rowi].
	^aFullMatrix</body>

<body package="xMath" selector="newWithElements:">newWithElements: a2DArray 
	| answer |
	answer := a2DArray shallowCopy changeClassToThatOf: (self new: 0).
	1 to: answer nrow do: [:i | answer at: i put: (StMFullRow newWithElements: (a2DArray at: i))].
	^answer</body>

<body package="xMath" selector="rotateSymbolicx:">rotateSymbolicx: the 
	| zero one sthe cthe answer |
	zero := 0.0d asConstant.
	one := 1.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: one;
		at: 2 put: zero;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: cthe;
		at: 3 put: sthe negated.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: sthe;
		at: 3 put: cthe.
	^answer</body>

<body package="xMath" selector="rotateSymbolicx:rotDot:">rotateSymbolicx: the rotDot: thedot 
	| zero sthe cthe sthedot cthedot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: cthedot;
		at: 3 put: sthedot negated.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: sthedot;
		at: 3 put: cthedot.
	^answer</body>

<body package="xMath" selector="rotateSymbolicx:rotDot:rotDDot:">rotateSymbolicx: the rotDot: thedot rotDDot: theddot 
	| zero sthe cthe sthedot cthedot stheddot ctheddot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := (sthedot * thedot + (sthe * theddot)) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: ctheddot;
		at: 3 put: stheddot negated.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: stheddot;
		at: 3 put: ctheddot.
	^answer</body>

<body package="xMath" selector="rotateSymbolicy:">rotateSymbolicy: the 
	| zero one sthe cthe answer |
	zero := 0.0d asConstant.
	one := 1.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthe;
		at: 2 put: zero;
		at: 3 put: sthe.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: one;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: sthe negated;
		at: 2 put: zero;
		at: 3 put: cthe.
	^answer</body>

<body package="xMath" selector="rotateSymbolicy:rotDot:">rotateSymbolicy: the rotDot: thedot 
	| zero sthe cthe sthedot cthedot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthedot;
		at: 2 put: zero;
		at: 3 put: sthedot.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: sthedot negated;
		at: 2 put: zero;
		at: 3 put: cthedot.
	^answer</body>

<body package="xMath" selector="rotateSymbolicy:rotDot:rotDDot:">rotateSymbolicy: the rotDot: thedot rotDDot: theddot 
	| zero sthe cthe sthedot cthedot stheddot ctheddot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := (sthedot * thedot + (sthe * theddot)) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: ctheddot;
		at: 2 put: zero;
		at: 3 put: stheddot.
	(answer at: 2)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: stheddot negated;
		at: 2 put: zero;
		at: 3 put: ctheddot.
	^answer</body>

<body package="xMath" selector="rotateSymbolicz:">rotateSymbolicz: the 
	| zero one sthe cthe answer |
	zero := 0.0d asConstant.
	one := 1.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthe;
		at: 2 put: sthe negated;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: sthe;
		at: 2 put: cthe;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: one.
	^answer</body>

<body package="xMath" selector="rotateSymbolicz:rotDot:">rotateSymbolicz: the rotDot: thedot 
	| zero sthe cthe sthedot cthedot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthedot;
		at: 2 put: sthedot negated;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: sthedot;
		at: 2 put: cthedot;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	^answer</body>

<body package="xMath" selector="rotateSymbolicz:rotDot:rotDDot:">rotateSymbolicz: the rotDot: thedot rotDDot: theddot 
	| zero sthe cthe sthedot cthedot stheddot ctheddot answer |
	zero := 0.0d asConstant.
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := (sthe * thedot) negated.
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := ((sthedot * thedot) + (sthe * theddot)) negated.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: ctheddot;
		at: 2 put: stheddot negated;
		at: 3 put: zero.
	(answer at: 2)
		at: 1 put: stheddot;
		at: 2 put: ctheddot;
		at: 3 put: zero.
	(answer at: 3)
		at: 1 put: zero;
		at: 2 put: zero;
		at: 3 put: zero.
	^answer</body>

<body package="xMath" selector="rotatex:">rotatex: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: 1.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: cthe;
		at: 3 put: 0.0d - sthe.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: sthe;
		at: 3 put: cthe.
	^answer</body>

<body package="xMath" selector="rotatex:rotDot:">rotatex: the rotDot: thedot 
	| sthe cthe sthedot cthedot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: cthedot;
		at: 3 put: 0.0d - sthedot.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: sthedot;
		at: 3 put: cthedot.
	^answer</body>

<body package="xMath" selector="rotatex:rotDot:rotDDot:">rotatex: the rotDot: thedot rotDDot: theddot 
	| sthe cthe sthedot cthedot stheddot ctheddot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := 0.0d - (sthedot * thedot) - (sthe * theddot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: ctheddot;
		at: 3 put: 0.0d - stheddot.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: stheddot;
		at: 3 put: ctheddot.
	^answer</body>

<body package="xMath" selector="rotatey:">rotatey: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthe;
		at: 2 put: 0.0d;
		at: 3 put: sthe.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: 1.0d;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d - sthe;
		at: 2 put: 0.0d;
		at: 3 put: cthe.
	^answer</body>

<body package="xMath" selector="rotatey:rotDot:">rotatey: the rotDot: thedot 
	| sthe cthe sthedot cthedot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthedot;
		at: 2 put: 0.0d;
		at: 3 put: sthedot.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d - sthedot;
		at: 2 put: 0.0d;
		at: 3 put: cthedot.
	^answer</body>

<body package="xMath" selector="rotatey:rotDot:rotDDot:">rotatey: the rotDot: thedot rotDDot: theddot 
	| sthe cthe sthedot cthedot stheddot ctheddot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := 0.0d - (sthedot * thedot) - (sthe * theddot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: ctheddot;
		at: 2 put: 0.0d;
		at: 3 put: stheddot.
	(answer at: 2)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d - stheddot;
		at: 2 put: 0.0d;
		at: 3 put: ctheddot.
	^answer</body>

<body package="xMath" selector="rotatez:">rotatez: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthe;
		at: 2 put: 0.0d - sthe;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: sthe;
		at: 2 put: cthe;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 1.0d.
	^answer</body>

<body package="xMath" selector="rotatez:rotDot:">rotatez: the rotDot: thedot 
	| sthe cthe sthedot cthedot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: cthedot;
		at: 2 put: 0.0d - sthedot;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: sthedot;
		at: 2 put: cthedot;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	^answer</body>

<body package="xMath" selector="rotatez:rotDot:rotDDot:">rotatez: the rotDot: thedot rotDDot: theddot 
	| sthe cthe sthedot cthedot stheddot ctheddot answer |
	sthe := the sin.
	cthe := the cos.
	sthedot := cthe * thedot.
	cthedot := 0.0d - (sthe * thedot).
	stheddot := cthedot * thedot + (cthe * theddot).
	ctheddot := 0.0d - (sthedot * thedot) - (sthe * theddot).
	answer := self new: 3 by: 3.
	(answer at: 1)
		at: 1 put: ctheddot;
		at: 2 put: 0.0d - stheddot;
		at: 3 put: 0.0d.
	(answer at: 2)
		at: 1 put: stheddot;
		at: 2 put: ctheddot;
		at: 3 put: 0.0d.
	(answer at: 3)
		at: 1 put: 0.0d;
		at: 2 put: 0.0d;
		at: 3 put: 0.0d.
	^answer</body>

<body package="xMath" selector="rotationMatrixFromOrigin:xPoint:yPoint:">rotationMatrixFromOrigin: origin xPoint: xPoint yPoint: yPoint 
	"
	X point and Y point method of specifying orientation of a coordinate frame. Used in 
	ADAMS. 
	origin is the coordinate of the origin. 
	xPoint is the coordinate of a point on the positive x axis. 
	yPoint is the coordinate of a point on the positive xy plane. 
	The three points must form a triangle. The closer to equilateral the better. 
	"

	^self rotationMatrixFromxDir: xPoint - origin yDir: yPoint - origin</body>

<body package="xMath" selector="rotationMatrixFromOrigin:xPoint:zPoint:">rotationMatrixFromOrigin: origin xPoint: xPoint zPoint: zPoint 
	"
	origin is the coordinate of the origin. 
	xPoint is the coordinate of a point on the positive x axis. 
	zPoint is the coordinate of a point on the positive xz plane. 
	The three points must form a triangle. The closer to equilateral the better. 
	"

	^self rotationMatrixFromxDir: xPoint - origin zDir: zPoint - origin</body>

<body package="xMath" selector="rotationMatrixFromOrigin:zPoint:xPoint:">rotationMatrixFromOrigin: origin zPoint: zPoint xPoint: xPoint 
	"
	origin is the coordinate of the origin. 
	zPoint is the coordinate of a point on the positive z axis. 
	xPoint is the coordinate of a point on the positive xz plane. 
	The three points must for a triangle. The closer to equilateral the better. 
	"

	^self rotationMatrixFromzDir: zPoint - origin xDir: xPoint - origin</body>

<body package="xMath" selector="rotationMatrixFromOrigin:zPoint:yPoint:">rotationMatrixFromOrigin: origin zPoint: zPoint yPoint: yPoint 
	"
	origin is the coordinate of the origin. 
	zPoint is the coordinate of a point on the positive z axis. 
	yPoint is the coordinate of a point on the positive yz plane. 
	The three points must for a triangle. The closer to equilateral the better. 
	"

	^self rotationMatrixFromzDir: zPoint - origin yDir: yPoint - origin</body>

<body package="xMath" selector="rotationMatrixFromxDir:yDir:">rotationMatrixFromxDir: xDir yDir: yDir 
	"
	xDir is the direction of the positive x axis. 
	yDir is the direction of the positive xy plane. 
	The directions must not be parallel.
	"

	| aAcol1 aAcol3 aAcol2 aA |
	aAcol1 := xDir normalizeSelf.	"x axis"
	aAcol3 := (aAcol1 cross: yDir) normalizeSelf.	"z axis"
	aAcol2 := (aAcol3 cross: aAcol1) normalizeSelf.	"y axis"
	aA := self new: 3 by: 3.
	aA at: 1 and: 1 putFullColumn: aAcol1.
	aA at: 1 and: 2 putFullColumn: aAcol2.
	aA at: 1 and: 3 putFullColumn: aAcol3.
	^aA</body>

<body package="xMath" selector="rotationMatrixFromxDir:zDir:">rotationMatrixFromxDir: xDir zDir: zDir 
	"
	xDir is the direction of the positive x axis. 
	zDir is the direction of the positive xz plane. 
	The directions must not be paralle.
	"

	| aAcol1 aAcol3 aAcol2 aA |
	aAcol1 := xDir normalizeSelf.	"x axis"
	aAcol2 := (zDir cross: aAcol1) normalizeSelf.	"y axis"
	aAcol3 := (aAcol1 cross: aAcol2) normalizeSelf.	"z axis"
	aA := self new: 3 by: 3.
	aA at: 1 and: 1 putFullColumn: aAcol1.
	aA at: 1 and: 2 putFullColumn: aAcol2.
	aA at: 1 and: 3 putFullColumn: aAcol3.
	^aA</body>

<body package="xMath" selector="rotationMatrixFromzDir:xDir:">rotationMatrixFromzDir: zDir xDir: xDir 
	"
	zDir is the direction of the positive z axis. 
	xDir is the direction of the positive xz plane. 
	The directions must not be parallel.
	"

	| aAcol1 aAcol3 aAcol2 aA |
	aAcol3 := zDir normalizeSelf.	"z axis"
	aAcol2 := (aAcol3 cross: xDir) normalizeSelf.	"y axis"
	aAcol1 := (aAcol2 cross: aAcol3) normalizeSelf.	"x axis"
	aA := self new: 3 by: 3.
	aA at: 1 and: 1 putFullColumn: aAcol1.
	aA at: 1 and: 2 putFullColumn: aAcol2.
	aA at: 1 and: 3 putFullColumn: aAcol3.
	^aA</body>

<body package="xMath" selector="rotationMatrixFromzDir:yDir:">rotationMatrixFromzDir: zDir yDir: yDir 
	"
	zDir is the direction of the positive z axis. 
	yDir is the direction of the positive yz plane. 
	The directions must not be parallel.
	"

	| aAcol1 aAcol3 aAcol2 aA |
	aAcol3 := zDir normalizeSelf.	"z axis"
	aAcol1 := (yDir cross: aAcol3) normalizeSelf.	"x axis"
	aAcol2 := (aAcol3 cross: aAcol1) normalizeSelf.	"y axis"
	aA := self new: 3 by: 3.
	aA at: 1 and: 1 putFullColumn: aAcol1.
	aA at: 1 and: 2 putFullColumn: aAcol2.
	aA at: 1 and: 3 putFullColumn: aAcol3.
	^aA</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix class</class-id> <category>accessing</category>

<body package="xMath" selector="veryShortName">veryShortName
	^'Mat'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="bryantAngles">bryantAngles
	| answer sthe2y the1x the2y the3z cthe1x sthe1x y x |
	answer := StCAD.StGeo.GEOEulerAnglesxyz new.
	sthe2y := self at: 1 and: 3.
	sthe2y abs &gt; (1.0d - 1.0d-12)
		ifTrue: [sthe2y strictlyPositive
				ifTrue: 
					[the1x := Double arcTanMpiTOpiY: (self at: 2 and: 1)
								overX: (self at: 2 and: 2).
					the2y := Double pi / 2.0d.
					the3z := 0.0d]
				ifFalse: 
					[the1x := Double arcTanMpiTOpiY: (self at: 3 and: 2)
								overX: (self at: 3 and: 1).
					the2y := Double pi / -2.0d.
					the3z := 0.0d]]
		ifFalse: 
			[the1x := Double arcTanMpiTOpiY: (self at: 2 and: 3) negated overX: (self at: 3 and: 3).
			cthe1x := the1x cos.
			sthe1x := the1x sin.
			y := sthe2y.
			x := cthe1x abs &gt; sthe1x abs
						ifTrue: [(self at: 3 and: 3)
								/ cthe1x]
						ifFalse: [(self at: 2 and: 3)
								/ sthe1x negated].
			the2y := Double arcTanMpiTOpiY: y overX: x.
			the3z := Double arcTanMpiTOpiY: (self at: 1 and: 2) negated overX: (self at: 1 and: 1)].
	answer at: 1 put: the1x.
	answer at: 2 put: the2y.
	answer at: 3 put: the3z.
	^answer</body>

<body package="xMath" selector="eulerParameters">eulerParameters
	"Given [A], compute Euler parameter."

	| traceA qE OneMinusTraceDivFour dumSq dum max num maxE FourE |
	traceA := self trace.
	qE := StMEulerParameters new.
	OneMinusTraceDivFour := 1.0d - traceA / 4.0d.
	1 to: 3
		do: 
			[:i | 
			dumSq := (self at: i and: i)
						/ 2.0d + OneMinusTraceDivFour.
			dum := dumSq &gt; 0.0d
						ifTrue: [dumSq sqrt]
						ifFalse: [0.0d].
			qE at: i put: dum].
	dumSq := 1.0d + traceA / 4.0d.
	dum := dumSq &gt; 0.0d
				ifTrue: [dumSq sqrt]
				ifFalse: [0.0d].
	qE at: 4 put: dum.
	max := 0.0d.
	1 to: 4
		do: 
			[:i | 
			num := qE at: i.
			max &lt; num
				ifTrue: 
					[max := num.
					maxE := i]].
	maxE = 1
		ifTrue: 
			[FourE := 4.0d * (qE at: 1).
			qE at: 2 put: (self at: 1 and: 2)
					+ (self at: 2 and: 1) / FourE.
			qE at: 3 put: (self at: 1 and: 3)
					+ (self at: 3 and: 1) / FourE.
			qE at: 4 put: (self at: 3 and: 2)
					- (self at: 2 and: 3) / FourE].
	maxE = 2
		ifTrue: 
			[FourE := 4.0d * (qE at: 2).
			qE at: 1 put: (self at: 1 and: 2)
					+ (self at: 2 and: 1) / FourE.
			qE at: 3 put: (self at: 2 and: 3)
					+ (self at: 3 and: 2) / FourE.
			qE at: 4 put: (self at: 1 and: 3)
					- (self at: 3 and: 1) / FourE].
	maxE = 3
		ifTrue: 
			[FourE := 4.0d * (qE at: 3).
			qE at: 1 put: (self at: 1 and: 3)
					+ (self at: 3 and: 1) / FourE.
			qE at: 2 put: (self at: 2 and: 3)
					+ (self at: 3 and: 2) / FourE.
			qE at: 4 put: (self at: 2 and: 1)
					- (self at: 1 and: 2) / FourE].
	maxE = 4
		ifTrue: 
			[FourE := 4.0d * (qE at: 4).
			qE at: 1 put: (self at: 3 and: 2)
					- (self at: 2 and: 3) / FourE.
			qE at: 2 put: (self at: 1 and: 3)
					- (self at: 3 and: 1) / FourE.
			qE at: 3 put: (self at: 2 and: 1)
					- (self at: 1 and: 2) / FourE].
	^qE conditionSelf calc</body>

<body package="xMath" selector="matrixSolverClass">matrixSolverClass
	^StMGEFullMatParPv3</body>

<body package="xMath" selector="normalAndRotation">normalAndRotation
	| normal a33 rotation answer |
	normal := self column: 3.
	a33 := self at: 3 and: 3.
	rotation := a33 abs &gt; (1.0d - 1.0d-3) 
				ifTrue: 
					[a33 sign 
						* (Double arcTan0to2piY: (self at: 2 and: 1) overX: (self at: 1 and: 1))]
				ifFalse: 
					[Double arcTan0to2piY: (self at: 3 and: 1) overX: (self at: 3 and: 2)].
	answer := StMFullColumn new: 4.
	answer at: 1 putFullColumn: normal.
	answer at: 4 put: rotation.
	^answer</body>

<body package="xMath" selector="secondDimensionClass">secondDimensionClass
	^StMFullRow</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>basic ops</category>

<body package="xMath" selector="eigenvalues">eigenvalues
	"3 by 3 positive definite case only. Generalise later."
	"Rounding error can be significant, e.g. (diag 100.0d 100.0d 1.0d) gives only 8 digit 
	accuracy."

	| a11 a12 a13 a22 a23 a33 a b c p q phiDiv3 twoSqrtMinusp piDiv3 dum roots lam1 lam2 lam3 average |
	a11 := self at: 1 and: 1.
	a12 := self at: 1 and: 2.
	a13 := self at: 1 and: 3.
	a22 := self at: 2 and: 2.
	a23 := self at: 2 and: 3.
	a33 := self at: 3 and: 3.
	a := (a11 + a22 + a33) negated.
	b := a11 * a22 + (a11 * a33) + (a22 * a33) - (a12 * a12) - (a13 * a13) - (a23 * a23).
	c := a11 * a23 * a23 + (a22 * a13 * a13) + (a33 * a12 * a12) - (a11 * a22 * a33) - (2.0d * a12 * a13 * a23).
	p := b - (a * a / 3.0d) / 3.0d.
	q := c + (2.0d * a * a * a / 27.0d) - (a * b / 3.0d) / 2.0d.
	ArithmeticValue divisionByZeroSignal
		handle: 
			[:ex | 
			phiDiv3 := 0.0d.
			ex return]
		do: [phiDiv3 := (q negated / (p * p * p) negated sqrt) modifiedArcCos / 3.0d].
	twoSqrtMinusp := 2.0d * p negated sqrt.
	piDiv3 := Double pi / 3.0d.
	dum := SortedCollection new.
	dum add: twoSqrtMinusp * phiDiv3 cos.
	dum add: twoSqrtMinusp * (phiDiv3 + piDiv3) cos negated.
	dum add: twoSqrtMinusp * (phiDiv3 - piDiv3) cos negated.
	roots := StMDiagonalMatrix new: 3.
	1 to: 3 do: [:i | roots at: i put: (dum at: i)
				- (a / 3.0d)].
	lam1 := roots at: 1.
	lam2 := roots at: 2.
	lam3 := roots at: 3.
	(lam2 = 0 or: [(lam1 / lam2 - 1.0d) abs &lt; 1.0d-6])
		ifTrue: [(lam3 = 0 or: [(lam2 / lam3 - 1.0d) abs &lt; 1.0d-6])
				ifTrue: 
					["All are equal."
					average := lam1 + lam2 + lam3 / 3.0d.
					lam1 := average.
					lam2 := average.
					lam3 := average]
				ifFalse: 
					["lam1 = lam2"
					average := lam1 + lam2 / 2.0d.
					lam1 := average.
					lam2 := average]]
		ifFalse: [(lam2 / lam3 - 1.0d) abs &lt; 1.0d-6
				ifTrue: 
					["lam2 = lam3"
					average := lam2 + lam3 / 2.0d.
					lam2 := average.
					lam3 := average]].
	roots at: 1 put: lam1.
	roots at: 2 put: lam2.
	roots at: 3 put: lam3.
	^roots</body>

<body package="xMath" selector="eigenvectorsFor:">eigenvectorsFor: eigenvalues 
	"For inertia matrix case only. Eigenvalues are orders from smallest to largest."

	| lam1 lam2 lam3 aAcm eigenvector2 eigenvector3 eigenvector1 |
	lam1 := eigenvalues at: 1.
	lam2 := eigenvalues at: 2.
	lam3 := eigenvalues at: 3.
	lam1 = lam2
		ifTrue: [lam2 = lam3
				ifTrue: [^aAcm := (StMFullMatrix identity: 3)]
				ifFalse: 
					[eigenvector2 := self eigenvectorFor: lam2.
					eigenvector3 := self eigenvectorFor: lam3.
					eigenvector2 normalizeSelf.
					eigenvector3 normalizeSelf.
					(eigenvector2 at: 2)
						&lt; 0.0d ifTrue: [eigenvector2 negateSelf].
					(eigenvector3 at: 3)
						&lt; 0.0d ifTrue: [eigenvector3 negateSelf].
					eigenvector1 := eigenvector2 cross: eigenvector3]]
		ifFalse: 
			[eigenvector1 := self eigenvectorFor: lam1.
			eigenvector2 := self eigenvectorFor: lam2.
			eigenvector1 normalizeSelf.
			eigenvector2 normalizeSelf.
			(eigenvector1 at: 1)
				&lt; 0.0d ifTrue: [eigenvector1 negateSelf].
			(eigenvector2 at: 2)
				&lt; 0.0d ifTrue: [eigenvector2 negateSelf].
			eigenvector3 := eigenvector1 cross: eigenvector2].
	aAcm := StMFullMatrix new: 3 by: 3.
	aAcm at: 1 and: 1 putFullColumn: eigenvector1.
	aAcm at: 1 and: 2 putFullColumn: eigenvector2.
	aAcm at: 1 and: 3 putFullColumn: eigenvector3.
	^aAcm</body>

<body package="xMath" selector="minusFullMatrix:">minusFullMatrix: aFullMatrix 
	"No checking for speed. Assumes correct dimensions and type."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				minusFullRow: (aFullMatrix at: i))].
	^answer</body>

<body package="xMath" selector="minusFullMatrix:times:">minusFullMatrix: aFullMatrix times: aNumber 
	"No checking for speed. Assumes correct dimensions and type."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				minusFullRow: (aFullMatrix at: i)
				times: aNumber)].
	^answer</body>

<body package="xMath" selector="minusSelfTransposed">minusSelfTransposed
	^self minusFullMatrix: self transpose</body>

<body package="xMath" selector="plusFullMatrix:">plusFullMatrix: aFullMatrix 
	"No checking for speed. Assumes correct dimensions and type."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				plusFullRow: (aFullMatrix at: i))].
	^answer</body>

<body package="xMath" selector="plusFullMatrix:times:">plusFullMatrix: aFullMatrix times: aNumber 
	"No checking for speed. Assumes correct dimensions and type."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				plusFullRow: (aFullMatrix at: i)
				times: aNumber)].
	^answer</body>

<body package="xMath" selector="plusSelfTransposed">plusSelfTransposed
	^self plusFullMatrix: self transpose</body>

<body package="xMath" selector="times:minusFullMatrix:">times: alpha minusFullMatrix: aFullMatrix 
	"a*alpha - b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				times: alpha minusFullRow: (aFullMatrix at: i))].
	^answer</body>

<body package="xMath" selector="times:minusFullMatrix:times:">times: beta minusFullMatrix: aFullMatrix times: alpha 
	"a*alpha + b*beta = b*beta + a*alpha."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				times: beta
				minusFullRow: (aFullMatrix at: i)
				times: alpha)].
	^answer</body>

<body package="xMath" selector="times:plusFullMatrix:">times: alpha plusFullMatrix: aFullMatrix 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				times: alpha plusFullRow: (aFullMatrix at: i))].
	^answer</body>

<body package="xMath" selector="times:plusFullMatrix:times:">times: beta plusFullMatrix: aFullMatrix times: alpha 
	"a*alpha + b*beta = b*beta + a*alpha."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				times: beta
				plusFullRow: (aFullMatrix at: i)
				times: alpha)].
	^answer</body>

<body package="xMath" selector="timesZeroColumn:">timesZeroColumn: aZeroColumn 
	"a*b = a(i,j)b(j) sum j."

	^aZeroColumn class new: self nrow</body>

<body package="xMath" selector="timesZeroMatrix:">timesZeroMatrix: aZeroMatrix 
	"a*b = a(i,j)b(j,k) sum j."

	^aZeroMatrix class new: self nrow by: aZeroMatrix ncol</body>

<body package="xMath" selector="transpose">transpose
	"Returns a new Matrix which is the transpose of self."

	| nrow ncol answer rowi |
	nrow := self nrow.
	ncol := self ncol.
	answer := self class new: ncol by: nrow.
	1 to: nrow
		do: 
			[:i | 
			rowi := self at: i.
			1 to: ncol do: [:j | answer
					at: j
					and: i
					put: (rowi at: j)]].
	^answer</body>

<body package="xMath" selector="transposeTimes:">transposeTimes: aNumber 
	| nrow ncol answer |
	nrow := self nrow.
	ncol := self ncol.
	answer := self class new: ncol by: nrow.
	1 to: nrow
		do: 
			[:i | 
			| aVectori |
			aVectori := self at: i.
			1 to: ncol do: [:j | answer
					at: j
					and: i
					put: (aVectori at: j)
							* aNumber]].
	^answer</body>

<body package="xMath" selector="transposeTimesDiagonalMatrix:">transposeTimesDiagonalMatrix: aDiagonalMatrix 
	"aTb = (bTa)T=(ba)T"

	^(aDiagonalMatrix timesFullMatrix: self) transpose</body>

<body package="xMath" selector="transposeTimesFullColumn1:">transposeTimesFullColumn1: aFullColumn 
	"aT*b = a(i,j)b(i) sum i."

	| answer nrow ncol |
	answer := (self at: 1)
				times: (aFullColumn at: 1).
	nrow := self nrow.
	ncol := self ncol.
	2 to: nrow
		do: 
			[:i | 
			| ai bi |
			ai := self at: i.
			bi := aFullColumn at: i.
			1 to: ncol do: [:j | answer at: j put: (answer at: j)
						+ ((ai at: j)
								* bi)]].
	^answer</body>

<body package="xMath" selector="transposeTimesFullColumn:">transposeTimesFullColumn: aFullColumn 
	"aT*b = (bTa)T a(i,j)b(i) sum i."
	"Transpose of vector is easier than transpose of matrix."

	^(aFullColumn transpose timesFullMatrix: self) transpose</body>

<body package="xMath" selector="transposeTimesZeroColumn:">transposeTimesZeroColumn: aZeroColumn 
	"aT*b = a(i,j)b(i) sum i."

	^aZeroColumn class new: self ncol</body>

<body package="xMath" selector="transposeTimesZeroMatrix:">transposeTimesZeroMatrix: aZeroMatrix 
	"aT*b = a(i,j)b(i,k) sum i."

	^aZeroMatrix class new: self ncol by: aZeroMatrix ncol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>ops on self</category>

<body package="xMath" selector="at:and:minusFullColumn:">at: i1 and: j1 minusFullColumn: aFullColumn 
	| iOffset rowi |
	iOffset := i1 - 1.
	1 to: aFullColumn size
		do: 
			[:ii | 
			rowi := self at: iOffset + ii.
			rowi at: j1 put: (rowi at: j1)
					- (aFullColumn at: ii)]</body>

<body package="xMath" selector="at:and:minusFullColumn:times:">at: i1 and: j1 minusFullColumn: aFullColumn times: aNumber 
	| iOffset rowi |
	iOffset := i1 - 1.
	1 to: aFullColumn size
		do: 
			[:ii | 
			rowi := self at: iOffset + ii.
			rowi at: j1 put: (rowi at: j1)
					- ((aFullColumn at: ii)
							* aNumber)]</body>

<body package="xMath" selector="at:and:minusNumber:">at: i and: j minusNumber: aNumber 
	| rowi |
	rowi := self at: i.
	rowi at: j put: (rowi at: j)
			- aNumber</body>

<body package="xMath" selector="at:and:plusFullColumn:">at: i1 and: j1 plusFullColumn: aFullColumn 
	| iOffset rowi |
	iOffset := i1 - 1.
	1 to: aFullColumn size
		do: 
			[:ii | 
			rowi := self at: iOffset + ii.
			rowi at: j1 put: (rowi at: j1)
					+ (aFullColumn at: ii)]</body>

<body package="xMath" selector="at:and:plusFullColumn:times:">at: i1 and: j1 plusFullColumn: aFullColumn times: aNumber 
	| iOffset rowi |
	iOffset := i1 - 1.
	1 to: aFullColumn size
		do: 
			[:ii | 
			rowi := self at: iOffset + ii.
			rowi at: j1 put: (rowi at: j1)
					+ ((aFullColumn at: ii)
							* aNumber)]</body>

<body package="xMath" selector="at:and:plusNumber:">at: i and: j plusNumber: aNumber 
	| rowi |
	rowi := self at: i.
	rowi at: j put: (rowi at: j)
			+ aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>testing</category>

<body package="xMath" selector="isDiagonalToWithin:">isDiagonalToWithin: ratio 
	| maxElement tol nrow |
	maxElement := self maxElement.
	tol := ratio * maxElement.
	nrow := self nrow.
	nrow == self ncol
		ifTrue: 
			[1 to: nrow do: [:i | i + 1 to: nrow
					do: 
						[:j | 
						(self at: i and: j) abs &gt; tol ifTrue: [^false].
						(self at: j and: i) abs &gt; tol ifTrue: [^false]]].
			^true]
		ifFalse: [^false]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>converting</category>

<body package="xMath" selector="asFullMatrix">asFullMatrix
	^self</body>

<body package="xMath" selector="asSparseMatrix">asSparseMatrix
	| nrow ncol answer tol fullRowi sparseRowi aij |
	nrow := self nrow.
	ncol := self ncol.
	answer := StMSparseMatrix new: nrow by: ncol.
	tol := self maxElement * StMMachineAccuracy OfDouble.
	1 to: nrow
		do: 
			[:i | 
			fullRowi := self at: i.
			sparseRowi := answer at: i.
			1 to: ncol
				do: 
					[:j | 
					aij := fullRowi at: j.
					aij abs &gt;= tol ifTrue: [sparseRowi at: j put: aij]]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>CADSM</category>

<body package="xMath" selector="asJunMatrix">asJunMatrix
	| nrow ncol answer |
	nrow := self nrow.
	ncol := self ncol.
	answer := JunMatrix new: nrow by: ncol.
	1 to: nrow
		do: [:i | 1 to: ncol do: [:j | answer atPoint: i @ j put: (self at: i and: j)]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullMatrix</class-id> <category>MbD</category>

<body package="xMath" selector="mbdEulerParameters">mbdEulerParameters
	"Given [A], compute Euler parameter."

	| traceA qE OneMinusTraceDivFour dumSq dum max num maxE FourE |
	traceA := self trace.
	qE := StCAD.StMbD.MbDEulerParameters new.
	OneMinusTraceDivFour := 1.0d - traceA / 4.0d.
	1 to: 3
		do: 
			[:i | 
			dumSq := (self at: i and: i)
						/ 2.0d + OneMinusTraceDivFour.
			dum := dumSq &gt; 0.0d
						ifTrue: [dumSq sqrt]
						ifFalse: [0.0d].
			qE at: i put: dum].
	dumSq := 1.0d + traceA / 4.0d.
	dum := dumSq &gt; 0.0d
				ifTrue: [dumSq sqrt]
				ifFalse: [0.0d].
	qE at: 4 put: dum.
	max := 0.0d.
	1 to: 4
		do: 
			[:i | 
			num := qE at: i.
			max &lt; num
				ifTrue: 
					[max := num.
					maxE := i]].
	maxE = 1
		ifTrue: 
			[FourE := 4.0d * (qE at: 1).
			qE at: 2 put: (self at: 1 and: 2)
					+ (self at: 2 and: 1) / FourE.
			qE at: 3 put: (self at: 1 and: 3)
					+ (self at: 3 and: 1) / FourE.
			qE at: 4 put: (self at: 3 and: 2)
					- (self at: 2 and: 3) / FourE].
	maxE = 2
		ifTrue: 
			[FourE := 4.0d * (qE at: 2).
			qE at: 1 put: (self at: 1 and: 2)
					+ (self at: 2 and: 1) / FourE.
			qE at: 3 put: (self at: 2 and: 3)
					+ (self at: 3 and: 2) / FourE.
			qE at: 4 put: (self at: 1 and: 3)
					- (self at: 3 and: 1) / FourE].
	maxE = 3
		ifTrue: 
			[FourE := 4.0d * (qE at: 3).
			qE at: 1 put: (self at: 1 and: 3)
					+ (self at: 3 and: 1) / FourE.
			qE at: 2 put: (self at: 2 and: 3)
					+ (self at: 3 and: 2) / FourE.
			qE at: 4 put: (self at: 2 and: 1)
					- (self at: 1 and: 2) / FourE].
	maxE = 4
		ifTrue: 
			[FourE := 4.0d * (qE at: 4).
			qE at: 1 put: (self at: 3 and: 2)
					- (self at: 2 and: 3) / FourE.
			qE at: 2 put: (self at: 1 and: 3)
					- (self at: 3 and: 1) / FourE.
			qE at: 3 put: (self at: 2 and: 1)
					- (self at: 1 and: 2) / FourE].
	^qE conditionSelf calc</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseMatrix class</class-id> <category>instance creation</category>

<body package="xMath" selector="newWithElements:">newWithElements: a2DArray 
	^(StMFullMatrix newWithElements: a2DArray) asSparseMatrix</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseMatrix class</class-id> <category>accessing</category>

<body package="xMath" selector="veryShortName">veryShortName
	^'SpMat'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="matrixSolverClass">matrixSolverClass
	^StMGESpMatParPvMarkoFast3</body>

<body package="xMath" selector="secondDimensionClass">secondDimensionClass
	^StMSparseRow</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseMatrix</class-id> <category>instance creation</category>

<body package="xMath" selector="by:">by: secondSize 
	"Add second dimension to matrix. Used by new:by: only."

	| rowi |
	1 to: self nrow
		do: 
			[:i | 
			rowi := self secondDimensionClass new: (secondSize min: 7).
			rowi fullsize: secondSize.
			self at: i put: rowi]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseMatrix</class-id> <category>basic ops</category>

<body package="xMath" selector="minusSparseMatrix:">minusSparseMatrix: aSparseMatrix 
	"a - b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				minusSparseRow: (aSparseMatrix at: i))].
	^answer</body>

<body package="xMath" selector="minusSparseMatrix:times:">minusSparseMatrix: aSparseMatrix times: beta 
	"a - b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				minusSparseRow: (aSparseMatrix at: i)
				times: beta)].
	^answer</body>

<body package="xMath" selector="plusSparseMatrix:">plusSparseMatrix: aSparseMatrix 
	"a + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				plusSparseRow: (aSparseMatrix at: i))].
	^answer</body>

<body package="xMath" selector="plusSparseMatrix:times:">plusSparseMatrix: aSparseMatrix times: beta 
	"a + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				plusSparseRow: (aSparseMatrix at: i)
				times: beta)].
	^answer</body>

<body package="xMath" selector="times:minusSparseMatrix:">times: alpha minusSparseMatrix: aSparseMatrix 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				times: alpha minusSparseRow: (aSparseMatrix at: i))].
	^answer</body>

<body package="xMath" selector="times:minusSparseMatrix:times:">times: alpha minusSparseMatrix: aSparseMatrix times: beta 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				times: alpha
				minusSparseRow: (aSparseMatrix at: i)
				times: beta)].
	^answer</body>

<body package="xMath" selector="times:plusSparseMatrix:">times: alpha plusSparseMatrix: aSparseMatrix 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				times: alpha plusSparseRow: (aSparseMatrix at: i))].
	^answer</body>

<body package="xMath" selector="times:plusSparseMatrix:times:">times: alpha plusSparseMatrix: aSparseMatrix times: beta 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| answer |
	answer := self shallowCopy.
	1 to: answer nrow do: [:i | answer at: i put: ((answer at: i)
				times: alpha
				plusSparseRow: (aSparseMatrix at: i)
				times: beta)].
	^answer</body>

<body package="xMath" selector="transpose">transpose
	"Returns a new Matrix which is the transpose of self."

	| nrow answer rowi |
	nrow := self nrow.
	answer := self class new: self ncol by: nrow.
	1 to: nrow
		do: 
			[:i | 
			rowi := self at: i.
			rowi keysAndValuesDo: [:j :value | answer
					at: j
					and: i
					put: value]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseMatrix</class-id> <category>converting</category>

<body package="xMath" selector="asFullMatrix">asFullMatrix
	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (self at: i) asFullRow].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStableStartingBDF</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	iStep := 0.
	order := iStep + 1</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	self initialize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStableStartingBDF</class-id> <category>accessing</category>

<body package="xMath" selector="iStep:">iStep: integer 
	"iStep is the current step of interest."
	"iStep must increase consecutively."

	| iStepNew |
	iStepNew := iStep + 1.
	iStepNew == integer
		ifTrue: 
			[iStep := iStepNew.
			order := iStep + 1]
		ifFalse: [self error: 'Not appropriate iStep.']</body>

<body package="xMath" selector="nStep">nStep
	^order - 1</body>

<body package="xMath" selector="order:">order: integer 
	"order is controlled by iStep."

	order == integer ifFalse: [self error: 'iStep and order must be consistent.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStableStartingBDF</class-id> <category>calc</category>

<body package="xMath" selector="derivative:present:past:presentDerivative:pastDerivative:">derivative: i present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	| series |
	i == 0 ifTrue: [^y copy].
	series := StMArray new: order.
	1 to: order - 1 do: [:j | series at: j put: (ypast at: j)
				- y].
	series at: order put: (ydotpast at: order - 1).
	^(operatorMatrix at: i)
		dot: series</body>

<body package="xMath" selector="derivative:with:">derivative: i with: series 
	self shouldNotImplement</body>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	"
	This form is numerically more stable and is prefered over the full Taylor Matrix. 
	For method order 3: 
	|	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1) - q(t)	| 
	|	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	| 
	|		1		(t2 - t)		(t2 - t)^2/2!	|	|qddd(t)|		|qd(t2) 	| 
	"

	self instanciateTaylorMatrix.
	1 to: order - 1 do: [:i | self
			formTaylorRow: i
			withTimeNode: i
			derivative: 0].
	self
		formTaylorRow: order
		withTimeNode: order - 1
		derivative: 1</body>

<body package="xMath" selector="pvdotpv">pvdotpv
	"pvdotpv := operatorMatrix timesColumn: #(-1.0d ... -1.0d, 0.0d)."

	| row1 sum |
	row1 := operatorMatrix at: 1.
	sum := 0.0d.
	1 to: order - 1 do: [:i | sum := sum - (row1 at: i)].
	^sum</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIntegrator class</class-id> <category>class initialization</category>

<body package="xMath" selector="initialize">initialize
	"StMIntegrator initialize."

	self initSignals</body>

<body package="xMath" selector="initSignals">initSignals
	StMIntegratorError notifierString: #'StM: Integrator error'; nameClass: self message: #integratorError.
	StMDiscontinuityError notifierString: #'StM: A discontinuity is found.'; nameClass: self message: #discontinuityError.
	StMTooManyTriesError notifierString: #'StM: Number of tries exceeded.'; nameClass: self message: #tooManyTriesError.
	StMTooSmallStepSizeError notifierString: #'StM: Step size is too small.'; nameClass: self message: #tooSmallStepSizeError</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="direction">direction
	^direction</body>

<body package="xMath" selector="direction:">direction: double 
	direction := double</body>

<body package="xMath" selector="system:">system: object 
	system := object</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIntegrator</class-id> <category>output</category>

<body package="xMath" selector="logString:">logString: string 
	system logString: string</body>

<body package="xMath" selector="logString:withArgument:">logString: string withArgument: string1 
	system logString: string withArgument: string1</body>

<body package="xMath" selector="logString:withArguments:">logString: string withArguments: arrayOfStrings 
	system logString: string withArguments: arrayOfStrings</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIntegratorInterface</class-id> <category>initialize-release</category>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	tstart := system startTime.
	self hout: system outputStepSize.
	hmax := system maxStepSize.
	hmin := system minStepSize.
	tout := system firstOutputTime.
	tend := system endTime.
	direction := tstart &lt; tend
				ifTrue: [1.0d]
				ifFalse: [-1.0d]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIntegratorInterface</class-id> <category>accessing</category>

<body package="xMath" selector="changeTime:">changeTime: aDouble 
	system time: aDouble</body>

<body package="xMath" selector="hmax">hmax
	^hmax</body>

<body package="xMath" selector="hmax:">hmax: aDouble 
	hmax := aDouble</body>

<body package="xMath" selector="hmin">hmin
	^hmin</body>

<body package="xMath" selector="hmin:">hmin: aDouble 
	hmin := aDouble</body>

<body package="xMath" selector="hout">hout
	^hout</body>

<body package="xMath" selector="hout:">hout: aDouble 
	hout := aDouble</body>

<body package="xMath" selector="istep">istep
	^integrator istep</body>

<body package="xMath" selector="opBDF">opBDF
	^integrator opBDF</body>

<body package="xMath" selector="orderMax">orderMax
	^system orderMax</body>

<body package="xMath" selector="time">time
	^integrator t</body>

<body package="xMath" selector="tout">tout
	^tout</body>

<body package="xMath" selector="tstart">tstart
	^tstart</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIntegratorInterface</class-id> <category>run</category>

<body package="xMath" selector="checkForDiscontinuity">checkForDiscontinuity
	self subclassResponsibility</body>

<body package="xMath" selector="checkForOutputThrough:">checkForOutputThrough: t 
	self subclassResponsibility</body>

<body package="xMath" selector="correctorAbsoluteTolerance">correctorAbsoluteTolerance
	^system correctorAbsoluteTolerance</body>

<body package="xMath" selector="correctorRelativeTolerance">correctorRelativeTolerance
	^system correctorRelativeTolerance</body>

<body package="xMath" selector="incrementTime:">incrementTime: aDouble 
	system time: aDouble</body>

<body package="xMath" selector="integrationAbsoluteTolerance">integrationAbsoluteTolerance
	^system integrationAbsoluteTolerance</body>

<body package="xMath" selector="integrationRelativeTolerance">integrationRelativeTolerance
	^system integrationRelativeTolerance</body>

<body package="xMath" selector="interpolateAt:">interpolateAt: tArg 
	"Interpolate for system state at tArg and leave system in that state."

	| yout ydotout yddotout |
	yout := integrator yDeriv: 0 at: tArg.
	ydotout := integrator yDeriv: 1 at: tArg.
	yddotout := integrator yDeriv: 2 at: tArg.
	system time: tArg.
	system y: yout.
	system ydot: ydotout.
	system yddot: yddotout.
	system simUpdateAll</body>

<body package="xMath" selector="postFirstStep">postFirstStep
	system postFirstStep.
	integrator istep &gt; 0 ifTrue: ["Noise make checking at the start unreliable."
		self checkForDiscontinuity].
	self checkForOutputThrough: integrator t</body>

<body package="xMath" selector="postRun">postRun
	"system postRun"

	self subclassResponsibility</body>

<body package="xMath" selector="postStep">postStep
	system postStep.
	integrator istep &gt; 0 ifTrue: ["Noise make checking at the start unreliable."
		self checkForDiscontinuity].
	self checkForOutputThrough: integrator t</body>

<body package="xMath" selector="preRun">preRun
	"system preRun"

	self subclassResponsibility</body>

<body package="xMath" selector="reportStats">reportStats
	self subclassResponsibility</body>

<body package="xMath" selector="run">run
	self preRun.
	self initializeLocally.
	self initializeGlobally.
	(hout &gt; StMMachineAccuracy OfDoubleTimesFour and: [direction * tout &lt; (direction * (tend + (0.1d * direction * hout)))])
		ifTrue: [integrator run].
	self finalize.
	self reportStats.
	self postRun</body>

<body package="xMath" selector="suggestSmallerOrAcceptFirstStepSize:">suggestSmallerOrAcceptFirstStepSize: hnew 
	self subclassResponsibility</body>

<body package="xMath" selector="suggestSmallerOrAcceptStepSize:">suggestSmallerOrAcceptStepSize: hnew 
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMBasicIntegrator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	statistics := IdentityDictionary new.
	tpast := OrderedCollection new.
	opBDF := StMStableBackwardDifference new.
	opBDF timeNodes: tpast</body>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	"Get info from system and prepare for start of simulation."
	"Integrator asks system for info. Not system setting integrator."

	self t: system tstart.
	self direction: system direction.
	self orderMax: system orderMax</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	continue := true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMBasicIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="continue:">continue: boolean 
	continue := boolean</body>

<body package="xMath" selector="istep">istep
	^istep</body>

<body package="xMath" selector="iStep:">iStep: integer 
	istep := integer.
	opBDF iStep: integer</body>

<body package="xMath" selector="opBDF">opBDF
	^opBDF</body>

<body package="xMath" selector="order:">order: integer 
	order := integer.
	opBDF order: integer</body>

<body package="xMath" selector="orderMax:">orderMax: integer 
	integer == nil
		ifTrue: [orderMax := 5]
		ifFalse: [orderMax := integer asInteger]</body>

<body package="xMath" selector="t">t
	^t</body>

<body package="xMath" selector="t:">t: double 
	t := double.
	self time: double</body>

<body package="xMath" selector="time:">time: double 
	opBDF time: double</body>

<body package="xMath" selector="tnew:">tnew: double 
	tnew := double.
	self time: double</body>

<body package="xMath" selector="tprevious">tprevious
	^tpast at: 1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMBasicIntegrator</class-id> <category>run</category>

<body package="xMath" selector="calcOperatorMatrix">calcOperatorMatrix
	opBDF calcOperatorMatrix</body>

<body package="xMath" selector="incrementTime">incrementTime
	| istepNew |
	tpast addFirst: t.
	tpast size &gt; (orderMax + 1) ifTrue: [tpast removeLast].
	istepNew := istep + 1.
	self iStep: istepNew.
	self order: orderNew.
	h := hnew.
	self tnew: t + (direction * h).
	self calcOperatorMatrix.
	system incrementTime: tnew</body>

<body package="xMath" selector="incrementTry">incrementTry
	iTry := iTry + 1</body>

<body package="xMath" selector="postFirstStep">postFirstStep
	t := tnew.
	system postFirstStep</body>

<body package="xMath" selector="postRun">postRun
	"Do nothing."</body>

<body package="xMath" selector="postStep">postStep
	t := tnew.
	system postStep</body>

<body package="xMath" selector="preFirstStep">preFirstStep
	system preFirstStep</body>

<body package="xMath" selector="preRun">preRun
	"Do nothing."</body>

<body package="xMath" selector="preStep">preStep
	system preStep</body>

<body package="xMath" selector="reportStats">reportStats
	"Do nothing."</body>

<body package="xMath" selector="run">run
	self preRun.
	self initializeLocally.
	self initializeGlobally.
	self firstStep.
	self subsequentSteps.
	self finalize.
	self reportStats.
	self postRun</body>

<body package="xMath" selector="selectOrder">selectOrder
	"Increase order consecutively with step."

	iTry == 1 ifTrue: [orderNew := istep + 1 min: orderMax]</body>

<body package="xMath" selector="subsequentSteps">subsequentSteps
	[continue]
		whileTrue: [self nextStep]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMBasicDAEIntegrator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	extrapolator := StMExtrapolator new.
	extrapolator timeNodes: tpast.
	newtonRaphson := StMDAECorrector2 new.
	newtonRaphson system: self.
	ypast := OrderedCollection new.
	ydotpast := OrderedCollection new</body>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	"Get info from system and prepare for start of simulation."
	"Integrator asks system for info. Not system setting integrator."

	| size |
	super initializeGlobally.
	integRelTol := system integrationRelativeTolerance.
	integAbsTol := system integrationAbsoluteTolerance.
	corRelTol := system correctorRelativeTolerance.
	corAbsTol := system correctorAbsoluteTolerance.
	size := system neqn.
	y := StMFullColumn new: size.
	system fillY: y.
	ydot := StMFullColumn new: size.
	system fillYdot: ydot.
	aF := StMFullColumn new: size.
	pFpy := StMSparseMatrix new: size by: size.
	pFpydot := StMSparseMatrix new: size by: size</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMBasicDAEIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="iStep:">iStep: integer 
	super iStep: integer.
	extrapolator iStep: integer</body>

<body package="xMath" selector="iterMax">iterMax
	^system iterMax</body>

<body package="xMath" selector="order:">order: integer 
	super order: integer.
	extrapolator order: integer - 1</body>

<body package="xMath" selector="time:">time: double 
	super time: double.
	extrapolator time: double</body>

<body package="xMath" selector="y">y
	^y</body>

<body package="xMath" selector="y:">y: col 
	y := col</body>

<body package="xMath" selector="ydot">ydot
	^ydot</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMBasicDAEIntegrator</class-id> <category>run</category>

<body package="xMath" selector="calcG">calcG
	"It is ok to modify pFpydot since its values are not reused."

	system fillpFpy: pFpy zeroSelf.
	system fillpFpydot: pFpydot zeroSelf.
	alp := self correctorBDF pvdotpv.
	aG := pFpy plusSparseMatrix: (pFpydot magnifySelf: alp).
	^aG</body>

<body package="xMath" selector="calcOperatorMatrix">calcOperatorMatrix
	super calcOperatorMatrix.
	extrapolator calcOperatorMatrix</body>

<body package="xMath" selector="calcTruncError">calcTruncError
	"Calculate the leading term of truncation error in Taylor series."

	| const yndot yndotNorm hpower |
	const := 1.0d / (order + 1) factorial.
	yndot := self dyOrderPlusOnedt.
	yndotNorm := self integErrorNormFrom: yndot wrt: y.
	hpower := h raisedTo: order + 1.
	truncError := const * yndotNorm * hpower</body>

<body package="xMath" selector="changeTime">changeTime
	self order: orderNew.
	h := hnew.
	self tnew: (tpast at: 1)
			+ (direction * h).
	system changeTime: tnew.
	self calcOperatorMatrix</body>

<body package="xMath" selector="corErrorNormFrom:wrt:">corErrorNormFrom: error wrt: ref 
	^self
		rms: error
		wrt: ref
		relativeTol: corRelTol
		absoluteTol: corAbsTol</body>

<body package="xMath" selector="correct">correct
	[
	[system preDAECorrector.
	self correctValuesAtNextStep.
	system postDAECorrector]
		on: StMSingularMatrixError do: [:ex | ex pass]]
		on: MaximumIterationError
		do: 
			[:ex | 
			corOK := false.
			truncError := 888888.0d.
			ex return]</body>

<body package="xMath" selector="correctFirstStep">correctFirstStep
	| hout1000 ydotNorm hydot |
	[
	[system preDAECorrector.
	self correctValuesAtFirstStep.
	system postDAECorrector]
		on: StMSingularMatrixError
		do: 
			[:ex | 
			"Step size is probably too small, causing an ill 
			conditioned matrix."
			"Increase step size. Multiply by 4.0d to offset reduction in 
			selectFirstStepSize."
			corOK := false.
			truncError := 999999.0d.
			hout1000 := system hout / 1000.0d.
			ydotNorm := (self integErrorNormFrom: ydot wrt: y)
						max: 1.0d-15.
			hydot := 0.5d / ydotNorm.
			h := 4.0d * (hout1000 max: hydot).
			ex return]]
		on: MaximumIterationError
		do: 
			[:ex | 
			corOK := false.
			truncError := 888888.0d.
			ex return]</body>

<body package="xMath" selector="correctValuesAtFirstStep">correctValuesAtFirstStep
	newtonRaphson run</body>

<body package="xMath" selector="correctValuesAtNextStep">correctValuesAtNextStep
	newtonRaphson run</body>

<body package="xMath" selector="fillF">fillF
	system fillF: aF zeroSelf.
	^aF</body>

<body package="xMath" selector="firstStep">firstStep
	istep := 0.
	self preFirstStep.
	iTry := 1.
	orderNew := 1.
	self selectFirstStepSize.
	self incrementTime.
	self predictFirstStep.
	self correctFirstStep.
	self reportTrialStepStats.
	[self isRedoingFirstStep]
		whileTrue: 
			[self incrementTry.
			orderNew := 1.
			self selectFirstStepSize.
			self changeTime.
			self predictFirstStep.
			self correctFirstStep.
			self reportTrialStepStats].
	self postFirstStep.
	self reportStepStats</body>

<body package="xMath" selector="incrementTime">incrementTime
	super incrementTime.
	ypast addFirst: y.
	ydotpast addFirst: ydot.
	ypast size &gt; (orderMax + 1)
		ifTrue: 
			[ypast removeLast.
			ydotpast removeLast]</body>

<body package="xMath" selector="integErrorNormFrom:wrt:">integErrorNormFrom: error wrt: ref 
	^self
		rms: error
		wrt: ref
		relativeTol: integRelTol
		absoluteTol: integAbsTol</body>

<body package="xMath" selector="isConvergedFor:and1:">isConvergedFor: iterNo and1: dyNorms 
	| dyNormIterNo rho smallEnoughTol smallEnough |
	dyNormIterNo := dyNorms at: iterNo.
	smallEnoughTol := StMMachineAccuracy OfDoubleTimesFour / (corAbsTol at: 1).
	smallEnough := dyNormIterNo &lt; smallEnoughTol.
	^iterNo = 1
		ifTrue: [smallEnough]
		ifFalse: 
			[rho := dyNormIterNo / (dyNorms at: iterNo - 1).
			smallEnough or: [rho &lt; 1.0d and: [rho * dyNormIterNo / (1.0d - rho) &lt; 0.33d]]]</body>

<body package="xMath" selector="isConvergedFor:and:">isConvergedFor: iterNo and: dyNorms 
	| dyNormIterNo rho smallEnoughTol smallEnough |
	dyNormIterNo := dyNorms at: iterNo.
	smallEnoughTol := StMMachineAccuracy OfDoubleTimesFour / (corAbsTol at: 1).
	smallEnough := dyNormIterNo &lt; smallEnoughTol.
	^iterNo = 1 
		ifTrue: [smallEnough]
		ifFalse: 
			[rho := dyNormIterNo / (dyNorms at: iterNo - 1).
			smallEnough or: 
					[dyNormIterNo &lt; 1.0 
						and: [rho &lt; 1.0d and: [rho * dyNormIterNo / (1.0d - rho) &lt; 0.33d]]]]</body>

<body package="xMath" selector="isRedoingFirstStep">isRedoingFirstStep
	iTry &gt; 100 ifTrue: [StMTooManyTriesError raiseSignal].
	^(corOK not or: [truncError &gt; 1.0d])
		or: 
			["Look at the next step size."
			"Aim for first step size and second step size to be similar 
			in size."
			"Huge disparity causes poor accuracy for subsequent 
			steps."
			hnew := self selectBasicStepSize.
			hnew := system suggestSmallerOrAcceptFirstStepSize: hnew.
			hnew &gt; (4.0d * h) and: [hnew &lt; system hmax]]</body>

<body package="xMath" selector="isRedoingStep">isRedoingStep
	iTry &gt; 100 ifTrue: [StMTooManyTriesError raiseSignal].
	^corOK not or: [truncError &gt; 1.0d]</body>

<body package="xMath" selector="nextStep">nextStep
	self preStep.
	iTry := 1.
	self selectOrder.
	self selectStepSize.
	self incrementTime.
	self predict.
	self correct.
	self reportTrialStepStats.
	[self isRedoingStep]
		whileTrue: 
			[self incrementTry.
			self selectOrder.
			self selectStepSize.
			self changeTime.
			self predict.
			self correct.
			self reportTrialStepStats].
	self postStep.
	self reportStepStats</body>

<body package="xMath" selector="postDAECorrector">postDAECorrector
	corOK := true.
	self calcTruncError</body>

<body package="xMath" selector="postDAECorrectorIteration">postDAECorrectorIteration
	ydot := self yDeriv: 1.
	system y: y.
	system ydot: ydot.
	system postDAECorrectorIteration</body>

<body package="xMath" selector="postFirstStep">postFirstStep
	t := tnew.
	system postDAEFirstStep</body>

<body package="xMath" selector="postStep">postStep
	t := tnew.
	system postDAEStep</body>

<body package="xMath" selector="preDAECorrector">preDAECorrector
	corOK := nil.
	truncError := nil</body>

<body package="xMath" selector="preDAECorrectorIteration">preDAECorrectorIteration
	"It is ok to modify pFpydot since its values are not reused."

	system preDAECorrectorIteration.
	system fillF: aF zeroSelf.
	system fillpFpy: pFpy zeroSelf.
	system fillpFpydot: pFpydot zeroSelf.
	alp := self correctorBDF pvdotpv.
	aG := pFpy plusSparseMatrix: (pFpydot magnifySelf: alp)</body>

<body package="xMath" selector="predict">predict
	system preDAEPredictor.
	self predictValuesAtNextStep.
	system y: y.
	system ydot: ydot.
	system postDAEPredictor</body>

<body package="xMath" selector="predictFirstStep">predictFirstStep
	system preDAEPredictor.
	self predictValuesAtFirstStep.
	system y: y.
	system ydot: ydot.
	system postDAEPredictor</body>

<body package="xMath" selector="predictValuesAtFirstStep">predictValuesAtFirstStep
	y := (ypast at: 1)
				plusFullColumn: (ydotpast at: 1)
				times: direction * h.
	ydot := (ydotpast at: 1) copy</body>

<body package="xMath" selector="predictValuesAtNextStep">predictValuesAtNextStep
	"ydot := extrapolator valueWith: ydotpast."
	"Poor prediction. Extra iteration of the corrector is needed."

	y := extrapolator valueWith: ypast.
	ydot := self yDeriv: 1</body>

<body package="xMath" selector="preFirstStep">preFirstStep
	system preDAEFirstStep</body>

<body package="xMath" selector="preStep">preStep
	system preDAEStep</body>

<body package="xMath" selector="reportStepStats">reportStepStats
	system useDAEStepStats: statistics</body>

<body package="xMath" selector="reportTrialStepStats">reportTrialStepStats
	statistics at: #istep put: istep.
	statistics at: #t put: t.
	statistics at: #h put: direction * h.
	statistics at: #order put: order.
	statistics at: #truncError put: truncError.
	system useTrialStepStats: statistics</body>

<body package="xMath" selector="rms:wrt:relativeTol:absoluteTol:">rms: vector wrt: baseVector relativeTol: relativeTol absoluteTol: absoluteTol 
	"Answer a weighted rms norm."
	"Elements with relativeTol == nil are not included in norm."
	"For m significant digits set relToli := 1.0d-m."
	"Set absToli to value where vectori abs is insignificant."

	| n count sumOfSquares relToli weighti vectori vectoriOverWeighti |
	n := baseVector size.
	count := 0.
	sumOfSquares := 0.0d.
	1 to: n
		do: 
			[:i | 
			relToli := relativeTol at: i.
			relToli == nil
				ifFalse: 
					[count := count + 1.
					weighti := relToli * (baseVector at: i) abs + (absoluteTol at: i).
					vectori := vector at: i.
					vectoriOverWeighti := vectori / weighti.
					sumOfSquares := sumOfSquares + (vectoriOverWeighti * vectoriOverWeighti)]].
	^(sumOfSquares / count asDouble) sqrt</body>

<body package="xMath" selector="selectBasicStepSize">selectBasicStepSize
	"Shampine's book pp 337-8."
	"Brenan's book pp 128."
	"Using first term of Taylor series remainder."

	| conservativeFactor const yndot yndotNorm dum hdum |
	conservativeFactor := 0.5d.
	orderNew &lt; order
		ifTrue: 
			[const := 1.0d / order factorial.
			yndot := self yDeriv: order.
			yndotNorm := (self integErrorNormFrom: yndot wrt: y)
						max: 1.0d-15.
			dum := conservativeFactor / (const * yndotNorm).
			hdum := dum raisedTo: 1.0d / order]
		ifFalse: 
			[const := 1.0d / (order + 1) factorial.
			yndot := self dyOrderPlusOnedt.
			yndotNorm := (self integErrorNormFrom: yndot wrt: y)
						max: 1.0d-15.
			dum := conservativeFactor / (const * yndotNorm).
			hdum := dum raisedTo: 1.0d / (order + 1)].
	^hdum</body>

<body package="xMath" selector="selectFirstStepSize">selectFirstStepSize
	| hout1000 ydotNorm hydot |
	iTry == 1
		ifTrue: 
			[hout1000 := system hout / 1000.0d.
			ydotNorm := (self integErrorNormFrom: ydot wrt: y)
						max: 1.0d-15.
			hydot := 0.5d / ydotNorm.
			hnew := hout1000 min: hydot.
			hnew := hnew max: 1.0d-6]
		ifFalse: [corOK
				ifTrue: [hnew := self selectBasicStepSize]
				ifFalse: [hnew := 0.25d * h]].
	hnew := system suggestSmallerOrAcceptFirstStepSize: hnew</body>

<body package="xMath" selector="selectOrderNormal">selectOrderNormal
	"Brenan's book pp. 126-7"
	"Check last nterm of Taylor series plus first term of remainder."

	| errorTrunc nterm istart yndot yndotNorm hpower |
	errorTrunc := OrderedCollection new.
	nterm := 3.
	order &gt; nterm
		ifTrue: [istart := order - nterm + 1]
		ifFalse: [istart := 1].
	istart to: order
		do: 
			[:i | 
			yndot := self yDeriv: i.
			yndotNorm := self integErrorNormFrom: yndot wrt: y.
			hpower := h raisedTo: i.
			errorTrunc add: yndotNorm * hpower].
	yndot := self dyOrderPlusOnedt.
	yndotNorm := self integErrorNormFrom: yndot wrt: y.
	hpower := h raisedTo: order + 1.
	errorTrunc add: yndotNorm * hpower.
	orderNew := order.
	errorTrunc isIncreasing ifTrue: ["Transcript cr; show: errorTrunc printString."
		order &gt; 1 ifTrue: [orderNew := order - 1]].
	(errorTrunc isDecreasingIfExceptionsAreLessThan: 0.01d)
		ifTrue: [order &lt; orderMax ifTrue: [orderNew := order + 1]]</body>

<body package="xMath" selector="selectStepSize">selectStepSize
	corOK
		ifTrue: [self selectStepSizeNormal]
		ifFalse: [hnew := 0.25d * h].
	hnew := system suggestSmallerOrAcceptStepSize: hnew</body>

<body package="xMath" selector="selectStepSizeNormal">selectStepSizeNormal
	"Shampine's book pp 337-8."
	"Brenan's book pp 128."
	"Using first term of Taylor series remainder."

	| hdum twoH pt9H pt5H pt25H |
	hdum := self selectBasicStepSize.
	iTry == 1
		ifTrue: [hdum &gt;= h
				ifTrue: 
					[twoH := 2.0d * h.
					hdum &gt; twoH
						ifTrue: [hnew := twoH]
						ifFalse: [hnew := h]]
				ifFalse: 
					[pt9H := 0.9d * h.
					hdum &gt; pt9H
						ifTrue: [hnew := pt9H]
						ifFalse: 
							[pt5H := 0.5d * h.
							hdum &lt; pt5H
								ifTrue: [hnew := pt5H]
								ifFalse: [hnew := hdum]]]]
		ifFalse: [iTry == 2
				ifTrue: 
					[pt9H := 0.9d * h.
					hdum := 0.9d * hdum.
					hdum &gt; pt9H
						ifTrue: [hnew := pt9H]
						ifFalse: 
							[pt25H := 0.25d * h.
							hdum &lt; pt25H
								ifTrue: [hnew := pt25H]
								ifFalse: [hnew := hdum]]]
				ifFalse: [hnew := 0.25d * h]]</body>

<body package="xMath" selector="updateForDAECorrector">updateForDAECorrector
	ydot := self yDeriv: 1.
	system y: y.
	system ydot: ydot.
	system updateForDAECorrector</body>

<body package="xMath" selector="useDAECorrectorStats:">useDAECorrectorStats: stats 
	statistics at: #corIterNo put: (stats at: #iterNo)</body>

<body package="xMath" selector="useNewtonRaphsonStats:">useNewtonRaphsonStats: stats 
	statistics at: #corIterNo put: (stats at: #iterNo)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMNormalBasicDAEIntegrator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	opBDFhigher := StMStableBackwardDifference new.
	opBDFhigher timeNodes: tpast</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	"NormalBasicDAEIntegrator is not used for starting an integration."
	"Change to StartingBasicDAEIntegrator."

	super initializeLocally.
	opBDFhigher changeClassToThatOf: StMStableStartingBDF basicNew.
	opBDFhigher initializeLocally.
	self changeClassToThatOf: StMStartingBasicDAEIntegrator basicNew</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNormalBasicDAEIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="correctorBDF">correctorBDF
	^opBDF</body>

<body package="xMath" selector="iStep:">iStep: integer 
	super iStep: integer.
	opBDFhigher iStep: integer</body>

<body package="xMath" selector="order:">order: integer 
	super order: integer.
	opBDFhigher order: integer + 1</body>

<body package="xMath" selector="time:">time: double 
	super time: double.
	opBDFhigher time: double</body>

<body package="xMath" selector="yDeriv:">yDeriv: integer 
	^opBDF
		derivative: integer
		present: y
		past: ypast</body>

<body package="xMath" selector="yDeriv:at:">yDeriv: integer at: time 
	^opBDF
		derivative: integer
		at: time
		present: y
		past: ypast</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNormalBasicDAEIntegrator</class-id> <category>run</category>

<body package="xMath" selector="calcOperatorMatrix">calcOperatorMatrix
	super calcOperatorMatrix.
	opBDFhigher calcOperatorMatrix</body>

<body package="xMath" selector="dyOrderPlusOnedt">dyOrderPlusOnedt
	^opBDFhigher
		derivative: order + 1
		present: y
		past: ypast</body>

<body package="xMath" selector="selectOrder">selectOrder
	self selectOrderNormal</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStartingBasicDAEIntegrator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	startingBDF := StMStableStartingBDF new.
	startingBDF timeNodes: tpast</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	super initializeLocally.
	startingBDF initializeLocally</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStartingBasicDAEIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="correctorBDF">correctorBDF
	^startingBDF</body>

<body package="xMath" selector="iStep:">iStep: integer 
	super iStep: integer.
	startingBDF iStep: integer.
	istep &gt; orderMax
		ifTrue: 
			[startingBDF changeClassToThatOf: StMStableBackwardDifference basicNew.
			self changeClassToThatOf: StMNormalBasicDAEIntegrator basicNew]</body>

<body package="xMath" selector="order:">order: integer 
	super order: integer.
	startingBDF order: integer + 1</body>

<body package="xMath" selector="time:">time: double 
	super time: double.
	startingBDF time: double</body>

<body package="xMath" selector="yDeriv:">yDeriv: integer 
	^startingBDF
		derivative: integer
		present: y
		past: ypast
		presentDerivative: ydot
		pastDerivative: ydotpast</body>

<body package="xMath" selector="yDeriv:at:">yDeriv: integer at: time 
	^startingBDF
		derivative: integer
		at: time
		present: y
		past: ypast
		presentDerivative: ydot
		pastDerivative: ydotpast</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStartingBasicDAEIntegrator</class-id> <category>run</category>

<body package="xMath" selector="calcOperatorMatrix">calcOperatorMatrix
	super calcOperatorMatrix.
	startingBDF calcOperatorMatrix</body>

<body package="xMath" selector="dyOrderPlusOnedt">dyOrderPlusOnedt
	^startingBDF
		derivative: order + 1
		present: y
		past: ypast
		presentDerivative: ydot
		pastDerivative: ydotpast</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDAECorrector2</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	statistics := IdentityDictionary new</body>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	iterMax := system iterMax.
	x := system y.
	matrixSolver := self matrixSolverClass new</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDAECorrector2</class-id> <category>solving</category>

<body package="xMath" selector="askSystemToUpdate">askSystemToUpdate
	system updateForDAECorrector</body>

<body package="xMath" selector="calcdxNorm">calcdxNorm
	"Subclasses can modify calculation of dxNorm."

	dxNorm := system corErrorNormFrom: dx wrt: x.
	system logString: #'MbD: \Convergence = %1.' withArgument: dxNorm printString</body>

<body package="xMath" selector="fillPyPx">fillPyPx
	pypx := system calcG</body>

<body package="xMath" selector="fillY">fillY
	y := system fillF</body>

<body package="xMath" selector="handleSingularMatrix">handleSingularMatrix
	(matrixSolver isMemberOf: StMGESpMatParPvMarkoFast3) 
		ifTrue: 
			[matrixSolver := StMGESpMatParPvPrecise3 new.
			self solveEquations]
		ifFalse: 
			[(matrixSolver isMemberOf: StMGESpMatParPvPrecise3) 
				ifTrue: [StMSingularMatrixError raiseSignal]
				ifFalse: [self halt: 'Check this.']]</body>

<body package="xMath" selector="isConverged">isConverged
	^system isConvergedFor: iterNo and: dxNorms</body>

<body package="xMath" selector="iterate">iterate
	"
	Do not skip matrix solution even when yNorm is very small. 
	This avoids unexpected behaviors when convergence is still 
	possible. 
	
	Do not skip redundant constraint removal even when yNorm is 
	zero. 
	"

	iterNo := 0.
	self fillY.
	self calcyNorm.
	yNorms add: yNorm.
	
	[self incrementIterNo.
	self fillPyPx.
	self solveEquations.
	self calcDXNormImproveRootCalcYNorm.
	self isConverged] whileFalse</body>

<body package="xMath" selector="logSingularMatrixMessage">logSingularMatrixMessage
	system logString: #'MbD: \Singular matrix encountered.'</body>

<body package="xMath" selector="passRootToSystem">passRootToSystem
	system y: x</body>

<body package="xMath" selector="postRun">postRun
	system postDAECorrector</body>

<body package="xMath" selector="preRun">preRun
	system preDAECorrector</body>

<body package="xMath" selector="reportStats">reportStats
	statistics at: #iterNo put: iterNo.
	system useDAECorrectorStats: statistics</body>

<body package="xMath" selector="solveEquations">solveEquations
	| debug |
	debug := false.
	debug ifTrue: [self outputSpreadsheet].
	[self basicSolveEquations] on: StMSingularMatrixError
		do: [:ex | self handleSingularMatrix]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDAECorrector2</class-id> <category>accessing</category>

<body package="xMath" selector="matrixSolverClass">matrixSolverClass
	"	^OldFasterSpMatGEParPv2"

	"	^StMGESpMatParPvPrecise3"

	^StMGESpMatParPvMarkoFast3</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDiagonalMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="at:and:">at: i and: j 
	^i == j
		ifTrue: [self at: i]
		ifFalse: [self elementClass zero]</body>

<body package="xMath" selector="at:and:put:">at: i and: j put: anObject 
	^i == j
		ifTrue: [self at: i put: anObject]
		ifFalse: [self error: 'Not yet implemented.']</body>

<body package="xMath" selector="at:putDiagonalMatrix:">at: i1 putDiagonalMatrix: aDiagonalMatrix 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aDiagonalMatrix nrow do: [:ii | self at: iOffset + ii put: (aDiagonalMatrix at: ii)]</body>

<body package="xMath" selector="ncol">ncol
	^self nrow</body>

<body package="xMath" selector="nrow">nrow
	"Answer the number of indexable fields in the receiver. This value is the 
	same as the largest legal subscript. Primitive is specified here to override 
	SequenceableCollection size."

	&lt;primitive: 62&gt;
	^self basicSize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDiagonalMatrix</class-id> <category>basic ops</category>

<body package="xMath" selector="times:">times: aNumber 
	| nrow answer |
	nrow := self nrow.
	answer := self class new: nrow.
	1 to: nrow do: [:i | answer at: i put: (self at: i)
				* aNumber].
	^answer</body>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	"a*b = a(i,j)b(j) sum j."

	| nrow answer |
	nrow := self nrow.
	answer := aFullColumn class new: nrow.
	1 to: nrow do: [:i | answer at: i put: (self at: i)
				* (aFullColumn at: i)].
	^answer</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: aFullMatrix 
	"a*b = a(i,i)b(i,j) no sum."

	| nrow answer |
	nrow := self nrow.
	answer := aFullMatrix class new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((aFullMatrix at: i)
				times: (self at: i))].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDiagonalMatrix</class-id> <category>converting</category>

<body package="xMath" selector="asFullMatrix">asFullMatrix
	| n answer |
	n := self nrow.
	answer := (StMFullMatrix new: n by: n) zeroSelf.
	1 to: n
		do: 
			[:i | 
			answer 
				at: i
				and: i
				put: (self at: i)].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMUnits class</class-id> <category>class initialization</category>

<body package="xMath" selector="initialize">initialize
	"StMPhysicalUnits initialize."

	Meters := IdentityDictionary new.
	Kilograms := IdentityDictionary new.
	Seconds := IdentityDictionary new.
	Newtons := IdentityDictionary new.
	self initializeLengthUnits.
	self initializeMassUnits.
	self initializeTimeUnits.
	self initializeForceUnits</body>

<body package="xMath" selector="initializeForceUnits">initializeForceUnits
	Newtons at: #DYNE put: 1.0d-5.
	Newtons at: #KILOGRAMFORCE put: 9.81d.
	Newtons at: #KILONEWTON put: 1000.0d.
	Newtons at: #KILOPOUNDFORCE put: 4448.0d.
	Newtons at: #NEWTON put: 1.0d.
	Newtons at: #OUNCEFORCE put: 0.278d.
	Newtons at: #POUNDFORCE put: 4.448d.
	Newtons at: #POUNDAL put: 0.1383d</body>

<body package="xMath" selector="initializeLengthUnits">initializeLengthUnits
	Meters at: #CENTIMETER put: 0.01d.
	Meters at: #FOOT put: 0.3048d.
	Meters at: #KILOMETER put: 1000.0d.
	Meters at: #INCH put: 0.0254d.
	Meters at: #METER put: 1.0d.
	Meters at: #MILLIMETER put: 0.001d.
	Meters at: #MILE put: 1609.0d</body>

<body package="xMath" selector="initializeMassUnits">initializeMassUnits
	Kilograms at: #GRAM put: 0.001d.
	Kilograms at: #KILOGRAM put: 1.0d.
	Kilograms at: #KILOPOUNDMASS put: 453.6d.
	Kilograms at: #OUNCEMASS put: 0.02835d.
	Kilograms at: #POUNDMASS put: 0.4536d.
	Kilograms at: #SLUG put: 14.59d</body>

<body package="xMath" selector="initializeTimeUnits">initializeTimeUnits
	Seconds at: #HOUR put: 3600.0d.
	Seconds at: #MILLISECOND put: 0.001d.
	Seconds at: #MINUTE put: 60.0d.
	Seconds at: #SECOND put: 1.0d</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMUnits class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>

<body package="xMath" selector="time:mass:length:angle:">time: unitTime mass: unitMass length: unitLength angle: unitAngle 
	^super basicNew
		time: unitTime
		mass: unitMass
		length: unitLength
		angle: unitAngle</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMUnits class</class-id> <category>accessing</category>

<body package="xMath" selector="Kilograms">Kilograms
	^Kilograms</body>

<body package="xMath" selector="Meters">Meters
	^Meters</body>

<body package="xMath" selector="Newtons">Newtons
	^Newtons</body>

<body package="xMath" selector="Seconds">Seconds
	^Seconds</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMUnits</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	"Default units are second, kilogram, meter, radians."

	self
		time: 1.0d
		mass: 1.0d
		length: 1.0d
		angle: 1.0d</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMUnits</class-id> <category>accessing</category>

<body package="xMath" selector="acceleration">acceleration
	^acceleration</body>

<body package="xMath" selector="aJ">aJ
	^aJ</body>

<body package="xMath" selector="alpha">alpha
	^alpha</body>

<body package="xMath" selector="angle">angle
	^angle</body>

<body package="xMath" selector="force">force
	^force</body>

<body package="xMath" selector="length">length
	^length</body>

<body package="xMath" selector="mass">mass
	^mass</body>

<body package="xMath" selector="omega">omega
	^omega</body>

<body package="xMath" selector="time">time
	^time</body>

<body package="xMath" selector="time:mass:length:angle:">time: unitTime mass: unitMass length: unitLength angle: unitAngle 
	time := unitTime.
	mass := unitMass.
	length := unitLength.
	angle := unitAngle.
	self calc</body>

<body package="xMath" selector="torque">torque
	^torque</body>

<body package="xMath" selector="velocity">velocity
	^velocity</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMUnits</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	"Calculate derived units."

	aJ := mass * length * length.
	velocity := length / time.
	omega := angle / time.
	acceleration := velocity / time.
	alpha := omega / time.
	force := mass * acceleration.
	torque := force * length</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMScalarNewtonRaphson2</class-id> <category>initialize-release</category>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	x := system x</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMScalarNewtonRaphson2</class-id> <category>solving</category>

<body package="xMath" selector="calcdxNorm">calcdxNorm
	"Subclasses can modify calculation of dxNorm."

	dxNorm := dx abs</body>

<body package="xMath" selector="calcyNorm">calcyNorm
	"Subclasses can modify calculation of yNorm."

	yNorm := 0.5 * y * y</body>

<body package="xMath" selector="dxEqualdxTimeslam">dxEqualdxTimeslam
	dx := dx * lam.
	super dxEqualdxTimeslam</body>

<body package="xMath" selector="fillPyPx">fillPyPx
	pypx := system pypx</body>

<body package="xMath" selector="fillY">fillY
	y := system y</body>

<body package="xMath" selector="solveEquations">solveEquations
	dx := 0.0d - y / pypx</body>

<body package="xMath" selector="xEqualxoldPlusdx">xEqualxoldPlusdx
	x := xold + dx</body>

<body package="xMath" selector="xEqualxoldPlusdxTimeslam">xEqualxoldPlusdxTimeslam
	x := xold + (dx * lam)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseVector class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:">new: aInteger 
	^(super new: aInteger)
		fullsize: aInteger</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>accessing</category>

<body package="xMath" selector="at2:">at2: key 
	"Behaves like IdentityDictionary&gt;at: but specialized for numbers."

	| length index continue value |
	length := self basicSize.
	index := key \\ length + 1.
	continue := true.
	
	[| probe |
	probe := self basicAt: index.
	probe == nil
		ifTrue: 
			[value := nil.
			continue := false]
		ifFalse: [probe == key
				ifTrue: 
					[value := valueArray at: index.
					continue := false]
				ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]].
	continue] whileTrue.
	^value</body>

<body package="xMath" selector="at:">at: key 
	"Behaves like IdentityDictionary&gt;at: but specialized for numbers."

	| length index |
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil
				ifTrue: [^nil]
				ifFalse: [probe == key
						ifTrue: [^valueArray at: index]
						ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>

<body package="xMath" selector="at:put:">at: key put: aNumber 
	"Behaves like IdentityDictionary&gt;at:put: but specialized for numbers."

	| length index |
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil
				ifTrue: 
					[tally := tally + 1.
					self basicAt: index put: key.
					valueArray at: index put: aNumber.
					length - tally &lt;= (length // 4) ifTrue: [self grow].
					^aNumber]
				ifFalse: [probe == key
						ifTrue: 
							[valueArray at: index put: aNumber.
							^aNumber]
						ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>

<body package="xMath" selector="atIndex:">atIndex: index 
	^valueArray at: index</body>

<body package="xMath" selector="fullsize:">fullsize: aInteger 
	fullsize := aInteger</body>

<body package="xMath" selector="ncol">ncol
	self subclassResponsibility</body>

<body package="xMath" selector="nrow">nrow
	self subclassResponsibility</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^fullsize</body>

<body package="xMath" selector="tally">tally
	^tally</body>

<body package="xMath" selector="validIndicesWithoutKey:">validIndicesWithoutKey: discardKey 
	| indices |
	indices := OrderedCollection new: self size.
	1 to: self basicSize
		do: 
			[:index | 
			| key |
			key := self basicAt: index.
			key == nil ifFalse: [key == discardKey ifFalse: [indices add: index]]].
	^indices</body>

<body package="xMath" selector="valueArray">valueArray
	^valueArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>testing</category>

<body package="xMath" selector="=">= otherCollection 
	"Answer whether the two sparse vectors are equal even in structure."

	| basicSize |
	self species == otherCollection species ifFalse: [^false].
	self tally = otherCollection tally ifFalse: [^false].
	self numberOfElements = otherCollection numberOfElements ifFalse: [^false].
	(basicSize := self basicSize) = otherCollection basicSize ifFalse: [^false].
	1 to: basicSize do: [:index | (self at: index)
			= (otherCollection at: index) ifFalse: [^false]].
	self valueArray = otherCollection valueArray ifFalse: [^false].
	^true</body>

<body package="xMath" selector="isSequenceable">isSequenceable
	"Answers true."

	^true</body>

<body package="xMath" selector="isZero">isZero
	| value |
	1 to: self basicSize
		do: 
			[:index | 
			value := valueArray at: index.
			(value == nil or: [value isZero])
				ifFalse: [^false]].
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>norms</category>

<body package="xMath" selector="length">length
	"Euclidean norm."
	"Square root of the sum of squares."

	^self sumOfSquares sqrt</body>

<body package="xMath" selector="maxElement">maxElement
	"abs is not efficient."

	| answer |
	answer := 0.0d.
	1 to: self basicSize
		do: 
			[:index | 
			| num |
			num := valueArray at: index.
			num == nil
				ifFalse: 
					[num &lt; 0.0d ifTrue: [num := 0.0d - num].
					answer &lt; num ifTrue: [answer := num]]].
	^answer</body>

<body package="xMath" selector="minAndMaxValues">minAndMaxValues
	| min max num |
	min := 1.0d300.
	max := min negated.
	1 to: self basicSize
		do: 
			[:index | 
			num := valueArray at: index.
			num == nil
				ifFalse: 
					[min &lt; num ifFalse: [min := num].
					max &gt; num ifFalse: [max := num]]].
	^Array with: min with: max</body>

<body package="xMath" selector="normL:">normL: number 
	^(self sumOfElementsRaisedTo: number)
		raisedTo: number reciprocal</body>

<body package="xMath" selector="rootMeanSquare">rootMeanSquare
	"(sumOfSquares / numberOfElements) sqrt"

	^(self sumOfSquares / self numberOfElements) sqrt</body>

<body package="xMath" selector="sumOfAbsElements">sumOfAbsElements
	| sum |
	sum := 0.
	1 to: self basicSize do: 
		[:index | 
		| num |
		(num := valueArray at: index) == nil ifFalse: [sum := num &gt; 0.0d
						ifTrue: [sum + num]
						ifFalse: [sum - num]]].
	^sum</body>

<body package="xMath" selector="sumOfElements">sumOfElements
	| sum |
	sum := 0.
	1 to: self basicSize do: 
		[:index | 
		| num |
		(num := valueArray at: index) == nil ifFalse: [sum := num + sum]].
	^sum</body>

<body package="xMath" selector="sumOfElementsRaisedTo:">sumOfElementsRaisedTo: number 
	"For each element abs it, raised it to the power of number."
	"Then sum them all."

	| sum |
	sum := 0.
	1 to: self basicSize do: 
		[:index | 
		| num |
		(num := valueArray at: index) == nil
			ifFalse: 
				[num &lt; 0.0d ifTrue: [num := 0.0d - num].
				sum := sum + (num raisedTo: number)]].
	^sum</body>

<body package="xMath" selector="sumOfSquares">sumOfSquares
	"When sum is integer 0, num * num + sum is more efficient than sum + num * num."

	| sum |
	sum := 0.
	1 to: self basicSize do: 
		[:index | 
		| num |
		(num := valueArray at: index) == nil ifFalse: [sum := num * num + sum]].
	^sum</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>basic ops</category>

<body package="xMath" selector="conditioned">conditioned
	"Answer a fresh sparse vector of significant elements."

	| tol |
	tol := self maxElement * StMMachineAccuracy OfDouble.
	^self conditionedWithTol: tol</body>

<body package="xMath" selector="conditionedWithTol:">conditionedWithTol: tol 
	"Answer a fresh sparse vector of significant elements."

	| answer |
	answer := self class new.
	self keysAndValuesDo: [:key :value | value abs &gt;= tol ifTrue: [answer at: key put: value]].
	^answer</body>

<body package="xMath" selector="dot:">dot: aVector 
	"Inner dot product."

	| answer |
	answer := 0.0d.
	1 to: self basicSize
		do: 
			[:index | 
			| key |
			key := self basicAt: index.
			key == nil ifFalse: [answer := (valueArray at: index) * (aVector at: key) + answer]].
	^answer</body>

<body package="xMath" selector="negated">negated
	^self times: -1.0d</body>

<body package="xMath" selector="times:conditionedWithTol:">times: double conditionedWithTol: tol 
	"Answer a fresh sparse vector of significant elements."

	| answer newValue |
	answer := self class new.
	answer fullsize: self fullsize.
	self keysAndValuesDo: 
			[:key :value | 
			newValue := value * double.
			newValue abs &gt;= tol ifTrue: [answer at: key put: newValue]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>basic ops *</category>

<body package="xMath" selector="*">* aNumber 
	| answer |
	answer := self copy.
	^answer magnifySelf: aNumber</body>

<body package="xMath" selector="times:">times: aNumber 
	| answer |
	answer := self copy.
	^answer magnifySelf: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>basic ops +</category>

<body package="xMath" selector="plusSparseVector:">plusSparseVector: aSparseVector 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector copy.
			self keysAndValuesDo: [:i :value | answer at: i plusNumber: value]]
		ifFalse: 
			[answer := self copy.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i plusNumber: value]].
	^answer</body>

<body package="xMath" selector="plusSparseVector:times:">plusSparseVector: aSparseVector times: beta 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector times: beta.
			self keysAndValuesDo: [:i :value | answer at: i plusNumber: value]]
		ifFalse: 
			[answer := self copy.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i plusNumber: value * beta]].
	^answer</body>

<body package="xMath" selector="times:plusSparseVector:">times: alpha plusSparseVector: aSparseVector 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector copy.
			self keysAndValuesDo: [:i :value | answer at: i plusNumber: value * alpha]]
		ifFalse: 
			[answer := self times: alpha.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i plusNumber: value]].
	^answer</body>

<body package="xMath" selector="times:plusSparseVector:times:">times: alpha plusSparseVector: aSparseVector times: beta 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector times: beta.
			self keysAndValuesDo: [:i :value | answer at: i plusNumber: value * alpha]]
		ifFalse: 
			[answer := self times: alpha.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i plusNumber: value * beta]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>basic ops -</category>

<body package="xMath" selector="minusSparseVector:">minusSparseVector: aSparseVector 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector copy.
			self keysAndValuesDo: [:i :value | answer at: i minusNumber: value]]
		ifFalse: 
			[answer := self copy.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i minusNumber: value]].
	^answer</body>

<body package="xMath" selector="minusSparseVector:times:">minusSparseVector: aSparseVector times: beta 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector times: beta.
			self keysAndValuesDo: [:i :value | answer at: i minusNumber: value]]
		ifFalse: 
			[answer := self copy.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i minusNumber: value * beta]].
	^answer</body>

<body package="xMath" selector="times:minusSparseVector:">times: alpha minusSparseVector: aSparseVector 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector copy.
			self keysAndValuesDo: [:i :value | answer at: i minusNumber: value * alpha]]
		ifFalse: 
			[answer := self times: alpha.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i minusNumber: value]].
	^answer</body>

<body package="xMath" selector="times:minusSparseVector:times:">times: alpha minusSparseVector: aSparseVector times: beta 
	| answer |
	self tally &lt; aSparseVector tally
		ifTrue: 
			[answer := aSparseVector times: beta.
			self keysAndValuesDo: [:i :value | answer at: i minusNumber: value * alpha]]
		ifFalse: 
			[answer := self times: alpha.
			aSparseVector keysAndValuesDo: [:i :value | answer at: i minusNumber: value * beta]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>ops on self</category>

<body package="xMath" selector="at:putFullVector:">at: i putFullVector: aFullVector 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii put: (aFullVector at: ii)]</body>

<body package="xMath" selector="at:putFullVector:times:">at: i putFullVector: aFullVector times: number 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii put: (aFullVector at: ii)
				* number]</body>

<body package="xMath" selector="conditionSelf">conditionSelf
	"self become new sparse vector with significant elements only."

	self become: self conditioned</body>

<body package="xMath" selector="conditionSelfWithTol:">conditionSelfWithTol: tol 
	"self become new sparse vector with significant elements only."

	| newSelf |
	newSelf := self conditionedWithTol: tol.
	self become: newSelf</body>

<body package="xMath" selector="magnifySelf:">magnifySelf: double 
	double = 1 ifTrue: [^self].
	1 to: self basicSize do: [:index | (self basicAt: index)
			== nil ifFalse: [valueArray at: index put: (valueArray at: index)
					* double]]</body>

<body package="xMath" selector="zeroSelf">zeroSelf
	"Make non zero elements zero. Do not remove them."

	1 to: self basicSize do: [:index | (self basicAt: index) == nil ifFalse: [valueArray at: index put: 0.0d]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>ops on self *</category>

<body package="xMath" selector="at:times:">at: key times: aNumber 
	"Efficient method for row at: key put: ((row at: key) * aNumber)"

	| length index |
	aNumber = 1 ifTrue: [^aNumber].
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil ifFalse: [probe == key
					ifTrue: 
						[valueArray at: index put: (valueArray at: index)
								* aNumber.
						^aNumber]
					ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>ops on self +</category>

<body package="xMath" selector="at:plusFullVector:">at: i plusFullVector: aFullVector 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii plusNumber: (aFullVector at: ii)]</body>

<body package="xMath" selector="at:plusFullVector:times:">at: i plusFullVector: aFullVector times: aNumber 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii plusNumber: (aFullVector at: ii)
				* aNumber]</body>

<body package="xMath" selector="at:plusNumber:">at: key plusNumber: aNumber 
	"Efficient method for row at: key put: ((row at: key) + aNumber)"

	| length index answer |
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil
				ifTrue: 
					[tally := tally + 1.
					self basicAt: index put: key.
					valueArray at: index put: aNumber.
					length - tally &lt;= (length // 4) ifTrue: [self grow].
					^aNumber]
				ifFalse: [probe == key
						ifTrue: 
							[answer := (valueArray at: index)
										+ aNumber.
							valueArray at: index put: answer.
							^aNumber]
						ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>

<body package="xMath" selector="at:plusSparseVector:">at: i1 plusSparseVector: aSparseVector 
	| ioffset |
	ioffset := i1 - 1.
	aSparseVector keysAndValuesDo: [:ii :value | self at: ioffset + ii plusNumber: value]</body>

<body package="xMath" selector="equalSelfPlusSparseVector:">equalSelfPlusSparseVector: aSparseVector 
	aSparseVector keysAndValuesDo: [:i :value | self at: i plusNumber: value]</body>

<body package="xMath" selector="equalSelfPlusSparseVector:times:">equalSelfPlusSparseVector: aSparseVector times: aNumber 
	aSparseVector keysAndValuesDo: [:i :value | self at: i plusNumber: value * aNumber]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>ops on self -</category>

<body package="xMath" selector="at:minusFullVector:">at: i minusFullVector: aFullVector 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii minusNumber: (aFullVector at: ii)]</body>

<body package="xMath" selector="at:minusFullVector:times:">at: i minusFullVector: aFullVector times: aNumber 
	| iOffset |
	iOffset := i - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii minusNumber: (aFullVector at: ii)
				* aNumber]</body>

<body package="xMath" selector="at:minusNumber:">at: key minusNumber: aNumber 
	"Efficient method for row at: key put: ((row at: key) + aNumber)"

	| length index answer |
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil
				ifTrue: 
					[tally := tally + 1.
					self basicAt: index put: key.
					valueArray at: index put: 0.0d - aNumber.
					length - tally &lt;= (length // 4) ifTrue: [self grow].
					^aNumber]
				ifFalse: [probe == key
						ifTrue: 
							[answer := (valueArray at: index)
										- aNumber.
							valueArray at: index put: answer.
							^aNumber]
						ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>

<body package="xMath" selector="at:minusSparseVector:">at: i1 minusSparseVector: aSparseVector 
	| ioffset |
	ioffset := i1 - 1.
	aSparseVector keysAndValuesDo: [:ii :value | self at: ioffset + ii minusNumber: value]</body>

<body package="xMath" selector="equalSelfMinusSparseVector:">equalSelfMinusSparseVector: aSparseVector 
	aSparseVector keysAndValuesDo: [:i :value | self at: i minusNumber: value]</body>

<body package="xMath" selector="equalSelfMinusSparseVector:times:">equalSelfMinusSparseVector: aSparseVector times: aNumber 
	aSparseVector keysAndValuesDo: [:i :value | self at: i minusNumber: value * aNumber]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>private</category>

<body package="xMath" selector="findKeyOrNil:">findKeyOrNil: key 
	"Look for the key in the receiver. If it is found, answer 
	the index of the association containting the key, otherwise 
	answer the index of the first unused slot."
	"key is anInteger."

	| index length |
	length := self basicSize.
	index := key \\ length + 1.
	[true]
		whileTrue: 
			[| probe |
			probe := self basicAt: index.
			probe == nil
				ifTrue: [^index]
				ifFalse: [probe == key
						ifTrue: [^index]
						ifFalse: [(index := index + 1) &gt; length ifTrue: [index := 1]]]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>printing</category>

<body package="xMath" selector="outputOnFile:">outputOnFile: aString 
	| writeStream aij aijString |
	writeStream := aString asFilename writeStream.
	1 to: self nrow
		do: 
			[:i | 
			aij := self at: i.
			aij == nil ifTrue: [aij := 0.0d].
			aijString := aij printString.
			aijString last == $d
				ifTrue: [aijString replaceAll: $d with: Character space]
				ifFalse: [aijString replaceAll: $d with: $e].
			writeStream nextPutAll: aijString.
			writeStream cr].
	writeStream flush; close</body>

<body package="xMath" selector="printOn:">printOn: aStream 
	"Append to the argument aStream a sequence of characters that identifies the receiver."

	| tooMany |
	tooMany := aStream position + self maxPrint.
	aStream print: self class.
	aStream space.
	aStream print: tally / self basicSize.
	aStream nextPutAll: ' ('.
	self associationsDo: 
			[:element | 
			aStream position &gt; tooMany 
				ifTrue: 
					[aStream nextPutAll: '...etc...)'.
					^self].
			element value isZero ifFalse: [element printOn: aStream].
			aStream space].
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>adding</category>

<body package="xMath" selector="grow">grow
	| oldfullsize |
	oldfullsize := fullsize.
	super grow.
	fullsize := oldfullsize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseVector</class-id> <category>removing</category>

<body package="xMath" selector="removeKey:">removeKey: key 
	"Remove key from the receiver. If key is not in the receiver, 
	do nothing and return nil. Otherwise, answer the value 
	associated with key."

	| index value |
	index := self findKeyOrNil: key.
	^(self basicAt: index)
		== nil
		ifTrue: [nil]
		ifFalse: 
			[value := valueArray at: index.
			self removeAndCleanUpAtIndex: index.
			value]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>basic ops *</category>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	| answer key |
	answer := 0.0d.
	1 to: self basicSize
		do: 
			[:index | 
			key := self basicAt: index.
			key == nil ifFalse: [answer := answer + ((valueArray at: index)
								* (aFullColumn at: key))]].
	^answer</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: aFullMatrix 
	"Similar to inner dot product."

	| aFullRow answer i |
	aFullRow := aFullMatrix at: 1.
	answer := aFullRow class new: aFullRow size withAll: 0.0d.
	1 to: self basicSize
		do: 
			[:index | 
			i := self basicAt: index.
			i == nil ifFalse: [answer equalSelfPlusFullRow: (aFullMatrix at: i)
					times: (valueArray at: index)]].
	^answer</body>

<body package="xMath" selector="timesSparseMatrix:">timesSparseMatrix: aSparseMatrix 
	"Similar to inner dot product."

	| aSparseRow answer i |
	aSparseRow := aSparseMatrix at: 1.
	answer := aSparseRow class new: aSparseRow ncol.
	1 to: self basicSize
		do: 
			[:index | 
			i := self basicAt: index.
			i == nil ifFalse: [answer equalSelfPlusSparseRow: (aSparseMatrix at: i)
					times: (valueArray at: index)]].
	^answer</body>

<body package="xMath" selector="timesTransposeSparseMatrix:">timesTransposeSparseMatrix: aSparseMatrix 
	"a*bT = a(1,j)b(k,j)"

	| ncol answer ak |
	ncol := aSparseMatrix nrow.
	answer := StMSparseRow new: ncol.
	1 to: ncol
		do: 
			[:k | 
			ak := (aSparseMatrix at: k)
						dot: self.
			ak isZero ifFalse: [answer at: k put: ak]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>basic ops +</category>

<body package="xMath" selector="plusSparseRow:">plusSparseRow: aSparseRow 
	^super plusSparseVector: aSparseRow</body>

<body package="xMath" selector="plusSparseRow:times:">plusSparseRow: aSparseRow times: beta 
	^super plusSparseVector: aSparseRow times: beta</body>

<body package="xMath" selector="times:plusSparseRow:">times: alpha plusSparseRow: aSparseRow 
	^super times: alpha plusSparseVector: aSparseRow</body>

<body package="xMath" selector="times:plusSparseRow:times:">times: alpha plusSparseRow: aSparseRow times: beta 
	^super
		times: alpha
		plusSparseVector: aSparseRow
		times: beta</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>basic ops -</category>

<body package="xMath" selector="minusSparseRow:">minusSparseRow: aSparseRow 
	^super minusSparseVector: aSparseRow</body>

<body package="xMath" selector="minusSparseRow:times:">minusSparseRow: aSparseRow times: beta 
	^super minusSparseVector: aSparseRow times: beta</body>

<body package="xMath" selector="times:minusSparseRow:">times: alpha minusSparseRow: aSparseRow 
	^super times: alpha minusSparseVector: aSparseRow</body>

<body package="xMath" selector="times:minusSparseRow:times:">times: alpha minusSparseRow: aSparseRow times: beta 
	^super
		times: alpha
		minusSparseVector: aSparseRow
		times: beta</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>ops on self</category>

<body package="xMath" selector="at:putFullRow:">at: i1 putFullRow: aFullRow 
	super at: i1 putFullVector: aFullRow</body>

<body package="xMath" selector="at:putFullRow:times:">at: i1 putFullRow: aFullRow times: number 
	super
		at: i1
		putFullVector: aFullRow
		times: number</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>ops on self +</category>

<body package="xMath" selector="at:plusFullRow:">at: i plusFullRow: aFullRow 
	^super at: i plusFullVector: aFullRow</body>

<body package="xMath" selector="at:plusFullRow:times:">at: i plusFullRow: aFullRow times: aNumber 
	^super
		at: i
		plusFullVector: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:plusSparseRow:">at: i1 plusSparseRow: aSparseRow 
	super at: i1 plusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfPlusSparseRow:">equalSelfPlusSparseRow: aSparseRow 
	super equalSelfPlusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfPlusSparseRow:times:">equalSelfPlusSparseRow: aSparseRow times: aNumber 
	super equalSelfPlusSparseVector: aSparseRow times: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>ops on self -</category>

<body package="xMath" selector="at:minusFullRow:">at: i minusFullRow: aFullRow 
	super at: i minusFullVector: aFullRow</body>

<body package="xMath" selector="at:minusFullRow:times:">at: i minusFullRow: aFullRow times: aNumber 
	^super
		at: i
		minusFullVector: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:minusSparseRow:">at: i1 minusSparseRow: aSparseRow 
	super at: i1 minusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfMinusSparseRow:">equalSelfMinusSparseRow: aSparseRow 
	super equalSelfMinusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfMinusSparseRow:times:">equalSelfMinusSparseRow: aSparseRow times: aNumber 
	super equalSelfMinusSparseVector: aSparseRow times: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>accessing</category>

<body package="xMath" selector="ncol">ncol
	"Answer the number of elements in the full vector or matrix."

	^fullsize</body>

<body package="xMath" selector="nrow">nrow
	^1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>converting</category>

<body package="xMath" selector="asFullRow">asFullRow
	| answer key |
	answer := StMFullRow new: self ncol.
	answer zeroSelf.
	1 to: self basicSize do: [:index | (key := self basicAt: index) == nil ifFalse: [answer at: key put: (valueArray at: index)]].
	^answer</body>

<body package="xMath" selector="asSparseRow">asSparseRow
	^self</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseRow</class-id> <category>basic ops</category>

<body package="xMath" selector="transpose">transpose
	"Return a row with the same elements."
	"This method is much faster than the obvious way."

	^self copy changeClassToThatOf: (StMSparseColumn new: 0)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSymbolic class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>ops</category>

<body package="xMath" selector="*">* arg 
	| func |
	func := self conditionArgument: arg.
	^StMProduct with: self copy times: func copy</body>

<body package="xMath" selector="+">+ arg 
	| func |
	func := self conditionArgument: arg.
	^StMSum with: self copy plus: func copy</body>

<body package="xMath" selector="-">- arg 
	| func |
	func := self conditionArgument: arg.
	^StMSum with: self copy plus: func negated</body>

<body package="xMath" selector="/">/ arg 
	| func |
	func := self conditionArgument: arg.
	^StMProduct with: self copy times: func reciprocal</body>

<body package="xMath" selector="abs">abs
	^StMAbs with: self copy</body>

<body package="xMath" selector="arcTan">arcTan
	^StMArcTan with: self copy</body>

<body package="xMath" selector="conditionArgument:">conditionArgument: arg 
	| answer |
	answer := arg isReal
				ifTrue: [StMConstant with: arg]
				ifFalse: [arg].
	^answer</body>

<body package="xMath" selector="cos">cos
	^StMCos with: self copy</body>

<body package="xMath" selector="differenceFromDouble:">differenceFromDouble: aDouble 
	^self negated + aDouble</body>

<body package="xMath" selector="exp">exp
	^StMExp with: self copy</body>

<body package="xMath" selector="lg">lg
	^StMLg with: self copy</body>

<body package="xMath" selector="ln">ln
	^StMLn with: self copy</body>

<body package="xMath" selector="minus:">minus: arg 
	| func |
	func := self conditionArgument: arg.
	^StMSum with: self copy plus: func negated</body>

<body package="xMath" selector="negated">negated
	^StMNegative with: self copy</body>

<body package="xMath" selector="plus:">plus: arg 
	| func |
	func := self conditionArgument: arg.
	^StMSum with: self copy plus: func copy</body>

<body package="xMath" selector="productFromDouble:">productFromDouble: aDouble 
	^self * aDouble</body>

<body package="xMath" selector="quotientFromDouble:">quotientFromDouble: aDouble 
	^self reciprocal * aDouble</body>

<body package="xMath" selector="raisedTo:">raisedTo: arg 
	| exponent |
	exponent := self conditionArgument: arg.
	^StMPower with: self copy raisedTo: exponent copy</body>

<body package="xMath" selector="reciprocal">reciprocal
	^StMPower with: self copy raisedTo: -1</body>

<body package="xMath" selector="sin">sin
	^StMSin with: self copy</body>

<body package="xMath" selector="sqrt">sqrt
	^StMSqrt with: self copy</body>

<body package="xMath" selector="sumFromDouble:">sumFromDouble: aDouble 
	^self + aDouble</body>

<body package="xMath" selector="tan">tan
	^StMTan with: self copy</body>

<body package="xMath" selector="times:">times: arg 
	| func |
	func := self conditionArgument: arg.
	^StMProduct with: self copy times: func copy</body>

<body package="xMath" selector="timesFunction:">timesFunction: aFunction 
	^self * aFunction</body>

<body package="xMath" selector="timesProduct:">timesProduct: aProduct 
	| answer |
	answer := aProduct copy.
	answer terms addFirst: self copy.
	^answer</body>

<body package="xMath" selector="timesSum:">timesSum: aSum 
	| product |
	product := StMProduct with: self.
	^product timesSum: aSum</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	self subclassResponsibility</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	self subclassResponsibility</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	self subclassResponsibility</body>

<body package="xMath" selector="simplified">simplified
	| answer |
	answer := self expandUntil: Set new.
	^answer simplifyUntil: Set new</body>

<body package="xMath" selector="value">value
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	self subclassResponsibility</body>

<body package="xMath" selector="doesNotUnderstand:">doesNotUnderstand: aMessage 
	^self argsPerform: aMessage selector withArguments: aMessage arguments</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>changing</category>

<body package="xMath" selector="asFunctionOf:">asFunctionOf: xarg 
	^StMExpressionX with: xarg expression: self</body>

<body package="xMath" selector="asFunctionOf:and:">asFunctionOf: xarg and: yarg 
	^StMExpressionXY
		with: xarg
		and: yarg
		expression: self</body>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>testing</category>

<body package="xMath" selector="isConstant">isConstant
	^false</body>

<body package="xMath" selector="isOne">isOne
	^false</body>

<body package="xMath" selector="isProduct">isProduct
	^false</body>

<body package="xMath" selector="isSum">isSum
	^false</body>

<body package="xMath" selector="isSymbolic">isSymbolic
	^true</body>

<body package="xMath" selector="isUserFunction">isUserFunction
	^false</body>

<body package="xMath" selector="isVariable">isVariable
	^false</body>

<body package="xMath" selector="isZero">isZero
	^false</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>CAD</category>

<body package="xMath" selector="cadString">cadString
	"Answer a math expression for the StCAD interface."

	| aStream |
	aStream := WriteStream on: (String new: 16).
	self cadStringOn: aStream.
	^aStream contents</body>

<body package="xMath" selector="cadStringOn:">cadStringOn: aStream 
	self printOn: aStream</body>

<body package="xMath" selector="funcText">funcText
	"Answer a math expression in text."

	| aStream |
	aStream := WriteStream on: (String new: 16).
	self cadStringOn: aStream.
	^aStream contents</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	"Do nothing"

	</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSymbolic</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunction class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change order from 
	'funcText' 'units' 
	'funcText' 'myUnit' 'units'"

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := BasicUserFunction basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 3.
			new at: 1 put: (oldObj at: 1).
			new at: 2 put: 1.0d.
			new at: 3 put: (oldObj at: 2).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunction</class-id> <category>testing</category>

<body package="xMath" selector="isUserFunction">isUserFunction
	^true</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunctionText class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: aText 
	^(super new)
		funcText: aText;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunctionText</class-id> <category>accessing</category>

<body package="xMath" selector="funcText">funcText
	^funcText</body>

<body package="xMath" selector="funcText:">funcText: aText 
	funcText := aText</body>
</methods>

<methods>
<class-id>StCAD.StMath.UserFunctionText</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	funcText := funcText copy</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunctionSet class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>
</methods>


<methods>
<class-id>StCAD.StMath.UserFunctionSet</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	functions := Set new</body>
</methods>


<methods>
<class-id>StCAD.StMath.BasicUserFunction class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:myUnit:units:">with: string myUnit: argUnit units: argUnits 
	^(super new)
		funcText: string
		myUnit: argUnit
		units: argUnits; yourself</body>

<body package="xMath" selector="with:units:">with: string units: argUnits 
	^(super new) funcText: string units: argUnits; yourself</body>
</methods>


<methods>
<class-id>StCAD.StMath.BasicUserFunction</class-id> <category>accessing</category>

<body package="xMath" selector="funcText">funcText
	^funcText</body>

<body package="xMath" selector="funcText:">funcText: string 
	funcText := string</body>

<body package="xMath" selector="funcText:myUnit:units:">funcText: string myUnit: argUnit units: argUnits 
	funcText := string.
	myUnit := argUnit.
	units := argUnits</body>

<body package="xMath" selector="funcText:units:">funcText: string units: argUnits 
	funcText := string.
	units := argUnits</body>

<body package="xMath" selector="myUnit">myUnit
	^myUnit</body>

<body package="xMath" selector="units">units
	^units</body>

<body package="xMath" selector="units:">units: argUnits 
	units := argUnits</body>
</methods>

<methods>
<class-id>StCAD.StMath.BasicUserFunction</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	funcText := funcText copy.
	units := units copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.BasicUserFunction</class-id> <category>ops on self</category>

<body package="xMath" selector="magnifySelf:">magnifySelf: aDouble 
	| aStream |
	aStream := (String new: funcText size + 100) writeStream.
	aStream
		nextPutAll: aDouble printString;
		nextPut: $*;
		nextPut: $(;
		nextPutAll: funcText;
		nextPut: $).
	funcText := aStream contents asText</body>
</methods>

<methods>
<class-id>StCAD.StMath.BasicUserFunction</class-id> <category>testing</category>

<body package="xMath" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aUserFunctionText |
	aUserFunctionText := UserFunctionText new.
	aUserFunctionText funcText: funcText copy.
	^aUserFunctionText</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMVariable class</class-id> <category>instance creation</category>

<body package="xMath" selector="name:">name: symbol 
	^super new name: symbol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Remove the instance variable 'value dependents x name'."
	"Remove the instance variable 'name value'."

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 2.
			new at: 1 put: (oldObj at: 4).
			new at: 2 put: (oldObj at: 1).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>evaluating</category>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	"Do nothing."
</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	^self == variable
		ifTrue: [StMConstant with: 1]
		ifFalse: [StMConstant with: 0]</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	"Do nothing."
</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPut: $'.
	aStream print: name.
	aStream nextPut: $'.
	aStream nextPut: $(.
	aStream print: value.
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>accessing</category>

<body package="xMath" selector="name">name
	^name</body>

<body package="xMath" selector="name:">name: symbol 
	name := symbol asSymbol</body>

<body package="xMath" selector="setValue:">setValue: arg 
	value := arg</body>

<body package="xMath" selector="value">value
	^value</body>

<body package="xMath" selector="value:">value: arg 
	value := arg isReal
				ifTrue: [arg]
				ifFalse: [self error: 'Argument must be a constant.']</body>

<body package="xMath" selector="withUnits:">withUnits: argUnits 
	"Do nothing."
</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	^self == var1
		ifTrue: [var2]
		ifFalse: [self]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>copying</category>

<body package="xMath" selector="copy">copy
	"A Variable is unique."
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^self == anObject</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMVariable</class-id> <category>testing</category>

<body package="xMath" selector="isVariable">isVariable
	^true</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDependentVariable class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Remove the instance variable 'value dependents x name'."
	"Remove the instance variable 'name value x'."

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 3.
			new at: 1 put: (oldObj at: 4).
			new at: 2 put: (oldObj at: 1).
			new at: 3 put: (oldObj at: 3).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDependentVariable</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| dfdx dxdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x differentiateWRT: variable.
	^dfdx times: dxdvar</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMDifferentiatedVariable with: self wrts: (OrderedCollection with: x copy)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDependentVariable</class-id> <category>accessing</category>

<body package="xMath" selector="aIndependentVariable">aIndependentVariable
	^x aIndependentVariable</body>

<body package="xMath" selector="x:">x: arg 
	x := self conditionArgument: arg</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDependentVariable</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream nextPutAll: name.
	aStream nextPut: $(.
	aStream print: x.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:wrts:">with: var wrts: derivs 
	^super new x: var wrts: derivs</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Remove the instance variable 'value dependents x name wrts'."
	"Remove the instance variable 'name value x wrts'."

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 4.
			new at: 1 put: (oldObj at: 4).
			new at: 2 put: (oldObj at: 1).
			new at: 3 put: (oldObj at: 3).
			new at: 4 put: (oldObj at: 5).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	wrts := OrderedCollection new</body>

<body package="xMath" selector="x:wrts:">x: var wrts: derivs 
	x := self conditionArgument: var.
	wrts := derivs collect: [:deriv | self conditionArgument: deriv]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream nextPutAll: 'diff('.
	aStream print: x.
	wrts do: 
			[:wrt | 
			aStream nextPut: $,.
			aStream print: wrt].
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| answer |
	answer := self copy.
	answer wrtsAdd: variable copy.
	^answer</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	| xcopy answer |
	xcopy := x copy.
	answer := self class new.
	answer x: xcopy.
	wrts do: [:wrt | answer wrtsAdd: wrt].
	answer wrtsAdd: xcopy.
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>accessing</category>

<body package="xMath" selector="wrtsAdd:">wrtsAdd: variable 
	wrts add: variable</body>

<body package="xMath" selector="x:">x: arg 
	| xold |
	xold := x.
	super x: arg.
	wrts := wrts collect: [:wrt | wrt substitute: xold with: x]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx wrts2 |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			wrts2 := wrts collect: [:wrt | wrt substitute: var1 with: var2].
			self class with: xx wrts: wrts2]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>copying</category>

<body package="xMath" selector="copy">copy
	^self shallowCopy postCopy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedVariable</class-id> <category>As yet unclassified</category>

<body package="xMath" selector="postCopy">postCopy
	x := x copy.
	wrts := wrts collect: [:a | a copy]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunction class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^super new initialize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Remove the instance variable 'value' from StMSymbolic."
	"Remove the instance variable 'dependents' from StMFunction."

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: oldObj size - 2.
			new
				replaceFrom: 1
				to: new size
				with: oldObj
				startingAt: 3.
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	self subclassResponsibility</body>

<body package="xMath" selector="functionTemplate">functionTemplate
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunction</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	"Do nothing."
</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction</class-id> <category>accessing</category>

<body package="xMath" selector="arguments:">arguments: array 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction</class-id> <category>printing</category>

<body package="xMath" selector="outputOn:interval:">outputOn: filename interval: interval 
	| writeStream |
	Transcript cr; show: 'Tabulated data is in ' , filename.
	writeStream := filename asFilename writeStream.
	writeStream nextPut: $x; nextPut: $,; nextPutAll: 'func'; cr.
	interval
		do: 
			[:x | 
			| fvalue |
			writeStream print: x asFloat; nextPut: $,.
			self x: x.
			fvalue := self value.
			fvalue isSequenceable
				ifTrue: [fvalue do: [:fvaluei | writeStream print: fvaluei asFloat; nextPut: $,]]
				ifFalse: [writeStream print: fvalue asFloat].
			writeStream cr].
	writeStream flush; close</body>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	self subclassResponsibility</body>

<body package="xMath" selector="printOn:">printOn: aStream 
	self printFuntionNameOn: aStream.
	aStream nextPut: $(.
	self print_cArgumentOn: aStream.
	aStream nextPut: $)</body>

<body package="xMath" selector="print_cArgumentOn:">print_cArgumentOn: aStream
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^self class == anObject class</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction</class-id> <category>MbD</category>

<body package="xMath" selector="value:">value: xx 
	self x: xx.
	^self value</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunction_cArg class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: arg1 
	| instance |
	instance := self new.
	instance terms add: (instance conditionArgument: arg1).
	^instance</body>

<body package="xMath" selector="with:with:">with: arg1 with: arg2 
	| instance |
	instance := self new.
	instance terms add: (instance conditionArgument: arg1).
	instance terms add: (instance conditionArgument: arg2).
	^instance</body>

<body package="xMath" selector="with:with:with:">with: arg1 with: arg2 with: arg3 
	| instance |
	instance := self new.
	instance terms add: (instance conditionArgument: arg1).
	instance terms add: (instance conditionArgument: arg2).
	instance terms add: (instance conditionArgument: arg3).
	^instance</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	terms do: [:term | term perform: selector withArguments: anArray]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>accessing</category>

<body package="xMath" selector="addTerm:">addTerm: term 
	terms add: term.
	^term</body>

<body package="xMath" selector="addTerms:">addTerms: collection 
	terms addAll: collection.
	^collection</body>

<body package="xMath" selector="terms">terms
	^terms</body>

<body package="xMath" selector="terms:">terms: collection 
	terms := collection</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>printing</category>

<body package="xMath" selector="printOn1:">printOn1: aStream 
	aStream print: self class.
	aStream nextPutAll: '('.
	terms isNil ifFalse: [terms do: [:term | term printOn: aStream]
			separatedBy: [aStream space]].
	aStream nextPut: $)</body>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPutAll: '('.
	terms isNil ifFalse: [terms do: [:term | term printOn: aStream]
			separatedBy: [aStream space]].
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	terms := OrderedCollection new</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with1:">substitute: var1 with1: var2 
	terms := terms collect: [:term | term == var1
					ifTrue: [var2]
					ifFalse: [term substitute: var1 with: var2]]</body>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	^self class new terms: (terms collect: [:term | term substitute: var1 with: var2])</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	terms := terms
				collect: 
					[:term | 
					| newTerm |
					newTerm := term copy.
					newTerm]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunction_cArg</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [terms = anObject terms]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFFT class</class-id> <category>examples</category>

<body package="xMath" selector="example1">example1
	"self halt. self example1."

	"0000 0001 0010 0011 0100 0101 0110 0111 1000 1001 1010 1011 1100 1101 1110 1111"

	"0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15"

	"0 8 4 12 2 10 6 14 1 9 5 13 3 11 7 15"

	| fft |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d)).
	fft doBitReversedOrder</body>

<body package="xMath" selector="example2">example2
	"self halt. self example2."

	| fft |
	fft := self new.
	fft 
		xs: (StMArray newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	fft 
		ys: (StMArray newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	fft transform.
	fft inverse</body>

<body package="xMath" selector="example3">example3
	"self halt. self example3."

	| fft |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	fft ys: (StMArray 
				newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	fft transform.
	fft inverse</body>

<body package="xMath" selector="example4">example4
	"self halt. self example4."

	"This is a real and even function. The transform is real and even."

	"Even means h(k) = h(N-k) using zero index."

	| fft |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	fft transform.
	fft inverse</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFFT</class-id> <category>accessing</category>

<body package="xMath" selector="cyclicSeries">cyclicSeries
	| n answer data |
	n := xs size.
	answer := StMArray new: n + 1.
	1 to: n
		do: 
			[:i | 
			data := StCAD.StGeo.GEOFourierTransformData new.
			data aFx: (xs at: i).
			data aFy: (ys at: i).
			answer at: i put: data].
	data := StCAD.StGeo.GEOFourierTransformData new.
	data aFx: (xs at: 1).
	data aFy: (ys at: 1).
	answer at: n + 1 put: data.
	^answer</body>

<body package="xMath" selector="series">series
	| n answer |
	n := xs size.
	answer := StMArray new: n.
	1 to: n
		do: 
			[:i | 
			| data |
			data := StCAD.StGeo.GEOFourierTransformData new.
			data aFx: (xs at: i).
			data aFy: (ys at: i).
			answer at: i put: data].
	^answer</body>

<body package="xMath" selector="size">size
	^xs size</body>

<body package="xMath" selector="xs">xs
	^xs</body>

<body package="xMath" selector="xs:">xs: array 
	| n |
	n := array size.
	
	[n := n / 2.
	n isInteger] whileTrue.
	n &gt; 1 ifTrue: [Dialog warn: 'Array size must be power of 2.'].
	xs := array</body>

<body package="xMath" selector="xs:ys:">xs: xarray ys: yarray 
	| n nn xxs yys |
	xarray isNil 
		ifTrue: 
			[yarray isNil 
				ifTrue: 
					[Dialog warn: 'There is no data'.
					self halt]
				ifFalse: 
					[xs := yarray copy atAllPut: 0.0d.
					ys := yarray]]
		ifFalse: 
			[xs := xarray.
			yarray isNil 
				ifTrue: [ys := xarray copy atAllPut: 0.0d]
				ifFalse: [ys := yarray]].
	xs size ~= ys size 
		ifTrue: 
			[Dialog warn: 'Real and imaginary arrays are not the same size.'.
			self halt].
	n := xs size.
	nn := 2 raisedTo: (n log: 2) rounded asInteger.
	xxs := (StMArray zero: nn).
	yys := (StMArray zero: nn).
	1 to: (n min: nn)
		do: 
			[:i | 
			xxs at: i put: (xs at: i).
			yys at: i put: (ys at: i)].
	xs := xxs.
	ys := yys</body>

<body package="xMath" selector="ys:">ys: array 
	| n |
	n := array size.
	
	[n := n / 2.
	n isInteger] whileTrue.
	n &gt; 1 ifTrue: [Dialog warn: 'Array size must be power of 2.'].
	ys := array</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFFT</class-id> <category>calc</category>

<body package="xMath" selector="doBitReversedOrder">doBitReversedOrder
	| n j |
	n := xs size.
	j := 1.
	1 to: n
		do: 
			[:i | 
			| m |
			i &lt; j
				ifTrue: 
					[| temp |
					temp := xs at: j.
					xs at: j put: (xs at: i).
					xs at: i put: temp.
					temp := ys at: j.
					ys at: j put: (ys at: i).
					ys at: i put: temp].
			m := n / 2.
			[m &gt;= 2 and: [j &gt; m]]
				whileTrue: 
					[j := j - m.
					m := m / 2].
			j := j + m]</body>

<body package="xMath" selector="doDanielsonLanczosWithSign:">doDanielsonLanczosWithSign: sign 
	"Ref: Numerical Recipe in Fortran"

	| n mmax |
	n := xs size.
	mmax := 1.
	[n &gt; mmax] whileTrue: 
			[| istep theta wpr wpi wr wi |
			istep := 2 * mmax.
			theta := sign * Double pi / mmax.	"same as 2*pi/istep"
			wpr := -2.0d * (0.5d * theta) sin squared.
			wpi := theta sin.
			wr := 1.0d.
			wi := 0.0d.
			1 to: mmax
				do: 
					[:m | 
					| wtemp |
					m to: n
						by: istep
						do: 
							[:i | 
							| j tempr tempi |
							j := i + mmax.
							tempr := wr * (xs at: j) - (wi * (ys at: j)).
							tempi := wr * (ys at: j) + (wi * (xs at: j)).
							xs at: j put: (xs at: i) - tempr.
							ys at: j put: (ys at: i) - tempi.
							xs at: i put: (xs at: i) + tempr.
							ys at: i put: (ys at: i) + tempi].
					wtemp := wr.
					wr := wr * wpr - (wi * wpi) + wr.
					wi := wi * wpr + (wtemp * wpi) + wi].
			mmax := istep]</body>

<body package="xMath" selector="FFTsign:times:">FFTsign: sign times: double 
	self doBitReversedOrder.
	self doDanielsonLanczosWithSign: sign sign.
	xs magnifySelf: double.
	ys magnifySelf: double</body>

<body package="xMath" selector="inverse">inverse
	self FFTsign: -1 times: 1.0d / xs size</body>

<body package="xMath" selector="transform">transform
	self FFTsign: 1 times: 1</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionX class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: arg 
	^super new x: arg</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX class</class-id> <category>accessing</category>

<body package="xMath" selector="functionTemplate">functionTemplate
	^self functionSymbol , '(x)'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>accessing</category>

<body package="xMath" selector="arguments:">arguments: array 
	array size == 1 ifFalse: [ArgumentNumberError raise].
	self x: (array at: 1)</body>

<body package="xMath" selector="setx:">setx: arg 
	x := arg</body>

<body package="xMath" selector="valueAt:">valueAt: double 
	| oldVal answer oldExpressionVal factor expression |
	self assert: [double isReal].
	x isVariable 
		ifTrue: 
			[oldVal := x value.
			x setValue: double.
			answer := self value.
			x setValue: oldVal.
			^answer]
		ifFalse: 
			[(x isMemberOf: StCAD.StGeo.GEOTime) 
				ifTrue: 
					[x x isNil 
						ifTrue: 
							[oldExpressionVal := x expression.
							x expression: double.
							answer := self value.
							x expression: oldExpressionVal.
							^answer]
						ifFalse: 
							["Must account for nondimensional factor."

							"expression = factor * time"

							oldVal := x x value.
							expression := x expression.
							expression isProduct 
								ifTrue: [factor := expression terms detect: [:term | term isConstant]]
								ifFalse: [factor := 1.0d].
							x x setValue: double / factor.
							answer := self value.
							x x setValue: oldVal.
							^answer]]
				ifFalse: [self halt]]</body>

<body package="xMath" selector="x">x
	^x</body>

<body package="xMath" selector="x:">x: arg 
	x := self conditionArgument: arg</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	Processor yield.
	x perform: selector withArguments: anArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>printing</category>

<body package="xMath" selector="print_cArgumentOn:">print_cArgumentOn: aStream 
	aStream print: x</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| dfdx dxdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x differentiateWRT: variable.
	^dfdx times: dxdvar</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	self subclassResponsibility</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| xx copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x expandUntil: set.
			copy := self class with: xx.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| dfdx dxdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x partialDifferentiateWRT: variable.
	^dfdx times: dxdvar</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x simplifyUntil: set.
			copy := self class with: xx.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			self class with: xx]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	x := x copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [x = anObject x]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionX</class-id> <category>CAD</category>

<body package="xMath" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPutAll: self class functionSymbol.
	aStream nextPut: $(.
	x cadStringOn: aStream.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExp class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'exp'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExp</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMExp with: x copy</body>

<body package="xMath" selector="value">value
	^x value exp</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExp</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'exp'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionXcParameter</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			self class with: xx]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXcParameter</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	x := x copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXcParameter</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	Processor yield.
	x perform: selector withArguments: anArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXcParameter</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [x = anObject x]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArcTan class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'arctan'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArcTan</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^((x copy raisedTo: 2)
		plus: 1) reciprocal</body>

<body package="xMath" selector="value">value
	^x value arcTan</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTan class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'tan'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTan</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMPower with: (StMCos with: x copy)
		raisedTo: (StMConstant with: -2)</body>

<body package="xMath" selector="value">value
	^x value tan</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMTan</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'tan'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLg class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'lg'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLg</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMProduct with: (StMPower with: x copy raisedTo: (StMConstant with: -1))
		times: (StMConstant with: 1.0d exp log)</body>

<body package="xMath" selector="value">value
	^x value log</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLg</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'lg'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMNegative</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMConstant with: -1</body>

<body package="xMath" selector="value">value
	^x value negated</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNegative</class-id> <category>CAD</category>

<body package="xMath" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPut: $(.
	aStream nextPut: $-.
	x cadStringOn: aStream.
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNegative</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: '-'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPolynomial class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:coeffs:">with: var coeffs: funcs 
	^super new x: var coeffs: funcs</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:coeffs:">x: arg coeffs: funcs 
	x := self conditionArgument: arg.
	coeffs := funcs collect: [:func | self conditionArgument: func]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>accessing</category>

<body package="xMath" selector="coeffs">coeffs
	^coeffs</body>

<body package="xMath" selector="coeffs:">coeffs: collection 
	coeffs := collection collect: [:coeff | self conditionArgument: coeff]</body>

<body package="xMath" selector="integrationConstant:">integrationConstant: double 
	| coeff0 |
	coeff0 := coeffs at: 1.
	coeffs at: 1 put: (StMConstant with: coeff0 value + double)</body>

<body package="xMath" selector="order">order
	^coeffs size - 1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>evaluating</category>

<body package="xMath" selector="derivative:at:">derivative: n at: xx 
	| newCoeffSize xpower answer |
	newCoeffSize := coeffs size - n.
	answer := 0.0d.
	newCoeffSize &gt; 0
		ifTrue: 
			[xpower := 1.0d.
			1 to: newCoeffSize
				do: 
					[:index | 
					| diffCoeff indexpn |
					diffCoeff := 1.
					indexpn := index + n.
					1 to: n do: [:ideriv | diffCoeff := diffCoeff * (indexpn - ideriv)].
					answer := answer + (diffCoeff asDouble * xpower * (coeffs at: indexpn) value).
					xpower := xpower * xx]].
	^answer</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| dfuncdx dxdvar dcoeffsdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfuncdx := self differentiateWRTx.
	dxdvar := x differentiateWRT: variable.
	dcoeffsdvar := StMPolynomial with: x copy coeffs: (coeffs collect: [:coeff | coeff differentiateWRT: variable]).
	^(dfuncdx times: dxdvar)
		plus: dcoeffsdvar</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	| n newCoeffs |
	n := coeffs size.
	n &lt; 2 ifTrue: [^StMConstant with: 0].
	n == 2 ifTrue: [^coeffs at: 2].
	newCoeffs := Array new: n - 1.
	2 to: n do: [:i | newCoeffs at: i - 1 put: ((coeffs at: i)
				times: i - 1)].
	^StMPolynomial with: x copy coeffs: newCoeffs</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	^(set includes: self)
		ifTrue: [self]
		ifFalse: [self asExpression expandUntil: set]</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	| newCoeffs newCoeff |
	self assert: [x = variable].
	newCoeffs := OrderedCollection new.
	newCoeffs add: (StMConstant with: 0.0).
	1 to: coeffs size
		do: 
			[:i | 
			newCoeff := (coeffs at: i) value / i.
			newCoeffs add: (StMConstant with: newCoeff)].
	^StMPolynomial with: variable coeffs: newCoeffs</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| dfuncdx dxdvar dcoeffsdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfuncdx := self differentiateWRTx.
	dxdvar := x partialDifferentiateWRT: variable.
	dcoeffsdvar := self class with: x copy coeffs: (coeffs collect: [:coeff | coeff partialDifferentiateWRT: variable]).
	^(dfuncdx times: dxdvar)
		plus: dcoeffsdvar</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx copy newCoeffs |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x simplifyUntil: set.
			newCoeffs := (coeffs collect: [:coeff | coeff simplifyUntil: set]) asOrderedCollection.
			[newCoeffs last isZero]
				whileTrue: [newCoeffs removeLast].
			copy := self class with: xx coeffs: newCoeffs.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="value">value
	| xvalue xpower answer |
	xvalue := x value.
	xpower := 1.0d.
	answer := 0.0d.
	1 to: coeffs size
		do: 
			[:i | 
			answer := answer + ((coeffs at: i) value * xpower).
			xpower := xpower * xvalue].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>testing</category>

<body package="xMath" selector="isZero">isZero
	coeffs do: [:coeff | coeff isZero ifFalse: [^false]].
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>changing</category>

<body package="xMath" selector="asExpression">asExpression
	| answer terms |
	answer := StMSum new.
	terms := answer terms.
	1 to: coeffs size
		do: 
			[:i | 
			| coeff term |
			coeff := coeffs at: i.
			i &gt; 2
				ifTrue: [term := coeff * (x raisedTo: i - 1)]
				ifFalse: [i = 2
						ifTrue: [term := coeff * x]
						ifFalse: [term := coeff]].
			terms add: term].
	^answer</body>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx newCoeffs |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			newCoeffs := coeffs collect: [:coeff | coeff substitute: var1 with: var2].
			self class with: xx coeffs: newCoeffs]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	super argsPerform: selector withArguments: anArray.
	coeffs do: [:coeff | coeff perform: selector withArguments: anArray]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	coeffs := coeffs collect: [:coeff | coeff copy]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>printing</category>

<body package="xMath" selector="printOn1:">printOn1: aStream 
	| coeffSize |
	coeffSize := coeffs size.
	coeffSize &gt; 1 ifTrue: [aStream nextPut: $(].
	1 to: coeffSize
		do: 
			[:i | 
			i &gt; 1 ifTrue: [aStream nextPutAll: ' + '].
			aStream print: (coeffs at: i).
			i &gt; 1
				ifTrue: 
					[aStream nextPut: $*.
					aStream print: x].
			i &gt; 2
				ifTrue: 
					[aStream nextPut: $^.
					aStream nextPutAll: (i - 1) asString]].
	coeffSize &gt; 1 ifTrue: [aStream nextPut: $)]</body>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPutAll: '('.
	aStream print: x.
	aStream space.
	coeffs isNil ifFalse: [coeffs do: [:coeff | coeff printOn: aStream]
			separatedBy: [aStream space]].
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [coeffs = anObject coeffs]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLn class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'ln'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLn</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMPower with: x copy raisedTo: (StMConstant with: -1)</body>

<body package="xMath" selector="value">value
	^x value ln</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLn</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'ln'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionFromData</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| dfdx dxdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x differentiateWRT: variable.
	^dfdx times: dxdvar</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| xx copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x expandUntil: set.
			copy := self shallowCopy.
			copy x: xx.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| dfuncdx dxdvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfuncdx := self differentiateWRTx.
	dxdvar := x partialDifferentiateWRT: variable.
	^dfuncdx times: dxdvar</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x simplifyUntil: set.
			copy := self shallowCopy.
			copy x: xx.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionFromData</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [xs = anObject xs and: [ys = anObject ys]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionFromData</class-id> <category>accessing</category>

<body package="xMath" selector="xs">xs
	^xs</body>

<body package="xMath" selector="ys">ys
	^ys</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionFromData</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	xvalue := xvalue copy.
	xs := xs isSequenceable
				ifTrue: [xs collect: [:item | item copy]]
				ifFalse: [xs copy].
	ys := ys isSequenceable
				ifTrue: [ys collect: [:item | item copy]]
				ifFalse: [ys copy]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMInverseOfSpectralDensity class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'invSD'</body>

<body package="xMath" selector="functionTemplate">functionTemplate
	^self functionSymbol 
		, '(time, derivOrderOfSpectrum, nfreq, freqMax, freqScale, densityScale, seed, freq1, den1, freq2, den2, ...)'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMInverseOfSpectralDensity</class-id> <category>accessing</category>

<body package="xMath" selector="arguments:">arguments: array 
	| n |
	x := array at: 1.
	deriveOrder := (array at: 2) value.
	nfreq := (array at: 3) value.
	freqMax := (array at: 4) value asDouble.
	freqScale := (array at: 5) value.
	densityScale := (array at: 6) value.
	seed := (array at: 7) value.
	n := (array size - 7) / 2.
	xs := Array new: n.
	ys := Array new: n.
	1 to: n
		do: 
			[:i | 
			xs at: i put: (array at: 2 * i + 6) value asDouble.
			ys at: i put: (array at: 2 * i + 7) value asDouble].
	self computeSpline</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMInverseOfSpectralDensity</class-id> <category>calculation</category>

<body package="xMath" selector="computeSpline">computeSpline
	| splineSD df reals ims random twopi f amp phase real im ii fourier timeSeries ts xxs |
	splineSD := StMGeneralSpline 
				with: x
				order: 1
				xs: (xs collect: [:element | element perform: freqScale])
				ys: (ys collect: [:element | element perform: densityScale]).
	nfreq := 2 raisedTo: (nfreq log: 2) rounded asInteger.
	df := freqMax / nfreq.
	reals := StMArray new: 2 * nfreq.
	ims := StMArray new: 2 * nfreq.
	random := Random new.
	random seed: seed.
	twopi := 2.0d * Double pi.
	"Zero at zero frequency."
	reals at: 1 put: 0.0d.
	ims at: 1 put: 0.0d.
	1 to: nfreq - 1
		do: 
			[:i | 
			f := i * df.
			amp := splineSD y: (f perform: freqScale).
			amp := densityScale == #log ifTrue: [10.0d raisedTo: amp] ifFalse: [amp].
			amp := (amp / 2) sqrt.
			amp := amp / (twopi * f raisedTo: deriveOrder).
			phase := twopi * random next.
			reals at: i + 1 put: amp * phase cos.
			ims at: i + 1 put: amp * phase sin].
	"Zero at maximum frequency."
	reals at: nfreq + 1 put: 0.0d.
	ims at: nfreq + 1 put: 0.0d.
	1 to: nfreq - 1
		do: 
			[:i | 
			real := reals at: i + 1.
			im := ims at: i + 1.
			ii := 2 * nfreq - i + 1.
			"Assume the time function wiil be real."
			reals at: ii put: real.
			ims at: ii put: 0.0d - im].
	fourier := fourier := StMFourierTransform new.
	fourier 
		xs: reals
		ys: ims
		delta: df.
	fourier inverse.
	timeSeries := fourier cyclicInverseSeries.
	ts := timeSeries collect: [:element | element f].
	xxs := timeSeries collect: [:element | element aFx].
	spline := StMGeneralSpline 
				with: x
				order: 5
				xs: ts
				ys: xxs</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMInverseOfSpectralDensity</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^spline differentiateWRTx</body>

<body package="xMath" selector="value">value
	^spline value</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionXY class</class-id> <category>accessing</category>

<body package="xMath" selector="functionTemplate">functionTemplate
	^self functionSymbol , '(x, y)'</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:with:">with: xx with: yy 
	^super new x: xx y: yy</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>accessing</category>

<body package="xMath" selector="x:">x: arg 
	x := self conditionArgument: arg</body>

<body package="xMath" selector="x:y:">x: argx y: argy 
	x := self conditionArgument: argx.
	y := self conditionArgument: argy</body>

<body package="xMath" selector="y:">y: arg 
	y := self conditionArgument: arg</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	Processor yield.
	x perform: selector withArguments: anArray.
	y perform: selector withArguments: anArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| dfdx dxdvar dfdy dydvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x differentiateWRT: variable.
	dfdy := self differentiateWRTy.
	dydvar := y differentiateWRT: variable.
	^(dfdx times: dxdvar)
		plus: (dfdy times: dydvar)</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	self subclassResponsibility</body>

<body package="xMath" selector="differentiateWRTy">differentiateWRTy
	self subclassResponsibility</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| xx yy copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x expandUntil: set.
			yy := y expandUntil: set.
			copy := self class with: xx with: yy.
			(xx isConstant and: [yy isConstant])
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| dfdx dxdvar dfdy dydvar |
	self == variable ifTrue: [^StMConstant with: 1].
	dfdx := self differentiateWRTx.
	dxdvar := x partialDifferentiateWRT: variable.
	dfdy := self differentiateWRTy.
	dydvar := y partialDifferentiateWRT: variable.
	^(dfdx times: dxdvar)
		plus: (dfdy times: dydvar)</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx yy copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x simplifyUntil: set.
			yy := y simplifyUntil: set.
			copy := self class with: xx with: yy.
			(xx isConstant and: [yy isConstant])
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx yy |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			yy := y substitute: var1 with: var2.
			self class with: xx with: yy]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	x := x copy.
	y := y copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [x = anObject x and: [y = anObject y]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPut: $(.
	aStream print: x.
	aStream space.
	aStream print: y.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPower class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:raisedTo:">with: base raisedTo: exponent 
	^super new x: base y: exponent</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPower</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	| ycopy |
	ycopy := y copy.
	^ycopy times: (x copy raisedTo: (ycopy plus: -1)) simplified</body>

<body package="xMath" selector="differentiateWRTy">differentiateWRTy
	^(self copy times: (StMLn with: x copy)) simplified</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx yy copy |
	(set includes: self)
		ifTrue: [^self].
	xx := x simplifyUntil: set.
	yy := y simplifyUntil: set.
	copy := self class with: xx with: yy.
	xx isConstant
		ifTrue: 
			[xx isZero ifTrue: [^StMConstant with: 0].
			xx isOne ifTrue: [^StMConstant with: 1].
			yy isConstant ifTrue: [^StMConstant with: copy value]]
		ifFalse: [yy isConstant
				ifTrue: 
					[yy isZero ifTrue: [^StMConstant with: 1].
					yy isOne ifTrue: [^xx]]].
	^copy</body>

<body package="xMath" selector="value">value
	^x value raisedTo: y value</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArcTan2 class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'arctan2'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMArcTan2</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| arg dargdvar dfuncdarg |
	self == variable ifTrue: [^StMConstant with: 1].
	arg := y copy times: x copy reciprocal.
	dargdvar := arg differentiateWRT: variable.
	dfuncdarg := ((arg raisedTo: 2)
				plus: 1) reciprocal.
	^dfuncdarg times: dargdvar</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| arg dargdvar dfuncdarg |
	self == variable ifTrue: [^StMConstant with: 1].
	arg := y copy times: x copy reciprocal.
	dargdvar := arg partialDifferentiateWRT: variable.
	dfuncdarg := ((arg raisedTo: 2)
				plus: 1) reciprocal.
	^dfuncdarg times: dargdvar</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx yy copy |
	(set includes: self)
		ifTrue: [^self].
	xx := x simplifyUntil: set.
	yy := y simplifyUntil: set.
	copy := self class with: xx with: yy.
	xx isConstant
		ifTrue: [yy isConstant ifTrue: [^StMConstant with: copy value]]
		ifFalse: [yy isConstant ifTrue: [yy isZero ifTrue: [^StMConstant with: 0]]].
	^copy</body>

<body package="xMath" selector="value">value
	^Double arcTanMpiTOpiY: y value overX: x value</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSin class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'sin'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSin</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMCos with: x copy</body>

<body package="xMath" selector="value">value
	^x value sin</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSin</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'sin'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMProduct class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:times:">with: arg1 times: arg2 
	^super with: arg1 with: arg2</body>

<body package="xMath" selector="with:times:times:">with: arg1 times: arg2 times: arg3 
	^super
		with: arg1
		with: arg2
		with: arg3</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMProduct</class-id> <category>accessing</category>

<body package="xMath" selector="timesFunction:">timesFunction: aFunction 
	| answer |
	answer := self copy.
	answer terms add: aFunction copy.
	^answer</body>

<body package="xMath" selector="timesProduct:">timesProduct: aProduct 
	| answer |
	answer := self copy.
	answer terms addAll: aProduct copy terms.
	^answer</body>

<body package="xMath" selector="timesSum:">timesSum: aSum 
	"(a*b*c)*(A + B + C) = (a*b*c*A + a*b*c*B + a*b*c*C)"

	| answer sumTERMs termTERM |
	answer := StMSum new.
	sumTERMs := aSum terms.
	sumTERMs
		do: 
			[:sumTERM | 
			termTERM := sumTERM isProduct
						ifTrue: [self timesProduct: sumTERM]
						ifFalse: [self timesFunction: sumTERM].
			answer terms add: termTERM].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMProduct</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	"Apply chain rule of differentiation."
	"(xyz)' := x'yz + xy'z + xyz'."

	| derivatives derivativeTerms derivative newTermFunctions newTerm answer |
	derivatives := terms collect: [:term | term differentiateWRT: variable].
	derivativeTerms := OrderedCollection new.
	1 to: terms size
		do: 
			[:i | 
			derivative := derivatives at: i.
			newTermFunctions := terms shallowCopy.
			newTermFunctions at: i put: derivative.
			newTerm := StMProduct new.
			newTerm terms: newTermFunctions.
			derivativeTerms add: newTerm].
	answer := StMSum new.
	answer terms: derivativeTerms.
	^answer</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| sumTerms stream term sumOfProductsOfSums factor |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[sumTerms := OrderedCollection new.
			stream := OrderedCollection new writeStream.
			1 to: terms size
				do: 
					[:i | 
					term := (terms at: i)
								expandUntil: set.
					term isSum
						ifTrue: [sumTerms add: term]
						ifFalse: [term isProduct
								ifTrue: [stream nextPutAll: term terms]
								ifFalse: [stream nextPut: term]]].
			factor := StMProduct new.
			factor terms: stream contents.
			sumOfProductsOfSums := StMSum with: 1.
			sumTerms do: [:sumTerm | sumOfProductsOfSums := sumOfProductsOfSums timesSum: sumTerm].
			factor timesSum: sumOfProductsOfSums]</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	"ToDo: Integration by parts"

	| newTerms factor soleIntegral |
	newTerms := OrderedCollection new.
	factor := 1.0.
	terms do: 
			[:term | 
			term isConstant 
				ifTrue: [factor := factor * term value]
				ifFalse: [newTerms add: term]].
	factor = 0.0 ifTrue: [^StMConstant with: 0.0].
	self assert: [newTerms size = 1].	"To be extended"
	soleIntegral := newTerms first integrateWRT: variable.
	factor = 1.0 ifTrue: [^soleIntegral].
	^StMProduct with: (StMConstant with: factor) times: soleIntegral</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	"Apply chain rule of differentiation."
	"(xyz)' := x'yz + xy'z + xyz'."

	| derivatives derivativeTerms derivative newTermFunctions newTerm answer |
	derivatives := terms collect: [:term | term partialDifferentiateWRT: variable].
	derivativeTerms := OrderedCollection new.
	1 to: terms size
		do: 
			[:i | 
			derivative := derivatives at: i.
			newTermFunctions := terms shallowCopy.
			newTermFunctions at: i put: derivative.
			newTerm := StMProduct new.
			newTerm terms: newTermFunctions.
			derivativeTerms add: newTerm].
	answer := StMSum new.
	answer terms: derivativeTerms.
	^answer</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| newTerms factor term newSize |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[newTerms := OrderedCollection new.
			factor := 1.0d.
			1 to: terms size
				do: 
					[:i | 
					term := (terms at: i)
								simplifyUntil: set.
					term isConstant
						ifTrue: [factor := factor * term value]
						ifFalse: [newTerms add: term]].
			factor = 0
				ifTrue: [StMConstant with: 0]
				ifFalse: 
					[factor ~= 1 ifTrue: [newTerms addFirst: (StMConstant with: factor)].
					newSize := newTerms size.
					newSize == 0
						ifTrue: [StMConstant with: 1]
						ifFalse: [newSize == 1
								ifTrue: [newTerms at: 1]
								ifFalse: [(self class new) terms: newTerms; yourself]]]]</body>

<body package="xMath" selector="value">value
	| answer |
	answer := 1.0d.
	terms do: [:term | answer := answer * term value].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMProduct</class-id> <category>testing</category>

<body package="xMath" selector="isProduct">isProduct
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMProduct</class-id> <category>CAD</category>

<body package="xMath" selector="cadStringOn:">cadStringOn: aStream 
	1 to: terms size
		do: 
			[:i | 
			i &gt; 1 ifTrue: [aStream nextPutAll: '*'].
			(terms at: i)
				cadStringOn: aStream]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMProduct</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	terms ifNotNil: 
			[terms do: [:term | term printOn: aStream]
				separatedBy: [aStream nextPut: $*]]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGeneralSpline class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:order:xs:ys:">with: var order: order xs: xxs ys: yys 
	| ys answer |
	ys := (yys isKindOf: StMArray)
				ifTrue: [yys]
				ifFalse: 
					[answer := StMArray new: yys size.
					1 to: answer size do: [:i | answer at: i put: (yys at: i)].
					answer].
	^super new
		x: var
		order: order
		xs: xxs
		ys: ys</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'spline'</body>

<body package="xMath" selector="functionTemplate">functionTemplate
	^self functionSymbol , '(x, degree, x1, y1, x2, y2, ...)'</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline class</class-id> <category>examples</category>

<body package="xMath" selector="example1">example1
	"StMGeneralSpline example1"

	"Open curve. Best to use even order."

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 3.
	xs := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d).
	ys := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d).
	^StMGeneralSpline 
		with: x
		order: order
		xs: xs
		ys: ys</body>

<body package="xMath" selector="example2">example2
	"StMGeneralSpline example2"

	"Closed curve. Best to use odd order."

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 3.
	xs := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d).
	ys := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 7.0d 6.0d 5.0d 4.0d 3.0d 2.0d 1.0d 0.0d).
	^StMGeneralSpline 
		with: x
		order: order
		xs: xs
		ys: ys</body>

<body package="xMath" selector="example3">example3
	"StMGeneralSpline example3"

	"Open antisymmetric curve. Even order maintains the antisymmetry beyond the first and last points."

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 4.
	xs := StMArray 
				newWithElements: #(-5.0d -4.0d -3.0d -2.0d -1.0d 0.0d 1.0d 2.0d 3.0d 4.0d 5.0d).
	ys := StMArray 
				newWithElements: #(-6.0d -4.0d -3.0d -2.0d -1.0d 0.0d 1.0d 2.0d 3.0d 4.0d 6.0d).
	^StMGeneralSpline 
		with: x
		order: order
		xs: xs
		ys: ys</body>

<body package="xMath" selector="example4">example4
	"StMGeneralSpline example4"

	"Open antisymmetric curve. Even order maintains the antisymmetry beyond the first and last points."

	"Beware of wiggles in between nodes. Even order seems to be particularly bad!"

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 4.
	xs := StMArray 
				newWithElements: #(-0.5d -0.4d -0.3d -0.2d -0.1d 0.0d 0.1d 0.2d 0.3d 0.4d 0.5d).
	ys := StMArray 
				newWithElements: #(-23200d -12800d -8700d -5800d -2900d 0d 2900d 5800d 8700d 12800d 23200d).
	^StMGeneralSpline 
		with: x
		order: order
		xs: xs
		ys: ys</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	index := 1</body>

<body package="xMath" selector="x:order:xs:ys:">x: arg order: order xs: xarray ys: yarray 
	x := self conditionArgument: arg.
	degree := order asInteger.
	xs := xarray.
	xs isIncreasing ifFalse: [self error: #'StM: x series must be in increasing order.'].
	ys := yarray.
"	(degree notNil and: [degree isZero not and: [degree even and: [self isCyclic]]])
		ifTrue: [self error: 'KOH001: Even degree cyclic spline is not possible.']."
	self computeDerivatives</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>accessing</category>

<body package="xMath" selector="arguments1:">arguments1: array 
	| n |
	self x: (array at: 1).
	self degree: (array at: 2) value.
	n := (array size - 2) / 2.
	xs := Array new: n.
	ys := Array new: n.
	1 to: n
		do: 
			[:i | 
			xs at: i put: (array at: 2 * i + 1) value.
			ys at: i put: (array at: 2 * i + 2) value].
	self xs: xs.
	self ys: ys</body>

<body package="xMath" selector="arguments:">arguments: array 
	| n arg order xarray yarray |
	arg := array at: 1.
	order := (array at: 2) value.
	n := (array size - 2) / 2.
	xarray := Array new: n.
	yarray := Array new: n.
	1 to: n
		do: 
			[:i | 
			xarray at: i put: (array at: 2 * i + 1) value.
			yarray at: i put: (array at: 2 * i + 2) value].
	self 
		x: arg
		order: order
		xs: xarray
		ys: yarray</body>

<body package="xMath" selector="degree">degree
	^degree</body>

<body package="xMath" selector="degree:">degree: integer 
	degree := integer.
	(degree even and: [self isCyclic])
		ifTrue: [self error: 'KOH001: Even degree cyclic spline is not possible.']</body>

<body package="xMath" selector="derivs">derivs
	^derivs</body>

<body package="xMath" selector="value">value
	^self y: x value</body>

<body package="xMath" selector="xs">xs
	^xs</body>

<body package="xMath" selector="xs:">xs: array 
	array isIncreasing ifFalse: [self error: #'KOH: x series must be in increasing order.'].
	xs := array</body>

<body package="xMath" selector="ys">ys
	^ys</body>

<body package="xMath" selector="ys:">ys: array 
	ys := array.
	(degree notNil and: [degree even and: [self isCyclic]])
		ifTrue: [self error: 'KOH001: Even degree cyclic spline is not possible.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>calculation</category>

<body package="xMath" selector="calcCyclicIndexAndDelta">calcCyclicIndexAndDelta
	| xFirst xLast |
	xFirst := xs first.
	xLast := xs last.
	xvalue := xvalue - xFirst \\ (xLast - xFirst) + xFirst.
	self calcIndexAndDelta</body>

<body package="xMath" selector="calcIndexAndDelta">calcIndexAndDelta
	(index &lt; xs size and: [(xs at: index)
			&lt;= xvalue &amp; (xvalue &lt; (xs at: index + 1))])
		ifFalse: [self searchIndexFrom: 1 to: xs size].
	delta := xvalue - (xs at: index)</body>

<body package="xMath" selector="calcIndexAndDeltaFor:">calcIndexAndDeltaFor: xx 
	xvalue := xx.
	self isCyclic
		ifTrue: [self calcCyclicIndexAndDelta]
		ifFalse: [self calcNonCyclicIndexAndDelta]</body>

<body package="xMath" selector="calcNonCyclicIndexAndDelta">calcNonCyclicIndexAndDelta
	| xFirst xLast |
	xFirst := xs first.
	xLast := xs last.
	xvalue &lt;= xFirst
		ifTrue: 
			[index := 1.
			delta := xvalue - xFirst]
		ifFalse: [xvalue &gt;= xLast
				ifTrue: 
					[index := xs size.
					delta := xvalue - xLast]
				ifFalse: [self calcIndexAndDelta]]</body>

<body package="xMath" selector="computeDerivatives">computeDerivatives
	"See derivation in 9spline.doc."

	degree = 0 
		ifTrue: [self changeClassToThatOf: StMZeroDegreeSpline basicNew]
		ifFalse: 
			[| n p np matrix bvector y1 hs zero hmax derivsVector hmaxpowers |
			n := xs size.
			p := degree.
			np := n * p.
			matrix := StMSparseMatrix new: np by: np.
			bvector := StMFullColumn new: np.
			y1 := ys at: 1.
			(y1 isKindOf: Array) 
				ifTrue: [zero := (y1 class new: y1 size) atAllPut: Double zero]
				ifFalse: [zero := y1 class zero].
			bvector atAllPut: zero.
			hs := StMFullColumn new: np - 1.
			hmax := 0.0d.
			1 to: n - 1
				do: 
					[:i | 
					| h |
					h := (xs at: i + 1) - (xs at: i).
					hmax := hmax max: h abs.
					hs at: i put: h].
			1 to: n - 1
				do: 
					[:i | 
					| offset hbar dum |
					offset := (i - 1) * p.
					hbar := (hs at: i) / hmax.
					2 to: p
						do: 
							[:j | 
							matrix 
								at: offset + j
								and: offset + j - 1
								put: 1.0d.
							matrix 
								at: offset + j
								and: offset + j - 1 + p
								put: -1.0d].
					dum := 1.0d.
					1 to: p
						do: 
							[:j | 
							dum := dum * hbar / j.
							j to: p
								do: 
									[:k | 
									matrix 
										at: offset + k - j + 1
										and: offset + k
										put: dum]].
					bvector at: offset + 1 put: (ys at: i + 1) - (ys at: i)].
			self isCyclic 
				ifTrue: 
					[0 to: p - 1
						do: 
							[:j | 
							matrix 
								at: np - j
								and: np - j
								put: 1.0d.
							matrix 
								at: np - j
								and: p - j
								put: -1.0d]]
				ifFalse: 
					["Zero out higher derivatives at node n and node 1 to get the p end equations."

					| count npass |
					count := 0.
					npass := 0.
					[count &lt; p] whileTrue: 
							[count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: np - npass
										put: 1.0d.
									count := count + 1].
							count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: p - npass
										put: 1.0d.
									count := count + 1].
							npass := npass + 1]].
			derivsVector := StMGESpMatParPvMarkoFast3 new 
						solve: matrix
						with: bvector
						saveOriginal: false.
			derivs := StMFullMatrix new: n by: p.
			hmaxpowers := StMFullColumn new: p.
			1 to: p do: [:j | hmaxpowers at: j put: (hmax raisedTo: j)].
			1 to: n
				do: 
					[:i | 
					| derivsi |
					derivsi := derivs at: i.
					derivsi equalFullRow: derivsVector at: (i - 1) * p + 1.
					1 to: p do: [:j | derivsi at: j put: (derivsi at: j) / (hmaxpowers at: j)]]]</body>

<body package="xMath" selector="computeDerivatives1">computeDerivatives1
	"See derivation in 9spline.doc."

	| n p np matrix bvector y1 zero offset h dum jj ii derivsVector |
	degree = 0
		ifTrue: [self changeClassToThatOf: StMZeroDegreeSpline basicNew]
		ifFalse: 
			[n := xs size.
			p := degree.
			np := n * p.
			matrix := StMSparseMatrix new: np by: np.
			bvector := StMFullColumn new: np.
			y1 := ys at: 1.
			(y1 isKindOf: Array)
				ifTrue: [zero := (y1 class new: y1 size)
								atAllPut: Double zero]
				ifFalse: [zero := y1 class zero].
			bvector atAllPut: zero.
			1 to: n - 1
				do: 
					[:i | 
					offset := i - 1 * p.
					h := (xs at: i + 1)
								- (xs at: i).
					2 to: p
						do: 
							[:j | 
							matrix
								at: offset + j
								and: offset + j - 1
								put: 1.0d.
							matrix
								at: offset + j
								and: offset + j - 1 + p
								put: -1.0d].
					dum := 1.0d.
					1 to: p
						do: 
							[:j | 
							dum := dum * h / j.
							j to: p do: [:k | matrix
									at: offset + k - j + 1
									and: offset + k
									put: dum]].
					bvector at: offset + 1 put: (ys at: i + 1)
							- (ys at: i)].
			offset := n - 1 * p.
			self isCyclic
				ifTrue: ["Filling in the boundary conditions."
					p odd
						ifTrue: 
							[1 to: p - 1
								do: 
									[:j | 
									jj := offset + j.
									matrix
										at: jj
										and: j
										put: 1.0d.
									matrix
										at: jj
										and: jj
										put: -1.0d].
							matrix
								at: np
								and: np
								put: 1.0d]
						ifFalse: 
							[1 to: p - 2
								do: 
									[:j | 
									jj := offset + j.
									matrix
										at: jj
										and: j
										put: 1.0d.
									matrix
										at: jj
										and: jj
										put: -1.0d].
							matrix
								at: np - 1
								and: p
								put: 1.0d.	"(pEven - 1) continuity at 1 and n is not 
							guaranteed."
							matrix
								at: np
								and: np
								put: 1.0d]]
				ifFalse: 
					["pEven derivative at 1 and n are zeros."
					ii := offset.
					p // 2 + 1 to: p - 1
						do: 
							[:j | 
							ii := ii + 1.
							matrix
								at: ii
								and: j
								put: 1.0d.
							ii := ii + 1.
							matrix
								at: ii
								and: offset + j
								put: 1.0d].
					p even ifTrue: [matrix
							at: np - 1
							and: p
							put: 1.0d].
					matrix
						at: np
						and: np
						put: 1.0d].
			derivsVector := StMGESpMatParPvMarko3 new
						solve: matrix
						with: bvector
						saveOriginal: false.
			derivs := StMFullMatrix new: n by: p.
			1 to: n do: [:i | (derivs at: i)
					equalFullRow: derivsVector at: i - 1 * p + 1]]</body>

<body package="xMath" selector="computeDerivativesgood">computeDerivativesgood
	"See derivation in 9spline.doc."

	| n p np matrix bvector y1 zero offset h dum derivsVector count npass |
	degree = 0 
		ifTrue: [self changeClassToThatOf: StMZeroDegreeSpline basicNew]
		ifFalse: 
			[n := xs size.
			p := degree.
			np := n * p.
			matrix := StMSparseMatrix new: np by: np.
			bvector := StMFullColumn new: np.
			y1 := ys at: 1.
			(y1 isKindOf: Array) 
				ifTrue: [zero := (y1 class new: y1 size) atAllPut: Double zero]
				ifFalse: [zero := y1 class zero].
			bvector atAllPut: zero.
			1 to: n - 1
				do: 
					[:i | 
					offset := (i - 1) * p.
					h := (xs at: i + 1) - (xs at: i).
					2 to: p
						do: 
							[:j | 
							matrix 
								at: offset + j
								and: offset + j - 1
								put: 1.0d.
							matrix 
								at: offset + j
								and: offset + j - 1 + p
								put: -1.0d].
					dum := 1.0d.
					1 to: p
						do: 
							[:j | 
							dum := dum * h / j.
							j to: p
								do: 
									[:k | 
									matrix 
										at: offset + k - j + 1
										and: offset + k
										put: dum]].
					bvector at: offset + 1 put: (ys at: i + 1) - (ys at: i)].
			self isCyclic 
				ifTrue: 
					[0 to: p - 1
						do: 
							[:j | 
							matrix 
								at: np - j
								and: np - j
								put: 1.0d.
							matrix 
								at: np - j
								and: p - j
								put: -1.0d]]
				ifFalse: 
					["Zero out higher derivatives at node n and node 1 to get the p end equations."

					count := 0.
					npass := 0.
					[count &lt; p] whileTrue: 
							[count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: np - npass
										put: 1.0d.
									count := count + 1].
							count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: p - npass
										put: 1.0d.
									count := count + 1].
							npass := npass + 1]].
			derivsVector := StMGESpMatParPvMarkoFast3 new 
						solve: matrix
						with: bvector
						saveOriginal: false.
			derivs := StMFullMatrix new: n by: p.
			1 to: n
				do: [:i | (derivs at: i) equalFullRow: derivsVector at: (i - 1) * p + 1]]</body>

<body package="xMath" selector="searchIndexFrom:to:">searchIndexFrom: first to: last 
	"Assume xs(first) &lt;= xvalue &lt; xs(last)."

	| middle |
	first + 1 == last
		ifTrue: [index := first]
		ifFalse: 
			[middle := first + last // 2.
			xvalue &lt; (xs at: middle)
				ifTrue: [self searchIndexFrom: first to: middle]
				ifFalse: [self searchIndexFrom: middle to: last]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>evaluating</category>

<body package="xMath" selector="d2ydx2:">d2ydx2: xx 
	^self derivative: 2 at: xx</body>

<body package="xMath" selector="d3ydx3:">d3ydx3: xx 
	^self derivative: 3 at: xx</body>

<body package="xMath" selector="derivative:at1:">derivative: n at1: xx 
	"dydx(x) := dydxi + d2ydx2i*hi + d3ydx3i*hi^2/2! +"
	"d2ydx2(x) := d2ydx2i + d3ydx3i*hi + d4ydx4i*hi^2/2! +"

	| derivsi d1 sum |
	self calcIndexAndDeltaFor: xx.
	derivsi := derivs at: index.
	d1 := derivsi at: 1.
	(d1 isKindOf: Array)
		ifTrue: [sum := (d1 class new: d1 size)
						atAllPut: Double zero]
		ifFalse: [sum := d1 class zero].
	degree
		to: n + 1
		by: -1
		do: [:j | sum := sum + (derivsi at: j) * delta / (j - n) asDouble].
	^(derivsi at: n)
		+ sum</body>

<body package="xMath" selector="derivative:at:">derivative: n at: xx 
	"dydx(x) := dydxi + d2ydx2i*hi + d3ydx3i*hi^2/2! +"

	"d2ydx2(x) := d2ydx2i + d3ydx3i*hi + d4ydx4i*hi^2/2! +"

	^n &gt; degree 
		ifTrue: [0.0d]
		ifFalse: 
			[| derivsi d1 sum |
			self calcIndexAndDeltaFor: xx.
			derivsi := derivs at: index.
			d1 := derivsi at: 1.
			(d1 isKindOf: Array) 
				ifTrue: [sum := (d1 class new: d1 size) atAllPut: Double zero]
				ifFalse: [sum := d1 class zero].
			degree to: n + 1
				by: -1
				do: [:j | sum := (sum + (derivsi at: j)) * delta / (j - n) asDouble].
			(derivsi at: n) + sum]</body>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMDifferentiatedGeneralSpline with: self derivativeOrder: 1</body>

<body package="xMath" selector="dydx:">dydx: xx 
	^self derivative: 1 at: xx</body>

<body package="xMath" selector="y:">y: xx 
	"y(x) := yi + dydxi*hi + d2ydx2i*hi^2/2! + d3ydx3i*hi^3/3! +"

	| derivsi d1 sum |
	self calcIndexAndDeltaFor: xx.
	derivsi := derivs at: index.
	d1 := derivsi at: 1.
	(d1 isKindOf: Array)
		ifTrue: [sum := (d1 class new: d1 size) atAllPut: Double zero]
		ifFalse: [sum := d1 class zero].
	degree to: 1 by: -1 do: [:j | sum := sum + (derivsi at: j) * delta / j asDouble].
	^(ys at: index) + sum</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>testing</category>

<body package="xMath" selector="isCyclic">isCyclic
	"Answer whether the receiver is cyclic, i.e., folds back on itself."

	^ys size &gt; 3 and: [ys first = ys last]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [derivs = anObject derivs and: [degree = anObject degree]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			self class
				with: xx
				order: degree
				xs: xs
				ys: ys]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	derivs := derivs isSequenceable
				ifTrue: [derivs collect: [:item | item copy]]
				ifFalse: [derivs copy].
	degree := degree copy.
	index := index copy.
	delta := delta copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>ops</category>

<body package="xMath" selector="*">* double 
	^StMGeneralSpline 
		with: self x
		order: self degree
		xs: self xs copy
		ys: (self ys collect: [:element | element * double])</body>

<body package="xMath" selector="/">/ double 
	^StMGeneralSpline
		with: self x
		order: self degree
		xs: self xs copy
		ys: (self ys collect: [:element | element / double])</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream 
	aStream nextPutAll: 'GeneralSpline'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMZeroDegreeSpline</class-id> <category>evaluating</category>

<body package="xMath" selector="y:">y: xx 
	"y(x) := yi + dydxi*hi + d2ydx2i*hi^2/2! + d3ydx3i*hi^3/3! +"

	self calcIndexAndDeltaFor: xx.
	^ys at: index</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroDegreeSpline</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream 
	aStream nextPutAll: 'ZeroDegreeSpline'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTestingGeneralSpline class</class-id> <category>examples</category>

<body package="xMath" selector="example2">example2
	"self example2"

	"Closed curve. Best to use odd order."

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 4.
	xs := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d).
	ys := StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 7.0d 6.0d 5.0d 4.0d 3.0d 2.0d 1.0d 0.0d).
	^self 
		with: x
		order: order
		xs: xs
		ys: ys</body>

<body package="xMath" selector="example4">example4
	"self example4"

	"Open antisymmetric curve. Even order maintains the antisymmetry beyond the first and last points."

	"Beware of wiggles in between nodes. Even order seems to be particularly bad!"

	| x order xs ys |
	x := StMIndependentVariable new.
	order := 4.
	xs := StMArray 
				newWithElements: #(-0.5d -0.4d -0.3d -0.2d -0.1d 0.0d 0.1d 0.2d 0.3d 0.4d 0.5d).
	ys := StMArray 
				newWithElements: #(-23200d -12800d -8700d -5800d -2900d 0d 2900d 5800d 8700d 12800d 23200d).
	^self 
		with: x
		order: order
		xs: xs
		ys: ys</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTestingGeneralSpline</class-id> <category>calculation</category>

<body package="xMath" selector="computeDerivatives">computeDerivatives
	"See derivation in 9spline.doc."

	degree = 0 
		ifTrue: [self changeClassToThatOf: StMZeroDegreeSpline basicNew]
		ifFalse: 
			[| n p np matrix bvector y1 hs zero hmax derivsVector hmaxpowers |
			n := xs size.
			p := degree.
			np := n * p.
			matrix := StMSparseMatrix new: np by: np.
			bvector := StMFullColumn new: np.
			y1 := ys at: 1.
			(y1 isKindOf: Array) 
				ifTrue: [zero := (y1 class new: y1 size) atAllPut: Double zero]
				ifFalse: [zero := y1 class zero].
			bvector atAllPut: zero.
			hs := StMFullColumn new: np - 1.
			hmax := 0.0d.
			1 to: n - 1
				do: 
					[:i | 
					| h |
					h := (xs at: i + 1) - (xs at: i).
					hmax := hmax max: h abs.
					hs at: i put: h].
			1 to: n - 1
				do: 
					[:i | 
					| offset hbar dum |
					offset := (i - 1) * p.
					hbar := (hs at: i) / hmax.
					2 to: p
						do: 
							[:j | 
							matrix 
								at: offset + j
								and: offset + j - 1
								put: 1.0d.
							matrix 
								at: offset + j
								and: offset + j - 1 + p
								put: -1.0d].
					dum := 1.0d.
					1 to: p
						do: 
							[:j | 
							dum := dum * hbar / j.
							j to: p
								do: 
									[:k | 
									matrix 
										at: offset + k - j + 1
										and: offset + k
										put: dum]].
					bvector at: offset + 1 put: (ys at: i + 1) - (ys at: i)].
			self isCyclic 
				ifTrue: 
					[0 to: p - 1
						do: 
							[:j | 
							matrix 
								at: np - j
								and: np - j
								put: 1.0d.
							matrix 
								at: np - j
								and: p - j
								put: -1.0d]]
				ifFalse: 
					["Zero out higher derivatives at node n and node 1 to get the p end equations."

					| count npass |
					count := 0.
					npass := 0.
					[count &lt; p] whileTrue: 
							[count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: np - npass
										put: 1.0d.
									count := count + 1].
							count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: p - npass
										put: 1.0d.
									count := count + 1].
							npass := npass + 1]].
			derivsVector := StMGESpMatParPvMarkoFast3 new 
						solve: matrix
						with: bvector
						saveOriginal: false.
			derivs := StMFullMatrix new: n by: p.
			hmaxpowers := StMFullColumn new: p.
			1 to: p do: [:j | hmaxpowers at: j put: (hmax raisedTo: j)].
			1 to: n
				do: 
					[:i | 
					| derivsi |
					derivsi := derivs at: i.
					derivsi equalFullRow: derivsVector at: (i - 1) * p + 1.
					1 to: p do: [:j | derivsi at: j put: (derivsi at: j) / (hmaxpowers at: j)]]]</body>

<body package="xMath" selector="computeDerivativesGood">computeDerivativesGood
	"See derivation in 9spline.doc."

	degree = 0 
		ifTrue: [self changeClassToThatOf: StMZeroDegreeSpline basicNew]
		ifFalse: 
			[| n p np matrix bvector y1 hs zero hmax derivsVector hmaxpowers |
			n := xs size.
			p := degree.
			np := n * p.
			matrix := StMSparseMatrix new: np by: np.
			bvector := StMFullColumn new: np.
			y1 := ys at: 1.
			(y1 isKindOf: Array) 
				ifTrue: [zero := (y1 class new: y1 size) atAllPut: Double zero]
				ifFalse: [zero := y1 class zero].
			bvector atAllPut: zero.
			hs := StMFullColumn new: np - 1.
			hmax := 0.0d.
			1 to: n - 1
				do: 
					[:i | 
					| h |
					h := (xs at: i + 1) - (xs at: i).
					hmax := hmax max: h abs.
					hs at: i put: h].
			1 to: n - 1
				do: 
					[:i | 
					| offset hbar dum |
					offset := (i - 1) * p.
					hbar := (hs at: i) / hmax.
					2 to: p
						do: 
							[:j | 
							matrix 
								at: offset + j
								and: offset + j - 1
								put: 1.0d.
							matrix 
								at: offset + j
								and: offset + j - 1 + p
								put: -1.0d].
					dum := 1.0d.
					1 to: p
						do: 
							[:j | 
							dum := dum * hbar / j.
							j to: p
								do: 
									[:k | 
									matrix 
										at: offset + k - j + 1
										and: offset + k
										put: dum]].
					bvector at: offset + 1 put: (ys at: i + 1) - (ys at: i)].
			self isCyclic 
				ifTrue: 
					[0 to: p - 1
						do: 
							[:j | 
							matrix 
								at: np - j
								and: np - j
								put: 1.0d.
							matrix 
								at: np - j
								and: p - j
								put: -1.0d]]
				ifFalse: 
					["Zero out higher derivatives at node n and node 1 to get the p end equations."

					| count npass |
					count := 0.
					npass := 0.
					[count &lt; p] whileTrue: 
							[count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: np - npass
										put: 1.0d.
									count := count + 1].
							count &lt; p 
								ifTrue: 
									[matrix 
										at: np - count
										and: p - npass
										put: 1.0d.
									count := count + 1].
							npass := npass + 1]].
			derivsVector := StMGESpMatParPvMarkoFast3 new 
						solve: matrix
						with: bvector
						saveOriginal: false.
			derivs := StMFullMatrix new: n by: p.
			hmaxpowers := StMFullColumn new: p.
			1 to: p do: [:j | hmaxpowers at: j put: (hmax raisedTo: p)].
			1 to: n
				do: 
					[:i | 
					| derivsi |
					derivsi := derivs at: i.
					derivsi equalFullRow: derivsVector at: (i - 1) * p + 1.
					1 to: p do: [:j | derivsi at: j put: (derivsi at: j) / (hmaxpowers at: j)]]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMTestingGeneralSpline</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream 
	aStream nextPutAll: 'TestingGeneralSpline'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:functions:transitions:">with: var functions: funcs transitions: trans 
	^super new
		x: var
		functions: funcs
		transitions: trans</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:functions:transitions:">x: var functions: funcs transitions: trans 
	x := self conditionArgument: var.
	functions := funcs collect: [:func | self conditionArgument: func].
	transitions := trans collect: [:tran | self conditionArgument: tran]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>accessing</category>

<body package="xMath" selector="functions">functions
	^functions</body>

<body package="xMath" selector="transitions">transitions
	^transitions</body>

<body package="xMath" selector="x:">x: arg 
	| xold |
	xold := x.
	super x: arg.
	functions := functions collect: [:function | function substitute: xold with: x].
	transitions := transitions collect: [:transition | transition substitute: xold with: x]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	super argsPerform: selector withArguments: anArray.
	functions do: [:function | function perform: selector withArguments: anArray].
	transitions do: [:transition | transition perform: selector withArguments: anArray]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| derivs |
	derivs := functions collect: [:function | function differentiateWRT: variable].
	^StMPiecewiseFunction
		with: x copy
		functions: derivs
		transitions: transitions</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| xx newfunctions newtransitions copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x expandUntil: set.
			newfunctions := functions collect: [:function | function expandUntil: set].
			newtransitions := transitions collect: [:transition | transition expandUntil: set].
			copy := self class
						with: xx
						functions: newfunctions
						transitions: newtransitions.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	| integrals xval fi fi1 integConstant |
	integrals := functions 
				collect: [:function | function integrateWRT: variable].
	1 to: transitions size
		do: 
			[:i | 
			xval := (transitions at: i) value.
			fi := (integrals at: i) valueAt: xval.
			fi1 := (integrals at: i + 1) valueAt: xval.
			integConstant := fi - fi1.
			(integrals at: i + 1) integrationConstant: integConstant].
	^StMPiecewiseFunction 
		with: x copy
		functions: integrals
		transitions: transitions</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| derivs answer |
	derivs := functions collect: [:function | function partialDifferentiateWRT: variable].
	answer := StMPiecewiseFunction
				with: x copy
				functions: derivs
				transitions: transitions.
	^answer</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| xx newfunctions newtransitions copy |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[xx := x simplifyUntil: set.
			newfunctions := functions collect: [:function | function simplifyUntil: set].
			newtransitions := transitions collect: [:transition | transition simplifyUntil: set].
			copy := self class
						with: xx
						functions: newfunctions
						transitions: newtransitions.
			xx isConstant
				ifTrue: [StMConstant with: copy value]
				ifFalse: [copy]]</body>

<body package="xMath" selector="value">value
	| nTransitions xvalue |
	nTransitions := transitions size.
	xvalue := x value.
	1 to: nTransitions do: [:i | xvalue &lt; (transitions at: i) value ifTrue: [^(functions at: i) value]].
	^(functions at: nTransitions + 1) value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx newFunctions newTransitions |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			newFunctions := functions collect: [:function | function substitute: var1 with: var2].
			newTransitions := transitions collect: [:transition | transition substitute: var1 with: var2].
			self class
				with: xx
				functions: newFunctions
				transitions: newTransitions]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	functions := functions collect: [:function | function copy].
	transitions := transitions collect: [:transition | transition copy]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [functions = anObject functions and: [transitions = anObject transitions]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMPiecewiseFunction</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream 
	aStream nextPutAll: 'PiecewiseFunction'</body>

<body package="xMath" selector="print_cArgumentOn:">print_cArgumentOn: aStream 
	super print_cArgumentOn: aStream.
	aStream space.
	aStream nextPutAll: 'functions('.
	functions isNil 
		ifFalse: 
			[functions do: [:func | func printOn: aStream] separatedBy: [aStream space]].
	aStream nextPut: $).
	aStream nextPutAll: 'transitions('.
	transitions isNil 
		ifFalse: 
			[transitions do: [:tran | tran printOn: aStream]
				separatedBy: [aStream space]].
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothAbs class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:epsilon:">with: var epsilon: xx1 
	^super new x: var epsilon: xx1</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothAbs</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:epsilon:">x: arg epsilon: eps 
	| a b c coeffs epsilon |
	x := self conditionArgument: arg.
	epsilon := self conditionArgument: eps.
	a := epsilon times: 0.5d.
	b := StMConstant with: 0.0d.
	c := (epsilon times: 2.0d) reciprocal.
	coeffs := Array
				with: a
				with: b
				with: c.
	functions := Array new: 3.
	functions at: 1 put: (StMAbs with: x).
	functions at: 2 put: (StMPolynomial with: x coeffs: coeffs).
	functions at: 3 put: (StMAbs with: x).
	transitions := Array new: 2.
	transitions at: 1 put: epsilon negated.
	transitions at: 2 put: epsilon</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothStep class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:x1:y1:x2:y2:">with: variable x1: xx1 y1: yy1 x2: xx2 y2: yy2 
	^super new
		x: variable
		x1: xx1
		y1: yy1
		x2: xx2
		y2: yy2</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothStep</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:x1:y1:x2:y2:">x: arg x1: argx1 y1: argy1 x2: argx2 y2: argy2 
	| x1 y1 x2 y2 |
	x := self conditionArgument: arg.
	x1 := self conditionArgument: argx1.
	y1 := self conditionArgument: argy1.
	x2 := self conditionArgument: argx2.
	y2 := self conditionArgument: argy2.
	functions := Array new: 3.
	functions at: 1 put: y1.
	functions at: 2 put: (self
			transitionFunctionx1: x1
			y1: y1
			x2: x2
			y2: y2).
	functions at: 3 put: y2.
	transitions := Array new: 2.
	transitions at: 1 put: x1.
	transitions at: 2 put: x2</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothSineStep</class-id> <category>calc</category>

<body package="xMath" selector="transitionFunctionx1:y1:x2:y2:">transitionFunctionx1: x1 y1: y1 x2: x2 y2: y2 
	| c A ome phi |
	c := (y1 plus: y2)
				times: 0.5d.
	A := (y2 plus: y1 negated)
				times: 0.5d.
	ome := (x2 plus: x1 negated) reciprocal times: Double pi.
	phi := ((x1 plus: x2)
				times: (x1 plus: x2 negated) reciprocal)
				times: Double pi / 2.0d.
	^(c plus: (A times: (StMSin with: ((ome times: x)
					plus: phi)))) simplified</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSmoothCubicStep</class-id> <category>calc</category>

<body package="xMath" selector="transitionFunctionx1:y1:x2:y2:">transitionFunctionx1: x1 y1: y1 x2: x2 y2: y2 
	| x1v y1v x2v y2v b mat |
	x1v := x1 value.
	y1v := y1 value.
	x2v := x2 value.
	y2v := y2 value.
	x2v &gt; x1v ifFalse: [self error: 'x2 must be greater than x1.'].
	b := StMFullColumn new: 4.
	mat := StMFullMatrix new: 4 by: 4.
	mat at: 1 and: 1 put: 1.0d.
	mat at: 1 and: 2 put: x1v.
	mat at: 1 and: 3 put: x1v * x1v.
	mat at: 1 and: 4 put: x1v * x1v * x1v.
	mat at: 2 and: 1 put: 1.0d.
	mat at: 2 and: 2 put: x2v.
	mat at: 2 and: 3 put: x2v * x2v.
	mat at: 2 and: 4 put: x2v * x2v * x2v.
	mat at: 3 and: 1 put: 0.0d.
	mat at: 3 and: 2 put: 1.0d.
	mat at: 3 and: 3 put: 2.0d * x1v.
	mat at: 3 and: 4 put: 3.0d * x1v * x1v.
	mat at: 4 and: 1 put: 0.0d.
	mat at: 4 and: 2 put: 1.0d.
	mat at: 4 and: 3 put: 2.0d * x2v.
	mat at: 4 and: 4 put: 3.0d * x2v * x2v.
	b at: 1 put: y1v.
	b at: 2 put: y2v.
	b at: 3 put: 0.0d.
	b at: 4 put: 0.0d.
	^StMPolynomial with: x copy coeffs: (StMGEFullMatParPv3 new solve: mat with: b saveOriginal: false)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFourierTransform class</class-id> <category>examples</category>

<body package="xMath" selector="example1">example1
	"self halt. self example1."

	"0000 0001 0010 0011 0100 0101 0110 0111 1000 1001 1010 1011 1100 1101 1110 1111"

	"0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15"

	"0 8 4 12 2 10 6 14 1 9 5 13 3 11 7 15"

	| fft |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 1.0d 2.0d 3.0d 4.0d 5.0d 6.0d 7.0d 8.0d 9.0d 10.0d 11.0d 12.0d 13.0d 14.0d 15.0d)).
	fft doBitReversedOrder</body>

<body package="xMath" selector="example2">example2
	"self halt. self example2."

	| fft n dt df |
	fft := self new.
	fft 
		xs: (StMArray newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	fft 
		ys: (StMArray newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	n := fft size.
	dt := 0.1d.
	fft delta: dt.
	fft transform.
	df := 1 / (n * dt).
	fft delta: df.
	fft inverse</body>

<body package="xMath" selector="example3">example3
	"self halt. self example3."

	| fft n dt df |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	fft ys: (StMArray 
				newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	n := fft size.
	dt := 0.1d.
	fft delta: dt.
	fft transform.
	df := 1 / (n * dt).
	fft delta: df.
	fft inverse</body>

<body package="xMath" selector="example4">example4
	"self halt. self example4."

	"This is a real and even function. The transform is real and even."

	"Even means h(k) = h(N-k) using zero index."

	| fft n dt df |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(0.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	n := fft size.
	dt := 0.1d.
	fft delta: dt.
	fft transform.
	df := 1 / (n * dt).
	fft delta: df.
	fft inverse</body>

<body package="xMath" selector="example5">example5
	"self halt. self example5."

	"This is a real, periodic function. The transform is real."

	| fft n dt df |
	fft := self new.
	fft xs: (StMArray 
				newWithElements: #(1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 1.0d 1.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	n := fft size.
	dt := 0.1d.
	fft delta: dt.
	fft transform.
	df := 1 / (n * dt).
	fft delta: df.
	fft inverse</body>

<body package="xMath" selector="example6">example6
	"self halt. self example6."

	| fft dt |
	fft := self new.
	fft 
		xs: (StMArray newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	fft 
		ys: (StMArray newWithElements: #(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	dt := 0.2d.
	fft delta: dt.
	fft transform.
	fft xs: (StMArray 
				newWithElements: #(1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d 1.0d)).
	fft ys: (StMArray 
				newWithElements: #(0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d 0.0d)).
	dt := 0.1d.
	fft delta: dt.
	fft transform</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFourierTransform</class-id> <category>accessing</category>

<body package="xMath" selector="cyclicInverseSeries">cyclicInverseSeries
	| n dt answer |
	n := xs size.
	dt := 1.0d / (n * delta).
	answer := super cyclicSeries.
	1 to: n + 1 do: [:i | (answer at: i) f: (i - 1) * dt].
	^answer</body>

<body package="xMath" selector="delta:">delta: del 
	delta := del abs asDouble</body>

<body package="xMath" selector="inverseSeries">inverseSeries
	| n dt answer |
	n := xs size.
	dt := 1.0d / (n * delta).
	answer := super series.
	1 to: n do: [:i | (answer at: i) f: (i - 1) * dt].
	^answer</body>

<body package="xMath" selector="transformSeries">transformSeries
	| n nOver2 fmin answer |
	n := xs size.
	nOver2 := n / 2.
	fmin := 1.0d / (n * delta).
	answer := super series.
	1 to: n
		do: 
			[:i | 
			i &lt;= nOver2 
				ifTrue: [(answer at: i) f: (i - 1) * fmin]
				ifFalse: [(answer at: i) f: (i - 1 - n) * fmin]].
	^answer</body>

<body package="xMath" selector="transformSeriesPosFreqOnly">transformSeriesPosFreqOnly
	| n fmin answer data nOver2 |
	n := xs size.
	nOver2 := n / 2.
	fmin := 1.0d / (n * delta).
	answer := StMArray new: nOver2 - 1.
	1 to: nOver2 - 1
		do: 
			[:i | 
			data := StCAD.StGeo.GEOFourierTransformData new.
			data f: i * fmin.
			data aFx: (xs at: i + 1).
			data aFy: (ys at: i + 1).
			answer at: i put: data].
	^answer</body>

<body package="xMath" selector="xs:ys:delta:">xs: xarray ys: yarray delta: del 
	super xs: xarray ys: yarray.
	delta := del abs asDouble</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFourierTransform</class-id> <category>calc</category>

<body package="xMath" selector="inverse">inverse
	self FFTsign: -1 times: delta</body>

<body package="xMath" selector="transform">transform
	self FFTsign: 1 times: delta</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMAbs class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'abs'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMAbs</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMStep
		with: x copy
		x1: 0.0d
		y1: -1.0d
		y2: 1.0d</body>

<body package="xMath" selector="value">value
	^x value abs</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMAbs</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'abs'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLeastSquaresFit class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:order:xs:ys:">with: var order: order xs: xxs ys: yys 
	^super new
		x: var
		order: order
		xs: xxs
		ys: yys</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLeastSquaresFitPolynomial</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:order:xs:ys:">x: arg order: integer xs: xarray ys: yarray 
	x := self conditionArgument: arg.
	xs := xarray.
	ys := yarray.
	order := integer asInteger.
	self calcCoeffs</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLeastSquaresFitPolynomial</class-id> <category>accessing</category>

<body package="xMath" selector="x:">x: arg 
	| xold |
	xold := x.
	super x: arg.
	polynomial := polynomial substitute: xold with: x</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLeastSquaresFitPolynomial</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			self class
				x: xx
				order: order
				xs: xs
				ys: ys]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLeastSquaresFitPolynomial</class-id> <category>calc</category>

<body package="xMath" selector="calcCoeffs">calcCoeffs
	| orderPlusOne twoOrder xspower xspowerSum matrix vector rowi power element coeffs |
	self conditionData.
	orderPlusOne := order + 1.
	twoOrder := 2 * order.
	xspower := StMFullMatrix new: twoOrder.
	xspower at: 1 put: xs.
	2 to: twoOrder do: [:i | xspower at: i put: (xs elementTimesElementOf: (xspower at: i - 1))].
	xspowerSum := StMFullColumn new: twoOrder.
	1 to: twoOrder do: [:i | xspowerSum at: i put: (xspower at: i) sumOfElements].
	matrix := StMFullMatrix new: orderPlusOne by: orderPlusOne.
	vector := StMFullColumn new: orderPlusOne.
	1 to: orderPlusOne
		do: 
			[:i | 
			rowi := matrix at: i.
			1 to: orderPlusOne
				do: 
					[:j | 
					power := i - 1 + (j - 1).
					element := power == 0
								ifTrue: [xs size asDouble]
								ifFalse: [xspowerSum at: power].
					rowi at: j put: element]].
	1 to: orderPlusOne
		do: 
			[:i | 
			element := i == 1
						ifTrue: [ys sumOfElements]
						ifFalse: [ys dot: (xspower at: i - 1)].
			vector at: i put: element].
	[coeffs := StMGEFullMatParPv3 new
				solve: matrix
				with: vector
				saveOriginal: false]
		on: StMSingularMatrixError do: [:ex | ex resume].
	polynomial := StMPolynomial with: (x minus: xOffset)
				coeffs: coeffs</body>

<body package="xMath" selector="conditionData">conditionData
	"Shift origin to midpoint of xs to avoid ill conditioning."

	| minMax |
	xs size == ys size ifFalse: [self error: 'x series and y series must be of the same size.'].
	minMax := xs minAndMaxValues.
	xOffset := (minMax at: 1)
				+ (minMax at: 2) / 2.0d.
	xs := xs minusNumber: xOffset</body>

<body package="xMath" selector="derivative:at:">derivative: n at: xx 
	^polynomial derivative: n at: xx - xOffset</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLeastSquaresFitPolynomial</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	^polynomial differentiateWRT: variable</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	^polynomial partialDifferentiateWRT: variable</body>

<body package="xMath" selector="value">value
	^polynomial value</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSqrt class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'sqrt'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSqrt</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMProduct with: (StMConstant with: 0.5d)
		times: (StMPower with: x copy raisedTo: (StMConstant with: -0.5d))</body>

<body package="xMath" selector="value">value
	^x value sqrt</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSqrt</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'sqrt'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMIndependentVariable</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	^self == variable
		ifTrue: [StMConstant with: 1]
		ifFalse: [StMConstant with: 0]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMIndependentVariable</class-id> <category>accessing</category>

<body package="xMath" selector="aIndependentVariable">aIndependentVariable
	^self</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMTime</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	name := #t</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExpressionXY class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:and:expression:">with: argx and: argy expression: func 
	^super new
		x: argx
		y: argy
		expression: func</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>accessing</category>

<body package="xMath" selector="x:">x: arg 
	| xold |
	xold := x.
	super x: arg.
	expression notNil ifTrue: [expression := expression substitute: xold with: x]</body>

<body package="xMath" selector="y:">y: arg 
	| yold |
	yold := y.
	super y: arg.
	expression notNil ifTrue: [expression := expression substitute: yold with: y]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	super argsPerform: selector withArguments: anArray.
	expression perform: selector withArguments: anArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:y:expression:">x: argx y: argy expression: func 
	x := self conditionArgument: argx.
	y := self conditionArgument: argy.
	expression := self conditionArgument: func</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx yy expr |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			yy := y substitute: var1 with: var2.
			expr := expression substitute: var1 with: var2.
			self class
				with: xx
				and: yy
				expression: expr]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	^expression differentiateWRT: variable</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	^(set includes: self)
		ifTrue: [self]
		ifFalse: [expression expandUntil: set]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	^expression partialDifferentiateWRT: variable</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	^(set includes: self)
		ifTrue: [self]
		ifFalse: [expression simplifyUntil: set]</body>

<body package="xMath" selector="value">value
	^expression value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	expression := expression copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [expression = anObject expression]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionXY</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPut: $(.
	aStream print: expression.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStep class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:x1:y1:y2:">with: variable x1: xx1 y1: yy1 y2: yy2 
	^super new
		x: variable
		x1: xx1
		y1: yy1
		y2: yy2</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStep</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:x1:y1:y2:">x: arg x1: argx1 y1: argy1 y2: argy2 
	| x1 y1 y2 |
	x := self conditionArgument: arg.
	x1 := self conditionArgument: argx1.
	y1 := self conditionArgument: argy1.
	y2 := self conditionArgument: argy2.
	functions := OrderedCollection new.
	functions add: y1.
	functions add: y2.
	transitions := OrderedCollection new.
	transitions add: x1</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMZeroMatrix class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:by:">new: nrow by: ncol 
	^(super basicNew: 0)
		initialize: nrow by: ncol</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMZeroMatrix</class-id> <category>initialize - release</category>

<body package="xMath" selector="initialize:by:">initialize: nrow1 by: ncol1 
	nrow := nrow1.
	ncol := ncol1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroMatrix</class-id> <category>accessing</category>

<body package="xMath" selector="at:and:">at: i and: j 
	^self elementClass zero</body>

<body package="xMath" selector="ncol">ncol
	^ncol</body>

<body package="xMath" selector="nrow">nrow
	^nrow</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Answer the number of elements in the full vector or matrix."

	^nrow * ncol</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroMatrix</class-id> <category>basic ops *</category>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	^StMZeroColumn new: self nrow</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: anObject 
	^self class new: self nrow by: anObject ncol</body>

<body package="xMath" selector="timesZeroVector:">timesZeroVector: aZeroVector 
	"a*b = a(i,j)b(j) sum j."

	^aZeroVector class new: self nrow</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMZeroMatrix</class-id> <category>ops on self +</category>

<body package="xMath" selector="startingAt:and:times:sumFromThenReplaceElementsIn:from:and:to:and:">startingAt: ii1 and: jj1 times: aNumber sumFromThenReplaceElementsIn: aMatrix from: i1 and: j1 to: i2 and: j2 
	"Do nothing."</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExpressionX class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:expression:">with: arg expression: func 
	^super new x: arg expression: func</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>accessing</category>

<body package="xMath" selector="expression">expression
	^expression</body>

<body package="xMath" selector="expression:">expression: anObject
	expression := anObject</body>

<body package="xMath" selector="x:">x: arg 
	| xold |
	xold := x.
	super x: arg.
	expression notNil ifTrue: [expression := expression substitute: xold with: x]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	super argsPerform: selector withArguments: anArray.
	expression perform: selector withArguments: anArray</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>initialize-release</category>

<body package="xMath" selector="x:expression:">x: arg expression: func 
	"
	Future modification: 
	Check that func is a function of arg. 
	No need for self to be dependent of arg since self is dependent of func which is indirectly 
	dependent of of arg. 
	"

	x := self conditionArgument: arg.
	expression := self conditionArgument: func</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| xx expr |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[xx := x substitute: var1 with: var2.
			expr := expression substitute: var1 with: var2.
			self class with: xx expression: expr]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	^expression differentiateWRT: variable</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	^(set includes: self)
		ifTrue: [self]
		ifFalse: [expression expandUntil: set]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	^expression partialDifferentiateWRT: variable</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	^(set includes: self)
		ifTrue: [self]
		ifFalse: [expression simplifyUntil: set]</body>

<body package="xMath" selector="value">value
	^expression value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPut: $(.
	aStream print: expression.
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	expression := expression copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMExpressionX</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [expression = anObject expression]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMNonlinearEquationSolver2 class</class-id> <category>instance creation</category>

<body package="xMath" selector="new:">new: size 
	^super new initialize: size</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMNonlinearEquationSolver2</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize:">initialize: size 
	n := size.
	vars := StMFullColumn new: size.
	eqns := StMFullColumn new: size.
	jacobian := StMFullMatrix new: size by: size</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNonlinearEquationSolver2</class-id> <category>accessing</category>

<body package="xMath" selector="eqnAt:put:">eqnAt: i put: eqn 
	eqns at: i put: eqn</body>

<body package="xMath" selector="n">n
	^n</body>

<body package="xMath" selector="varAt:put:">varAt: i put: var 
	vars at: i put: var</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMNonlinearEquationSolver2</class-id> <category>solving</category>

<body package="xMath" selector="dx:x:">dx: dx x: x 
	n == 1
		ifTrue: [(vars at: 1)
				value: x]
		ifFalse: [1 to: n do: [:i | (vars at: i)
					value: (x at: i)]]</body>

<body package="xMath" selector="fillErrorVector:">fillErrorVector: y 
	1 to: n do: [:i | y at: i put: (eqns at: i) value asDouble]</body>

<body package="xMath" selector="fillJacobian:">fillJacobian: pypx 
	| pypxrow jacobianrow |
	1 to: n
		do: 
			[:i | 
			pypxrow := pypx at: i.
			jacobianrow := jacobian at: i.
			1 to: n do: [:j | pypxrow at: j put: (jacobianrow at: j) value asDouble]]</body>

<body package="xMath" selector="fillVarVector:">fillVarVector: x 
	1 to: n do: [:i | x at: i put: (vars at: i) value asDouble]</body>

<body package="xMath" selector="postNewtonRaphson">postNewtonRaphson
	"Do nothing."</body>

<body package="xMath" selector="postNewtonRaphsonIteration">postNewtonRaphsonIteration
	"Do nothing."</body>

<body package="xMath" selector="preNewtonRaphson">preNewtonRaphson
	| rowi eqni partialij |
	(vars detect: [:var | var value isReal not]
		ifNone: [false])
		ifTrue: [self error: 'Variables must have initial values.'].
	(eqns detect: [:eqn | eqn value isReal not]
		ifNone: [false])
		ifTrue: [self error: 'Equations must be valid.'].
	1 to: n
		do: 
			[:i | 
			rowi := jacobian at: i.
			eqni := eqns at: i.
			1 to: n
				do: 
					[:j | 
					partialij := (eqni partialDifferentiateWRT: (vars at: j)) simplified.
					rowi at: j put: partialij]]</body>

<body package="xMath" selector="preNewtonRaphsonIteration">preNewtonRaphsonIteration
	"Do nothing."</body>

<body package="xMath" selector="pypx">pypx
	^n == 1
		ifTrue: [(jacobian at: 1 and: 1) value asDouble]
		ifFalse: [jacobian collect: [:row | row collect: [:aij | aij value asDouble]]]</body>

<body package="xMath" selector="run">run
	| newtonRaphson |
	n == 1
		ifTrue: [newtonRaphson := StMScalarNewtonRaphson2 new]
		ifFalse: 
			[newtonRaphson := StMVectorNewtonRaphson2 new.
			newtonRaphson x: (StMFullColumn new: n).
			newtonRaphson y: (StMFullColumn new: n).
			newtonRaphson pypx: (StMFullMatrix new: n by: n).
			newtonRaphson matrixSolver: StMGEFullMatParPv3 new].
	newtonRaphson system: self.
	newtonRaphson run</body>

<body package="xMath" selector="runWithBackTracking">runWithBackTracking
	| newtonRaphson |
	n == 1
		ifTrue: [newtonRaphson := StMScalarNewtonRaphson2 new]
		ifFalse: 
			[newtonRaphson := StMVectorNewtonRaphson2 new.
			newtonRaphson x: (StMFullColumn new: n).
			newtonRaphson y: (StMFullColumn new: n).
			newtonRaphson pypx: (StMFullMatrix new: n by: n).
			newtonRaphson matrixSolver: StMGEFullMatParPv3 new].
	newtonRaphson system: self.
	newtonRaphson runWithBackTracking</body>

<body package="xMath" selector="updateForNewtonRaphson">updateForNewtonRaphson
	"Do nothing."</body>

<body package="xMath" selector="updateNewtonRaphsonErrorVectorOnly">updateNewtonRaphsonErrorVectorOnly
	"Do nothing."</body>

<body package="xMath" selector="useNewtonRaphsonStats:">useNewtonRaphsonStats: stats 
	"Do nothing."</body>

<body package="xMath" selector="x">x
	^n == 1
		ifTrue: [(vars at: 1) value asDouble]
		ifFalse: [vars collect: [:var | var value asDouble]]</body>

<body package="xMath" selector="y">y
	^n == 1
		ifTrue: [(eqns at: 1) value asDouble]
		ifFalse: [eqns collect: [:eqn | eqn value asDouble]]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:derivativeOrder:">with: aStMGeneralSpline derivativeOrder: integer 
	^super new generalSpline: aStMGeneralSpline derivativeOrder: integer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>instance creation</category>

<body package="xMath" selector="generalSpline:derivativeOrder:">generalSpline: stmGeneralSpline derivativeOrder: integer 
	x := stmGeneralSpline x copy.
	xs := stmGeneralSpline xs.
	ys := stmGeneralSpline ys.
	derivs := stmGeneralSpline derivs.
	degree := stmGeneralSpline degree.
	derivativeOrder := integer asInteger</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMDifferentiatedGeneralSpline with: self derivativeOrder: self derivativeOrder + 1</body>

<body package="xMath" selector="value">value
	^self derivative: derivativeOrder at: x value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	^super = anObject and: [derivativeOrder = anObject derivativeOrder]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>accessing</category>

<body package="xMath" selector="derivativeOrder">derivativeOrder
	^derivativeOrder</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	| answer |
	^self = var1
		ifTrue: [var2]
		ifFalse: 
			[answer := self shallowCopy.
			answer x: (x substitute: var1 with: var2).
			answer]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>copying</category>

<body package="xMath" selector="postCopy">postCopy
	super postCopy.
	derivativeOrder := derivativeOrder copy</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDifferentiatedGeneralSpline</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream 
	aStream nextPutAll: 'DiffGeneralSpline'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMConstant class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: arg 
	^(self basicNew)
		value: arg;
		yourself</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant class</class-id> <category>binary storage</category>

<body package="xMath" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Remove the instance variable 'value dependents x name'."

	"Remove the instance variable 'name value'."

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 2.
			new at: 2 put: (oldObj at: 1).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xMath" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>accessing</category>

<body package="xMath" selector="value">value
	^value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>testing</category>

<body package="xMath" selector="isConstant">isConstant
	^true</body>

<body package="xMath" selector="isOne">isOne
	^value = 1</body>

<body package="xMath" selector="isZero">isZero
	^value = 0</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	^StMConstant with: 0</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	"Do nothing."
</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	| slope intercept coeffs |
	value = 0.0 ifTrue: [^StMConstant with: 0].
	slope := StMConstant with: value.
	intercept := StMConstant with: 0.0.
	coeffs := OrderedCollection with: intercept with: slope.
	^StMPolynomial with: variable coeffs: coeffs</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	^StMConstant with: 0</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	"Do nothing."
</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>message handling</category>

<body package="xMath" selector="argsPerform:withArguments:">argsPerform: selector withArguments: anArray 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>private</category>

<body package="xMath" selector="value:">value: arg 
	value ifNil: [super value: arg].
	^value</body>

<body package="xMath" selector="valueAt:">valueAt: double 
	value ifNil: [super value: double].
	^value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream print: value</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>changing</category>

<body package="xMath" selector="substitute:with:">substitute: var1 with: var2 
	^self == var1
		ifTrue: [var2]
		ifFalse: [self]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>copying</category>

<body package="xMath" selector="copy">copy
	"A Constant is immutable so it is ok to reuse."
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMConstant</class-id> <category>comparing</category>

<body package="xMath" selector="=">= anObject 
	"Answer whether the receiver and the argument represent the same shape"

	^self class == anObject class and: [value = anObject value]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSum class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:plus:">with: arg1 plus: arg2 
	^super with: arg1 with: arg2</body>

<body package="xMath" selector="with:plus:plus:">with: arg1 plus: arg2 plus: arg3 
	^super
		with: arg1
		with: arg2
		with: arg3</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSum</class-id> <category>accessing</category>

<body package="xMath" selector="timesFunction:">timesFunction: aFunction 
	^aFunction timesSum: self</body>

<body package="xMath" selector="timesProduct:">timesProduct: aProduct 
	^aProduct timesSum: self</body>

<body package="xMath" selector="timesSum:">timesSum: aSum 
	"(a + b)*(A + B + C) = (a*A + a*B + a*C + b*A + b*B + b*C)"

	| answer sumTERMs termTERM |
	answer := StMSum new.
	sumTERMs := aSum terms.
	terms do: [:term | sumTERMs
			do: 
				[:sumTERM | 
				termTERM := sumTERM isProduct
							ifTrue: [term timesProduct: sumTERM]
							ifFalse: [term timesFunction: sumTERM].
				answer terms add: termTERM]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSum</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: variable 
	| derivatives answer |
	derivatives := terms collect: [:term | term differentiateWRT: variable].
	answer := self class new.
	answer terms: derivatives.
	^answer</body>

<body package="xMath" selector="expandUntil:">expandUntil: set 
	| stream term newTerms newSize |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[stream := OrderedCollection new writeStream.
			1 to: terms size
				do: 
					[:i | 
					term := (terms at: i)
								expandUntil: set.
					term isSum
						ifTrue: [stream nextPutAll: term terms]
						ifFalse: [stream nextPut: term]].
			newTerms := stream contents.
			newSize := newTerms size.
			newSize == 0
				ifTrue: [StMConstant with: 0]
				ifFalse: [newSize == 1
						ifTrue: [newTerms at: 1]
						ifFalse: [(self class new) terms: newTerms; yourself]]]</body>

<body package="xMath" selector="integrateWRT:">integrateWRT: variable 
	| simple newTerms integrals |
	simple := self simplified.
	simple isSum 
		ifTrue: 
			[newTerms := simple terms.
			integrals := newTerms collect: [:term | term integrateWRT: variable].
			^(StMSum new)
				terms: integrals;
				yourself]
		ifFalse: [^simple integrateWRT: variable]</body>

<body package="xMath" selector="partialDifferentiateWRT:">partialDifferentiateWRT: variable 
	| derivatives answer |
	derivatives := terms collect: [:term | term partialDifferentiateWRT: variable].
	answer := self class new.
	answer terms: derivatives.
	^answer</body>

<body package="xMath" selector="simplifyUntil:">simplifyUntil: set 
	| newTerms constant term newSize |
	^(set includes: self)
		ifTrue: [self]
		ifFalse: 
			[newTerms := OrderedCollection new.
			constant := 0.0d.
			1 to: terms size
				do: 
					[:i | 
					term := (terms at: i)
								simplifyUntil: set.
					term isConstant
						ifTrue: [constant := constant + term value]
						ifFalse: [newTerms add: term]].
			constant ~= 0 ifTrue: [newTerms addFirst: (StMConstant with: constant)].
			newSize := newTerms size.
			newSize == 0
				ifTrue: [StMConstant with: 0]
				ifFalse: [newSize == 1
						ifTrue: [newTerms at: 1]
						ifFalse: [(self class new) terms: newTerms; yourself]]]</body>

<body package="xMath" selector="value">value
	| answer |
	answer := 0.0d.
	terms do: [:term | answer := answer + term value].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSum</class-id> <category>testing</category>

<body package="xMath" selector="isSum">isSum
	^true</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSum</class-id> <category>CAD</category>

<body package="xMath" selector="cadStringOn:">cadStringOn: aStream 
	| nterms |
	nterms := terms size.
	nterms &gt; 1 ifTrue: [aStream nextPut: $(].
	1 to: nterms
		do: 
			[:i | 
			i &gt; 1 ifTrue: [aStream nextPutAll: ' + '].
			(terms at: i)
				cadStringOn: aStream].
	nterms &gt; 1 ifTrue: [aStream nextPut: $)]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSum</class-id> <category>printing</category>

<body package="xMath" selector="printOn:">printOn: aStream 
	aStream nextPut: $(.
	terms ifNotNil: 
			[terms do: [:term | term printOn: aStream]
				separatedBy: [aStream nextPutAll: ' + ']].
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>basic ops +</category>

<body package="xMath" selector="plusSparseColumn:">plusSparseColumn: aSparseColumn 
	^super plusSparseVector: aSparseColumn</body>

<body package="xMath" selector="times:plusSparseColumn:">times: alpha plusSparseColumn: aSparseColumn 
	^super times: alpha plusSparseVector: aSparseColumn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>ops on self</category>

<body package="xMath" selector="at:putFullColumn:">at: i1 putFullColumn: aFullColumn 
	super at: i1 putFullVector: aFullColumn</body>

<body package="xMath" selector="at:putFullColumn:times:">at: i1 putFullColumn: aFullColumn times: number 
	super
		at: i1
		putFullVector: aFullColumn
		times: number</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>ops on self +</category>

<body package="xMath" selector="at:plusFullColumn:">at: i plusFullColumn: aFullColumn 
	^super at: i plusFullVector: aFullColumn</body>

<body package="xMath" selector="at:plusFullColumn:times:">at: i plusFullColumn: aFullColumn times: aNumber 
	^super
		at: i
		plusFullVector: aFullColumn
		times: aNumber</body>

<body package="xMath" selector="at:plusSparseColumn:">at: i1 plusSparseColumn: aSparseColumn 
	super at: i1 plusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfPlusSparseColumn:">equalSelfPlusSparseColumn: aSparseColumn 
	super equalSelfPlusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfPlusSparseColumn:times:">equalSelfPlusSparseColumn: aSparseColumn times: aNumber 
	super equalSelfPlusSparseVector: aSparseColumn times: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>ops on self -</category>

<body package="xMath" selector="at:minusFullColumn:">at: i minusFullColumn: aFullColumn 
	^super at: i minusFullVector: aFullColumn</body>

<body package="xMath" selector="at:minusFullColumn:times:">at: i minusFullColumn: aFullColumn times: aNumber 
	^super
		at: i
		minusFullVector: aFullColumn
		times: aNumber</body>

<body package="xMath" selector="at:minusSparseColumn:">at: i1 minusSparseColumn: aSparseColumn 
	super at: i1 minusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfMinusSparseColumn:">equalSelfMinusSparseColumn: aSparseColumn 
	super equalSelfMinusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfMinusSparseColumn:times:">equalSelfMinusSparseColumn: aSparseColumn times: aNumber 
	super equalSelfMinusSparseVector: aSparseColumn times: aNumber</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>accessing</category>

<body package="xMath" selector="ncol">ncol
	^1</body>

<body package="xMath" selector="nrow">nrow
	"Answer the number of elements in the full vector or matrix."

	^fullsize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>basic ops -</category>

<body package="xMath" selector="minusSparseColumn:">minusSparseColumn: aSparseColumn 
	^super minusSparseVector: aSparseColumn</body>

<body package="xMath" selector="times:minusSparseColumn:">times: alpha minusSparseColumn: aSparseColumn 
	^super times: alpha minusSparseVector: aSparseColumn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMSparseColumn</class-id> <category>basic ops</category>

<body package="xMath" selector="transpose">transpose
	"Return a row with the same elements."
	"This method is much faster than the obvious way."

	^self copy changeClassToThatOf: (StMSparseRow new: 0)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMDAEIntegrator</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	statistics := IdentityDictionary new.
	integrator := StMStartingBasicDAEIntegrator new.
	integrator system: self</body>

<body package="xMath" selector="initializeGlobally">initializeGlobally
	super initializeGlobally.
	neqn := system neqn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDAEIntegrator</class-id> <category>accessing</category>

<body package="xMath" selector="iterMax">iterMax
	^system iterMax</body>

<body package="xMath" selector="neqn">neqn
	^neqn</body>

<body package="xMath" selector="t:">t: aDouble 
	^system t: aDouble</body>

<body package="xMath" selector="time:">time: aDouble 
	^system time: aDouble</body>

<body package="xMath" selector="tnew:">tnew: aDouble 
	self halt: 'Check if used.'.
	^system tnew: aDouble</body>

<body package="xMath" selector="y">y
	^system y</body>

<body package="xMath" selector="y:">y: aColumn 
	^system y: aColumn</body>

<body package="xMath" selector="ydot">ydot
	^system ydot</body>

<body package="xMath" selector="ydot:">ydot: aColumn 
	^system ydot: aColumn</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMDAEIntegrator</class-id> <category>run</category>

<body package="xMath" selector="checkForDiscontinuity">checkForDiscontinuity
	system checkForDiscontinuity</body>

<body package="xMath" selector="checkForOutputThrough:">checkForOutputThrough: t 
	"Inclusive of t."

	| tlimit thereIsOutput yout ydotout yddotout |
	tlimit := t.
	thereIsOutput := false.
	direction * tend &lt;= (direction * tlimit)
		ifTrue: 
			[integrator continue: false.
			tlimit := tend + (0.1d * direction * hout)].
	[direction * tout &lt;= (direction * tlimit)]
		whileTrue: 
			[thereIsOutput := true.
			yout := integrator yDeriv: 0 at: tout.
			ydotout := integrator yDeriv: 1 at: tout.
			yddotout := integrator yDeriv: 2 at: tout.
			system time: tout.
			system y: yout.
			system ydot: ydotout.
			system yddot: yddotout.
			self preDAEOutput.
			system output.
			tout := tout + (direction * hout)].
	thereIsOutput
		ifTrue: 
			["Reset system to integrator time."
			system time: integrator t.
			system y: integrator y.
			system ydot: integrator ydot.
			self postDAEOutput]</body>

<body package="xMath" selector="fillF:">fillF: col 
	^system fillF: col</body>

<body package="xMath" selector="fillpFpy:">fillpFpy: matrix 
	^system fillpFpy: matrix</body>

<body package="xMath" selector="fillpFpydot:">fillpFpydot: mat 
	^system fillpFpydot: mat</body>

<body package="xMath" selector="fillY:">fillY: aColumn 
	^system fillY: aColumn</body>

<body package="xMath" selector="fillYdot:">fillYdot: aColumn 
	^system fillYdot: aColumn</body>

<body package="xMath" selector="postDAECorrector">postDAECorrector
	system postDAECorrector</body>

<body package="xMath" selector="postDAECorrectorIteration">postDAECorrectorIteration
	system postDAECorrectorIteration</body>

<body package="xMath" selector="postDAEFirstStep">postDAEFirstStep
	system postDAEFirstStep</body>

<body package="xMath" selector="postDAEOutput">postDAEOutput
	system postDAEOutput</body>

<body package="xMath" selector="postDAEPredictor">postDAEPredictor
	system postDAEPredictor</body>

<body package="xMath" selector="postDAEStep">postDAEStep
	system postDAEStep.
	integrator istep &gt; 0 ifTrue: ["Noise make checking at the start unreliable."
		self checkForDiscontinuity].
	self checkForOutputThrough: integrator t</body>

<body package="xMath" selector="postRun">postRun
	system postDAEIntegrator</body>

<body package="xMath" selector="preDAECorrector">preDAECorrector
	system preDAECorrector</body>

<body package="xMath" selector="preDAECorrectorIteration">preDAECorrectorIteration
	system preDAECorrectorIteration</body>

<body package="xMath" selector="preDAEFirstStep">preDAEFirstStep
	system preDAEFirstStep</body>

<body package="xMath" selector="preDAEOutput">preDAEOutput
	system preDAEOutput</body>

<body package="xMath" selector="preDAEPredictor">preDAEPredictor
	system preDAEPredictor</body>

<body package="xMath" selector="preDAEStep">preDAEStep
	system preDAEStep</body>

<body package="xMath" selector="preRun">preRun
	system preDAEIntegrator</body>

<body package="xMath" selector="reportStats">reportStats
	system useDAEStats: statistics</body>

<body package="xMath" selector="suggestSmallerOrAcceptFirstStepSize:">suggestSmallerOrAcceptFirstStepSize: hnew 
	| hnew2 |
	hnew2 := system suggestSmallerOrAcceptFirstStepSize: hnew.
	hnew2 &gt; hmax
		ifTrue: 
			[hnew2 := hmax.
			self logString: #'StM: \Step size is at user specified maximum.'].
	hnew2 &lt; hmin
		ifTrue: 
			[self logString: #'StM: \Step size %1 &lt; %2 user specified minimum.' withArguments: (Array with: hnew2 asFloat printString with: hmin asFloat printString).
			StMTooSmallStepSizeError raiseSignal].
	^hnew2</body>

<body package="xMath" selector="suggestSmallerOrAcceptStepSize:">suggestSmallerOrAcceptStepSize: hnew 
	| hnew2 |
	hnew2 := system suggestSmallerOrAcceptStepSize: hnew.
	hnew2 &gt; hmax
		ifTrue: 
			[hnew2 := hmax.
			self logString: #'StM: \Step size is at user specified maximum.'].
	hnew2 &lt; hmin
		ifTrue: 
			[self logString: #'StM: \Step size %1 &lt; %2 user specified minimum.' withArguments: (Array with: hnew2 asFloat printString with: hmin asFloat printString).
			StMTooSmallStepSizeError raiseSignal].
	^hnew2</body>

<body package="xMath" selector="updateForDAECorrector">updateForDAECorrector
	system updateForDAECorrector</body>

<body package="xMath" selector="useDAEStepStats:">useDAEStepStats: stats 
	system useDAEStepStats: stats</body>

<body package="xMath" selector="useTrialStepStats:">useTrialStepStats: stats 
	system useDAETrialStepStats: stats</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullVector class</class-id> <category>instance creation</category>

<body package="xMath" selector="ofOrdinalsSize:">ofOrdinalsSize: n 
	"aVector filled with 1 to n in order."

	^(super new: n) fillWithOrdinals</body>

<body package="xMath" selector="with:with:with1:">with: firstObject with: secondObject with1: thirdObject 
	"For debugging only"

	| newCollection length |
	newCollection := self new: 3.
	newCollection at: 1 put: firstObject.
	newCollection at: 2 put: secondObject.
	newCollection at: 3 put: thirdObject.
	firstObject isReal 
		ifTrue: 
			[length := newCollection length.
			length = 1 ifTrue: [self halt]].
	^newCollection</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>accessing</category>

<body package="xMath" selector="normalized">normalized
	| answer |
	answer := self copy.
	answer normalizeSelf.
	^answer</body>

<body package="xMath" selector="numberOfElements">numberOfElements
	"Borrowed from size."

	&lt;primitive: 62&gt;
	^self basicSize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>testing</category>

<body package="xMath" selector="iMax">iMax
	"Answer the index of the largest element."

	| answer iMax |
	answer := self at: 1.
	iMax := 1.
	2 to: self size
		do: 
			[:i | 
			| dum |
			dum := self at: i.
			dum &gt; answer
				ifTrue: 
					[answer := dum.
					iMax := i]].
	^iMax</body>

<body package="xMath" selector="iMin">iMin
	"Answer the index of the smallest element."

	| answer iMin |
	answer := self at: 1.
	iMin := 1.
	2 to: self size
		do: 
			[:i | 
			| dum |
			dum := self at: i.
			dum &lt; answer
				ifTrue: 
					[answer := dum.
					iMin := i]].
	^iMin</body>

<body package="xMath" selector="isDecreasing">isDecreasing
	"Test if elements are monotonically decreasing."

	^self isDecreasingIfExceptionsAreLessThan: Number zero</body>

<body package="xMath" selector="isDecreasingIfExceptionsAreLessThan:">isDecreasingIfExceptionsAreLessThan: tol 
	"Test if elements are decreasing."
	"Ok if spoilers are less than tol."

	| next |
	next := self at: 1.
	2 to: self size do: [:i | 
			| previous |
			previous := next.
			next := self at: i.
			next &lt; previous ifFalse: [next - previous &lt; tol ifFalse: [^false]]].
	^true</body>

<body package="xMath" selector="isIncreasing">isIncreasing
	"Test if elements are monotonically increasing."

	^self isIncreasingIfExceptionsAreLessThan: Number zero</body>

<body package="xMath" selector="isIncreasingIfExceptionsAreLessThan:">isIncreasingIfExceptionsAreLessThan: tol 
	"Test if elements are increasing."
	"Ok if spoilers are less than tol."

	| next |
	next := self at: 1.
	2 to: self size do: [:i | 
			| previous |
			previous := next.
			next := self at: i.
			next &gt; previous ifFalse: [previous - next &lt; tol ifFalse: [^false]]].
	^true</body>

<body package="xMath" selector="validateElements">validateElements
	"Check that all elements are real numbers."

	1 to: self size do: [:i | (self at: i) isReal ifFalse: [self error: 'StM: Elements of Vector should be real numbers.']]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>norms</category>

<body package="xMath" selector="normL:">normL: number 
	^(self sumOfElementsRaisedTo: number)
		raisedTo: number reciprocal</body>

<body package="xMath" selector="rootMeanSquareWeighted:">rootMeanSquareWeighted: weights 
	"Note that the vector is scaled by the weights before the rms."

	| n vector |
	n := self size.
	vector := self class new: n.
	1 to: n do: [:i | vector at: i put: (self at: i)
				* (weights at: i)].
	^vector rootMeanSquare</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>basic ops</category>

<body package="xMath" selector="cross:">cross: aVector 
	| a1 a2 a3 b1 b2 b3 answer |
	a1 := self at: 1.
	a2 := self at: 2.
	a3 := self at: 3.
	b1 := aVector at: 1.
	b2 := aVector at: 2.
	b3 := aVector at: 3.
	answer := self class new: 3.
	answer at: 1 put: a2 * b3 - (a3 * b2).
	answer at: 2 put: a3 * b1 - (a1 * b3).
	answer at: 3 put: a1 * b2 - (a2 * b1).
	^answer</body>

<body package="xMath" selector="minusFullVector:">minusFullVector: aFullVector 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				- (aFullVector at: i)].
	^answer</body>

<body package="xMath" selector="minusFullVector:times:">minusFullVector: aFullVector times: number 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				- ((aFullVector at: i)
						* number)].
	^answer</body>

<body package="xMath" selector="minusNumber:">minusNumber: aNumber 
	"Minus aNumber from each element."
	"Answer new vector."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				- aNumber].
	^answer</body>

<body package="xMath" selector="plusFullVector:">plusFullVector: aFullVector 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				+ (aFullVector at: i)].
	^answer</body>

<body package="xMath" selector="plusFullVector:times:">plusFullVector: aFullVector times: number 
	"No checking for speed. Assumes correct dimensions and type."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				+ ((aFullVector at: i)
						* number)].
	^answer</body>

<body package="xMath" selector="plusNumber:">plusNumber: aNumber 
	"Plus aNumber from each element."
	"Answer new vector."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				+ aNumber].
	^answer</body>

<body package="xMath" selector="scaledWith:forRows:to:">scaledWith: scalingVector forRows: i1 to: i2 
	"Return self scaled with scaling vector."

	i1 to: i2 do: [:i | self at: i put: (self at: i)
				* (scalingVector at: i)]</body>

<body package="xMath" selector="tildeMatrix">tildeMatrix
	"tildeMatrix is related to angular velocity and cross product."

	self size == 3
		ifTrue: 
			[| tilde c1 c2 c3 |
			tilde := StMFullMatrix new: 3 by: 3.
			c1 := self at: 1.
			c2 := self at: 2.
			c3 := self at: 3.
			tilde at: 1 and: 1 put: 0.0d.
			tilde at: 2 and: 2 put: 0.0d.
			tilde at: 3 and: 3 put: 0.0d.
			tilde at: 2 and: 3 put: 0.0d - c1.
			tilde at: 1 and: 3 put: c2.
			tilde at: 1 and: 2 put: 0.0d - c3.
			tilde at: 2 and: 1 put: c3.
			tilde at: 3 and: 1 put: 0.0d - c2.
			tilde at: 3 and: 2 put: c1.
			^tilde]
		ifFalse: [self error: 'Column is not of dimension 3.']</body>

<body package="xMath" selector="times:">times: aNumber 
	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* aNumber].
	^answer</body>

<body package="xMath" selector="times:minusFullVector:">times: alpha minusFullVector: aFullVector 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* alpha - (aFullVector at: i)].
	^answer</body>

<body package="xMath" selector="times:minusFullVector:times:">times: beta minusFullVector: aFullVector times: alpha 
	"a*alpha + b*beta = b*beta + a*alpha."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* beta - ((aFullVector at: i)
					* alpha)].
	^answer</body>

<body package="xMath" selector="times:plusFullVector:">times: alpha plusFullVector: aFullVector 
	"a*alpha + b."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* alpha + (aFullVector at: i)].
	^answer</body>

<body package="xMath" selector="times:plusFullVector:times:">times: beta plusFullVector: aFullVector times: alpha 
	"a*alpha + b*beta = b*beta + a*alpha."
	"Assume all checking of validity of this operation has been done."
	"Just evaluate quickly."

	| n answer |
	n := self size.
	answer := self class new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)
				* beta + ((aFullVector at: i)
					* alpha)].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>ops on self</category>

<body package="xMath" selector="at:minusFullVector:">at: i1 minusFullVector: aFullVector 
	| iOffset i |
	iOffset := i1 - 1.
	1 to: aFullVector size
		do: 
			[:ii | 
			i := iOffset + ii.
			self at: i put: (self at: i)
					- (aFullVector at: ii)]</body>

<body package="xMath" selector="at:minusFullVector:times:">at: i1 minusFullVector: aFullVector times: aNumber 
	| iOffset i |
	iOffset := i1 - 1.
	1 to: aFullVector size
		do: 
			[:ii | 
			i := iOffset + ii.
			self at: i put: (self at: i)
					- ((aFullVector at: ii)
							* aNumber)]</body>

<body package="xMath" selector="at:minusNumber:">at: i minusNumber: aNumber 
	self at: i put: (self at: i) - aNumber</body>

<body package="xMath" selector="at:plusFullVector:">at: i1 plusFullVector: aFullVector 
	| iOffset i |
	iOffset := i1 - 1.
	1 to: aFullVector size
		do: 
			[:ii | 
			i := iOffset + ii.
			self at: i put: (self at: i)
					+ (aFullVector at: ii)]</body>

<body package="xMath" selector="at:plusFullVector:times:">at: i1 plusFullVector: aFullVector times: aNumber 
	| iOffset i |
	iOffset := i1 - 1.
	1 to: aFullVector size
		do: 
			[:ii | 
			i := iOffset + ii.
			self at: i put: (self at: i)
					+ ((aFullVector at: ii)
							* aNumber)]</body>

<body package="xMath" selector="at:plusNumber:">at: i plusNumber: aNumber 
	self at: i put: (self at: i) + aNumber</body>

<body package="xMath" selector="at:putFullVector:">at: i1 putFullVector: aFullVector 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii put: (aFullVector at: ii)]</body>

<body package="xMath" selector="at:putFullVector:times:">at: i1 putFullVector: aFullVector times: number 
	| iOffset |
	iOffset := i1 - 1.
	1 to: aFullVector size do: [:ii | self at: iOffset + ii put: (aFullVector at: ii)
				* number]</body>

<body package="xMath" selector="at:times:">at: i times: aNumber 
	^self at: i put: (self at: i)
			* aNumber</body>

<body package="xMath" selector="equalFullVector:">equalFullVector: aFullVector 
	1 to: self size do: [:i | self at: i put: (aFullVector at: i)]</body>

<body package="xMath" selector="equalFullVector:at:">equalFullVector: aFullVector at: ii1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (aFullVector at: iiOffset + i)]</body>

<body package="xMath" selector="equalFullVector:times:">equalFullVector: aFullVector times: aNumber 
	1 to: self size do: [:i | self at: i put: (aFullVector at: i)
				* aNumber]</body>

<body package="xMath" selector="equalSelfMinusFullVector:">equalSelfMinusFullVector: aFullVector 
	1 to: self size do: [:i | self at: i put: (self at: i)
				- (aFullVector at: i)]</body>

<body package="xMath" selector="equalSelfMinusFullVector:at:">equalSelfMinusFullVector: aFullVector at: ii1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (self at: i)
				- (aFullVector at: iiOffset + i)]</body>

<body package="xMath" selector="equalSelfMinusFullVector:times:">equalSelfMinusFullVector: aFullVector times: aNumber 
	1 to: self size do: [:i | self at: i put: (self at: i)
				- ((aFullVector at: i)
						* aNumber)]</body>

<body package="xMath" selector="equalSelfMinusSparseVector:">equalSelfMinusSparseVector: aSparseVector 
	aSparseVector keysAndValuesDo: [:i :value | self at: i put: (self at: i)
				- value]</body>

<body package="xMath" selector="equalSelfMinusSparseVector:times:">equalSelfMinusSparseVector: aSparseVector times: aNumber 
	aSparseVector keysAndValuesDo: [:i :value | self at: i put: (self at: i)
				- (value * aNumber)]</body>

<body package="xMath" selector="equalSelfPlusFullVector:">equalSelfPlusFullVector: aFullVector 
	1 to: self size do: [:i | self at: i put: (self at: i)
				+ (aFullVector at: i)]</body>

<body package="xMath" selector="equalSelfPlusFullVector:at:">equalSelfPlusFullVector: aFullVector at: ii1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (self at: i)
				+ (aFullVector at: iiOffset + i)]</body>

<body package="xMath" selector="equalSelfPlusFullVector:times:">equalSelfPlusFullVector: aFullVector times: aNumber 
	1 to: self size do: [:i | self at: i put: (self at: i)
				+ ((aFullVector at: i)
						* aNumber)]</body>

<body package="xMath" selector="equalSelfPlusSparseVector:">equalSelfPlusSparseVector: aSparseVector 
	aSparseVector keysAndValuesDo: [:i :value | self at: i put: (self at: i)
				+ value]</body>

<body package="xMath" selector="equalSelfPlusSparseVector:times:">equalSelfPlusSparseVector: aSparseVector times: aNumber 
	aSparseVector keysAndValuesDo: [:i :value | self at: i put: (self at: i)
				+ (value * aNumber)]</body>

<body package="xMath" selector="equalSelfTimes:minusFullVector:times:">equalSelfTimes: alpha minusFullVector: aFullVector times: beta 
	1 to: self size do: [:i | self at: i put: (self at: i)
				* alpha - ((aFullVector at: i)
					* beta)]</body>

<body package="xMath" selector="equalSelfTimes:plusFullVector:times:">equalSelfTimes: alpha plusFullVector: aFullVector times: beta 
	1 to: self size do: [:i | self at: i put: (self at: i)
				* alpha + ((aFullVector at: i)
					* beta)]</body>

<body package="xMath" selector="fillWithOrdinals">fillWithOrdinals
	1 to: self size do: [:i | self at: i put: i]</body>

<body package="xMath" selector="normalizeSelf">normalizeSelf
	| length |
	length := self length.
	length = 0 ifTrue: [self error: 'StM: Inappropriate to normalize a null vector.'].
	self magnifySelf: 1.0d / length</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullVector</class-id> <category>printing</category>

<body package="xMath" selector="outputOnFile:">outputOnFile: aString 
	| writeStream aij aijString |
	writeStream := aString asFilename writeStream.
	1 to: self size
		do: 
			[:i | 
			aij := self at: i.
			aij == nil ifTrue: [aij := 0.0d].
			aijString := aij printString.
			aijString last == $d
				ifTrue: [aijString replaceAll: $d with: Character space]
				ifFalse: [aijString replaceAll: $d with: $e].
			writeStream nextPutAll: aijString.
			writeStream cr].
	writeStream flush; close</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullRow class</class-id> <category>accessing</category>

<body package="xMath" selector="veryShortName">veryShortName
	^'Row'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullRow</class-id> <category>accessing</category>

<body package="xMath" selector="ncol">ncol
	"Answer the number of indexable fields in the receiver. This value is the 
	same as the largest legal subscript. Primitive is specified here to override 
	SequenceableCollection size."

	&lt;primitive: 62&gt;
	^self basicSize</body>

<body package="xMath" selector="nrow">nrow
	^1</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullRow</class-id> <category>basic ops</category>

<body package="xMath" selector="minusFullRow:">minusFullRow: aFullRow 
	^super minusFullVector: aFullRow</body>

<body package="xMath" selector="minusFullRow:times:">minusFullRow: aFullRow times: aNumber 
	^super minusFullVector: aFullRow times: aNumber</body>

<body package="xMath" selector="plusFullRow:">plusFullRow: aFullRow 
	^super plusFullVector: aFullRow</body>

<body package="xMath" selector="plusFullRow:times:">plusFullRow: aFullRow times: aNumber 
	^super plusFullVector: aFullRow times: aNumber</body>

<body package="xMath" selector="times:minusFullRow:">times: alpha minusFullRow: aFullRow 
	^super times: alpha minusFullVector: aFullRow</body>

<body package="xMath" selector="times:minusFullRow:times:">times: beta minusFullRow: aFullRow times: alpha 
	^super
		times: beta
		minusFullVector: aFullRow
		times: alpha</body>

<body package="xMath" selector="times:plusFullRow:">times: alpha plusFullRow: aFullRow 
	^super times: alpha plusFullVector: aFullRow</body>

<body package="xMath" selector="times:plusFullRow:times:">times: beta plusFullRow: aFullRow times: alpha 
	^super
		times: beta
		plusFullVector: aFullRow
		times: alpha</body>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	| answer |
	answer := (self at: 1)
				* (aFullColumn at: 1).
	2 to: self ncol do: [:j | answer := answer + ((self at: j)
						* (aFullColumn at: j))].
	^answer</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: aFullMatrix 
	"Similar to inner dot product."

	| answer |
	answer := (aFullMatrix at: 1)
				times: (self at: 1).
	2 to: self ncol do: [:j | answer equalSelfPlusFullRow: (aFullMatrix at: j)
			times: (self at: j)].
	^answer</body>

<body package="xMath" selector="timesFullRow:">timesFullRow: aFullRow 
	self halt: 'Row times: Row is not a valid operation.'</body>

<body package="xMath" selector="timesSparseMatrix:">timesSparseMatrix: aSparseMatrix 
	| answer |
	answer := self class new: aSparseMatrix ncol.
	answer zeroSelf.
	1 to: self ncol do: [:j | answer equalSelfPlusSparseRow: (aSparseMatrix at: j)
			times: (self at: j)].
	^answer</body>

<body package="xMath" selector="timesTransposeFullMatrix:">timesTransposeFullMatrix: aFullMatrix 
	"a*bT = a(1,j)b(k,j)"

	| ncol answer |
	ncol := aFullMatrix nrow.
	answer := StMFullRow new: ncol.
	1 to: ncol do: [:k | answer at: k put: (self dot: (aFullMatrix at: k))].
	^answer</body>

<body package="xMath" selector="timesTransposeSparseMatrix:">timesTransposeSparseMatrix: aSparseMatrix 
	"a*bT = a(1,j)b(k,j)"

	| ncol answer |
	ncol := aSparseMatrix nrow.
	answer := StMFullRow new: ncol.
	1 to: ncol do: [:k | answer at: k put: ((aSparseMatrix at: k)
				dot: self)].
	^answer</body>

<body package="xMath" selector="transpose">transpose
	"Return a row with the same elements."
	"This method is much faster than the obvious way."

	^self shallowCopy changeClassToThatOf: (StMFullColumn new: 0)</body>

<body package="xMath" selector="transposeTimesFullRow:">transposeTimesFullRow: aFullRow 
	"a*b = a(i)b(j)"

	| nrow answer |
	nrow := self ncol.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (aFullRow times: (self at: i))].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullRow</class-id> <category>ops on self</category>

<body package="xMath" selector="at:minusFullRow:">at: i minusFullRow: aFullRow 
	super at: i minusFullVector: aFullRow</body>

<body package="xMath" selector="at:minusFullRow:times:">at: i minusFullRow: aFullRow times: aNumber 
	super
		at: i
		minusFullVector: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:plusFullRow:">at: i plusFullRow: aFullRow 
	super at: i plusFullVector: aFullRow</body>

<body package="xMath" selector="at:plusFullRow:times:">at: i plusFullRow: aFullRow times: aNumber 
	super
		at: i
		plusFullVector: aFullRow
		times: aNumber</body>

<body package="xMath" selector="at:putFullRow:">at: j1 putFullRow: aFullRow 
	super at: j1 putFullVector: aFullRow</body>

<body package="xMath" selector="at:putFullRow:times:">at: j1 putFullRow: aFullRow times: aNumber 
	super
		at: j1
		putFullVector: aFullRow
		times: aNumber</body>

<body package="xMath" selector="equalFullRow:">equalFullRow: aFullRow 
	super equalFullVector: aFullRow</body>

<body package="xMath" selector="equalFullRow:at:">equalFullRow: aFullRow at: j1 
	super equalFullVector: aFullRow at: j1</body>

<body package="xMath" selector="equalFullRow:times:">equalFullRow: aFullRow times: aNumber 
	super equalFullVector: aFullRow times: aNumber</body>

<body package="xMath" selector="equalSelfMinusFullRow:">equalSelfMinusFullRow: aFullRow 
	super equalSelfMinusFullVector: aFullRow</body>

<body package="xMath" selector="equalSelfMinusFullRow:at:">equalSelfMinusFullRow: aFullRow at: jj1 
	super equalSelfMinusFullVector: aFullRow at: jj1</body>

<body package="xMath" selector="equalSelfMinusFullRow:times:">equalSelfMinusFullRow: aFullRow times: aNumber 
	super equalSelfMinusFullVector: aFullRow times: aNumber</body>

<body package="xMath" selector="equalSelfMinusSparseRow:">equalSelfMinusSparseRow: aSparseRow 
	super equalSelfMinusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfMinusSparseRow:times:">equalSelfMinusSparseRow: aSparseRow times: aNumber 
	super equalSelfMinusSparseVector: aSparseRow times: aNumber</body>

<body package="xMath" selector="equalSelfPlusFullRow:">equalSelfPlusFullRow: aFullRow 
	super equalSelfPlusFullVector: aFullRow</body>

<body package="xMath" selector="equalSelfPlusFullRow:at:">equalSelfPlusFullRow: aFullRow at: jj1 
	super equalSelfPlusFullVector: aFullRow at: jj1</body>

<body package="xMath" selector="equalSelfPlusFullRow:times:">equalSelfPlusFullRow: aFullRow times: aNumber 
	super equalSelfPlusFullVector: aFullRow times: aNumber</body>

<body package="xMath" selector="equalSelfPlusSparseRow:">equalSelfPlusSparseRow: aSparseRow 
	super equalSelfPlusSparseVector: aSparseRow</body>

<body package="xMath" selector="equalSelfPlusSparseRow:times:">equalSelfPlusSparseRow: aSparseRow times: aNumber 
	super equalSelfPlusSparseVector: aSparseRow times: aNumber</body>

<body package="xMath" selector="equalSelfTimes:minusFullRow:times:">equalSelfTimes: alpha minusFullRow: aFullRow times: beta 
	super
		equalSelfTimes: alpha
		minusFullVector: aFullRow
		times: beta</body>

<body package="xMath" selector="equalSelfTimes:plusFullRow:times:">equalSelfTimes: alpha plusFullRow: aFullRow times: beta 
	super
		equalSelfTimes: alpha
		plusFullVector: aFullRow
		times: beta</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullRow</class-id> <category>converting</category>

<body package="xMath" selector="asFullColumn">asFullColumn
	^self shallowCopy changeClassToThatOf: (StMFullColumn new: 0)</body>

<body package="xMath" selector="asFullRow">asFullRow
	"Do nothing."

	</body>

<body package="xMath" selector="asSparseRow">asSparseRow
	| ncol answer |
	ncol := self ncol.
	answer := StMSparseRow new: ncol.
	1 to: ncol
		do: 
			[:i | 
			| ai |
			ai := self at: i.
			ai isZero ifFalse: [answer at: i put: ai]].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMCos class</class-id> <category>accessing</category>

<body package="xMath" selector="functionSymbol">functionSymbol
	^'cos'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMCos</class-id> <category>evaluating</category>

<body package="xMath" selector="differentiateWRTx">differentiateWRTx
	^StMNegative with: (StMSin with: x copy)</body>

<body package="xMath" selector="value">value
	^x value cos</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMCos</class-id> <category>printing</category>

<body package="xMath" selector="printFuntionNameOn:">printFuntionNameOn: aStream
	aStream nextPutAll: 'cos'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMStartingBDF</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	iStep := 0.
	order := iStep + 1</body>

<body package="xMath" selector="initializeLocally">initializeLocally
	iStep := 0.
	order := iStep + 1.</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStartingBDF</class-id> <category>accessing</category>

<body package="xMath" selector="iStep:">iStep: integer 
	"iStep is the current step of interest."
	"iStep must increase consecutively."

	| iStepNew |
	iStepNew := iStep + 1.
	iStepNew == integer
		ifTrue: 
			[iStep := iStepNew.
			order := iStep + 1]
		ifFalse: [self error: 'Not appropriate iStep.']</body>

<body package="xMath" selector="order:">order: integer 
	"order is controlled by iStep."

	order == integer ifFalse: [self error: 'iStep and order must be consistent.']</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMStartingBDF</class-id> <category>calc</category>

<body package="xMath" selector="derivative:present:past:presentDerivative:pastDerivative:">derivative: i present: y past: ypast presentDerivative: ydot pastDerivative: ydotpast 
	| series |
	i == 0 ifTrue: [^y copy].
	series := StMArray new: order + 1.
	series at: 1 put: y.
	2 to: order do: [:j | series at: j put: (ypast at: j - 1)].
	series at: order + 1 put: (ydotpast at: order - 1).
	^(operatorMatrix at: i + 1)
		dot: series</body>

<body package="xMath" selector="formSmallerTaylorMatrix">formSmallerTaylorMatrix
	"
	This form is numerically more stable and is prefered over the full Taylor Matrix. 
	For method order 3: 
	|	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1) - q(t)	| 
	|	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2) - q(t)	| 
	|		1		(t2 - t)		(t2 - t)^2/2!	|	|qddd(t)|		|qd(t2) 	| 
	"

	self instanciateSmallerTaylorMatrix.
	1 to: order - 1 do: [:i | self
			formSmallerTaylorRow: i
			withTimeNode: i
			derivative: 0].
	self
		formSmallerTaylorRow: order
		withTimeNode: order - 1
		derivative: 1</body>

<body package="xMath" selector="formTaylorMatrix">formTaylorMatrix
	"
	For method order 3: 
	|	1		0		0				0		|	|q(t)	|	=	|q(t)	| 
	|	1	(t1 - t)	(t1 - t)^2/2!		(t1 - t)^3/3!	|	|qd(t)	|		|q(t1)	| 
	|	1	(t2 - t)	(t2 - t)^2/2!		(t2 - t)^3/3!	|	|qdd(t)	|		|q(t2)	| 
	|	0		1		(t2 - t)		(t2 - t)^2/2!	|	|qddd(t)|		|qd(t2)	| 
	"

	self instanciateTaylorMatrix.
	self formDegenerateTaylorRow: 1.
	2 to: order do: [:i | self
			formTaylorRow: i
			withTimeNode: i - 1
			derivative: 0].
	self
		formTaylorRow: order + 1
		withTimeNode: order - 1
		derivative: 1</body>
</methods>


<methods>
<class-id>Core.SmallInteger</class-id> <category>StMath</category>

<body package="xMath" selector="a123ToXYZ">a123ToXYZ
	(self &lt; 1 or: [self &gt; 3]) 
		ifTrue: [self error: 'Valid for 1, 2, or 3 only.'].
	^String with: (self - 1 + $X asInteger) asCharacter</body>

<body package="xMath" selector="a123Toxyz">a123Toxyz
	(self &lt; 1 or: [self &gt; 3]) 
		ifTrue: [self error: 'Valid for 1, 2, or 3 only.'].
	^String with: (self - 1 + $x asInteger) asCharacter</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixSolver3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^true</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id> <category>accessing</category>

<body package="xMath" selector="colOrder">colOrder
	^colOrder</body>

<body package="xMath" selector="millisecondsToRun">millisecondsToRun
	^millisecondsToRun</body>

<body package="xMath" selector="pivotValues">pivotValues
	^pivotValues</body>

<body package="xMath" selector="rhsZeroElement">rhsZeroElement
	| rhs1 |
	rhs1 := rightHandSideB at: 1.
	^rhs1 isSequenceable
		ifTrue: [rhs1 zeroCopy]
		ifFalse: [0.0d]</body>

<body package="xMath" selector="rowOrder">rowOrder
	^rowOrder</body>

<body package="xMath" selector="singularPivotTolerance:">singularPivotTolerance: double 
	singularPivotTolerance := double asDouble</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id> <category>scaling</category>

<body package="xMath" selector="findScalingsForRows:to:">findScalingsForRows: i1 to: i2 
	"Row element * scaling &lt;= 1.0."

	| maxRowElement |
	rowScalings := StMFullColumn new: m.
	i1 to: i2
		do: 
			[:i | 
			maxRowElement := (matrixA at: i) maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			rowScalings at: i put: maxRowElement reciprocal]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Matrices consist of rows of elements."
	"Row pivoting is actually carried out."
	"Column pivoting is done in-place."

	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id> <category>solution</category>

<body package="xMath" selector="basicSolve:with:saveOriginal:">basicSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	self subclassResponsibility</body>

<body package="xMath" selector="postSolve">postSolve
	self subclassResponsibility</body>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	self subclassResponsibility</body>

<body package="xMath" selector="solve:with:saveOriginal:">solve: aMatrix with: aVector saveOriginal: saveOriginal 
	self
		timedSolve: aMatrix
		with: aVector
		saveOriginal: saveOriginal.
	millisecondsToRun &gt; 500 ifTrue: [ObjectMemory garbageCollect].
	^answerX</body>

<body package="xMath" selector="timedSolve:with:saveOriginal:">timedSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	millisecondsToRun := nil.
	millisecondsToRun := Time millisecondsToRun: [self
					basicSolve: aMatrix
					with: aVector
					saveOriginal: saveOriginal].
	"Transcript cr; show: millisecondsToRun printString."
	^answerX</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixSolver3</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	super initialize.
	singularPivotTolerance := StMMachineAccuracy OfDoubleTimesFour</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixGaussElimination3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixGaussElimination3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"DU is upper triangular with nonzero and arbitrary diagonals."

	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixGaussElimination3</class-id> <category>solution</category>

<body package="xMath" selector="basicSolve:with:saveOriginal:">basicSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	| debug |
	debug := false.
	debug 
		ifTrue: 
			[aMatrix outputCSV: 'debugst.csv'.
			aVector appendCSV: 'debugst.csv'].
	self 
		preSolve: aMatrix
		with: aVector
		saveOriginal: saveOriginal.
	debug ifTrue: [matrixA appendCSV: 'debugst.csv'].
	1 to: m
		do: 
			[:p | 
			self doPivoting: p.
			self forwardEliminateWithPivot: p].
	self backSubstituteIntoDU.
	self postSolve.
	debug ifTrue: [answerX appendCSV: 'debugst.csv'].
	^answerX</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMat3</class-id> <category>forward elimination</category>

<body package="xMath" selector="privateIndicesOfNonZerosInPivotRow:withoutKey:">privateIndicesOfNonZerosInPivotRow: pivotRow withoutKey: discardKey 
	"pivotRow is aStMSparseRow."

	| count index key |
	count := 0.
	index := 1.
	markowitzPivotRowCount := pivotRow tally - 1.
	privateIndicesOfNonZerosInPivotRow setIndices.
	[count &lt; markowitzPivotRowCount]
		whileTrue: 
			[key := pivotRow basicAt: index.
			key == nil ifFalse: [key == discardKey
					ifFalse: 
						[count := count + 1.
						privateIndicesOfNonZerosInPivotRow add: index]].
			index := index + 1]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatFullPv3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatFullPv3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Used by Gauss Elimination only."
	"Do full pivoting."
	"Swap rows but keep columns in place."
	"The elements below the diagonal are removed column by column."

	| max pivotRow pivotCol rowi rowiValues nNonZeros count index jj aij mag jp |
	max := 0.0d.
	pivotRow := p.
	pivotCol := p.
	p to: n do: [:j | (rowPositionsOfNonZerosInColumns at: (colOrder at: j)) setIndices].
	p to: m do: [:i | 
			rowi := matrixA at: i.
			rowiValues := rowi valueArray.
			nNonZeros := rowi tally.
			count := 0.
			index := 1.
			[count &lt; nNonZeros]
				whileTrue: 
					[jj := rowi basicAt: index.
					jj == nil
						ifFalse: 
							[count := count + 1.
							(rowPositionsOfNonZerosInColumns at: jj) add: i.
							aij := rowiValues at: index.
							mag := aij.
							mag &lt; 0 ifTrue: [mag := 0.0d - mag].
							mag &gt; max
								ifTrue: 
									[max := mag.
									pivotRow := i.
									pivotCol := positionsOfOriginalCols at: jj]].
					index := index + 1]].
	p == pivotRow
		ifFalse: 
			[matrixA swap: p with: pivotRow.
			rightHandSideB swap: p with: pivotRow.
			rowOrder swap: p with: pivotRow].
	p == pivotCol
		ifFalse: 
			[colOrder swap: p with: pivotCol.
			positionsOfOriginalCols at: (colOrder at: p)
				put: p.
			positionsOfOriginalCols at: (colOrder at: pivotCol)
				put: pivotCol].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal].
	jp := colOrder at: p.
	rowPositionsOfNonZerosInPivotColumn := rowPositionsOfNonZerosInColumns at: jp.
	rowPositionsOfNonZerosInPivotColumn first == p ifTrue: [rowPositionsOfNonZerosInPivotColumn removeFirst].
	markowitzPivotColCount := rowPositionsOfNonZerosInPivotColumn size</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatFullPv3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	"
	app is pivot. 
	i &gt; p , j &gt; p 
	aip is eliminated. 
	apj can cause fill-in. 
	Columns are in place. 
	"
	"rightHandSideB may be multidimensional."

	| jp rowp app bp rowi aip jIndex jj apj rowpValues i |
	jp := colOrder at: p.
	rowp := matrixA at: p.
	rowpValues := rowp valueArray.
	app := rowp at: jp.
	bp := rightHandSideB at: p.
	self privateIndicesOfNonZerosInPivotRow: rowp withoutKey: jp.
	1 to: markowitzPivotColCount
		do: 
			[:idum | 
			i := rowPositionsOfNonZerosInPivotColumn at: idum.
			rowi := matrixA at: i.
			aip := rowi removeKey: jp.
			aip == nil
				ifFalse: 
					[| factor |
					factor := aip / app.
					1 to: markowitzPivotRowCount
						do: 
							[:index | 
							jIndex := privateIndicesOfNonZerosInPivotRow at: index.
							jj := rowp basicAt: jIndex.
							apj := rowpValues at: jIndex.
							rowi at: jj minusNumber: factor * apj].
					rightHandSideB at: i put: (rightHandSideB at: i)
							- (bp * factor)]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatFullPv3</class-id> <category>solution</category>

<body package="xMath" selector="postSolve">postSolve
	"Do nothing because column pivoting is done in-place."
	"Column pivoting is recorded but not carried out."</body>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	"A conditioned copy of aMatrix is solved."

	| rowi maxRowElement |
	(m == aMatrix nrow and: [n == aMatrix ncol]) 
		ifFalse: 
			[m := aMatrix nrow.
			n := aMatrix ncol.
			matrixA := StMSparseMatrix new: m.
			pivotValues := StMFullColumn new: m.
			rowOrder := StMArray new: m.
			colOrder := StMArray new: m.
			positionsOfOriginalCols := StMArray new: m.
			privateIndicesOfNonZerosInPivotRow := OrderedCollection new.
			rowPositionsOfNonZerosInColumns := StMArray new: n.
			1 to: n
				do: [:j | rowPositionsOfNonZerosInColumns at: j put: OrderedCollection new]].
	rightHandSideB := saveOriginal ifTrue: [aVector copy] ifFalse: [aVector].
	1 to: m
		do: 
			[:i | 
			rowi := (aMatrix at: i) asSparseRow.
			maxRowElement := rowi maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			matrixA at: i
				put: (rowi conditionedWithTol: singularPivotTolerance * maxRowElement).
			rowOrder at: i put: i.
			colOrder at: i put: i.
			positionsOfOriginalCols at: i put: i]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatFullPv3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"Use colOrder to get DU in upper triangular with nonzero diagonals."
	"Formula given by Eqn. 9.26 and 9.27 in Chapra's text 2nd Edition."

	| jn rowi rowiValues count index diagonalFound jj duij j sum duii ji rhsZeroElement |
	answerX := rightHandSideB class new: n.
	jn := colOrder at: n.
	answerX at: jn put: (rightHandSideB at: m)
			/ (matrixA at: m and: jn).
	rhsZeroElement := self rhsZeroElement.
	n - 1
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixA at: i.
			rowiValues := rowi valueArray.
			markowitzPivotRowCount := rowi tally - 1.
			count := 0.
			index := 1.
			sum := rhsZeroElement copy.
			diagonalFound := false.
			[diagonalFound]
				whileFalse: 
					[jj := rowi basicAt: index.
					jj == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							j := positionsOfOriginalCols at: jj.
							j &gt; i
								ifTrue: 
									[count := count + 1.
									sum := sum + ((answerX at: jj)
													* duij)]
								ifFalse: 
									[diagonalFound := true.
									duii := duij]].
					index := index + 1].
			[count &lt; markowitzPivotRowCount]
				whileTrue: 
					[jj := rowi basicAt: index.
					jj == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							count := count + 1.
							sum := sum + ((answerX at: jj)
											* duij)].
					index := index + 1].
			ji := colOrder at: i.
			answerX at: ji put: (rightHandSideB at: i)
					- sum / duii]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPv3</class-id> <category>solution</category>

<body package="xMath" selector="postSolve">postSolve
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatParPv3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	"rightHandSideB may be multidimensional."

	| rowp app bp rowi aip factor jIndex j apj i rowpValues |
	rowp := matrixA at: p.
	rowpValues := rowp valueArray.
	app := rowp at: p.
	bp := rightHandSideB at: p.
	self privateIndicesOfNonZerosInPivotRow: rowp withoutKey: p.
	1 to: markowitzPivotColCount
		do: 
			[:idum | 
			i := rowPositionsOfNonZerosInPivotColumn at: idum.
			rowi := matrixA at: i.
			aip := rowi removeKey: p.
			factor := aip / app.
			1 to: markowitzPivotRowCount
				do: 
					[:index | 
					jIndex := privateIndicesOfNonZerosInPivotRow at: index.
					j := rowp basicAt: jIndex.
					apj := rowpValues at: jIndex.
					rowi at: j minusNumber: factor * apj].
			rightHandSideB at: i put: (rightHandSideB at: i)
					- (bp * factor)]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatParPv3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"DU is upper triangular with nonzero diagonals."

	| rowi rowiValues count index sum diagonalFound j duij duii rhsZeroElement |
	answerX := rightHandSideB class new: n.
	answerX at: n put: (rightHandSideB at: m)
			/ (matrixA at: m and: n).
	rhsZeroElement := self rhsZeroElement.
	n - 1
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixA at: i.
			rowiValues := rowi valueArray.
			markowitzPivotRowCount := rowi tally - 1.
			count := 0.
			index := 1.
			sum := rhsZeroElement copy.
			diagonalFound := false.
			[diagonalFound]
				whileFalse: 
					[j := rowi basicAt: index.
					j == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							j &gt; i
								ifTrue: 
									[count := count + 1.
									sum := sum + ((answerX at: j)
													* duij)]
								ifFalse: 
									[diagonalFound := true.
									duii := duij]].
					index := index + 1].
			[count &lt; markowitzPivotRowCount]
				whileTrue: 
					[j := rowi basicAt: index.
					j == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							count := count + 1.
							sum := sum + ((answerX at: j)
											* duij)].
					index := index + 1].
			answerX at: i put: (rightHandSideB at: i)
					- sum / duii]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPvMarko3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPvMarko3</class-id> <category>solution</category>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	"Optimized for speed."

	| rowi maxRowElement |
	(m == aMatrix nrow and: [n == aMatrix ncol]) 
		ifFalse: 
			[m := aMatrix nrow.
			n := aMatrix ncol.
			matrixA := StMSparseMatrix new: m.
			rowScalings := StMFullColumn new: m.
			privateIndicesOfNonZerosInPivotRow := OrderedCollection new.
			rowPositionsOfNonZerosInPivotColumn := OrderedCollection new].
	rightHandSideB := saveOriginal ifTrue: [aVector copy] ifFalse: [aVector].
	1 to: m
		do: 
			[:i | 
			rowi := (aMatrix at: i) asSparseRow.
			maxRowElement := rowi maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			rowScalings at: i put: 1.0d / maxRowElement.
			matrixA at: i
				put: (rowi conditionedWithTol: singularPivotTolerance * maxRowElement)]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatParPvMarko3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Search from bottom to top."
	"Check for singular pivot."
	"Do scaling. Do partial pivoting."
	"criterion := mag / (2.0d raisedTo: rowiCount)."

	| lookForFirstNonZeroInPivotCol i rowi aip mag max criterionMax rowPivot criterion |
	rowPositionsOfNonZerosInPivotColumn setIndices.
	lookForFirstNonZeroInPivotCol := true.
	i := m.
	[lookForFirstNonZeroInPivotCol]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifTrue: [i &gt; p ifFalse: [StMSingularMatrixError raiseSignal]]
				ifFalse: 
					[markowitzPivotColCount := 0.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					max := mag.
					criterionMax := mag / (2.0d raisedTo: rowi tally).
					rowPivot := i.
					lookForFirstNonZeroInPivotCol := false].
			i := i - 1].
	[i &gt;= p]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifFalse: 
					[markowitzPivotColCount := markowitzPivotColCount + 1.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					criterion := mag / (2.0d raisedTo: rowi tally).
					criterion &gt; criterionMax
						ifTrue: 
							[max := mag.
							criterionMax := criterion.
							rowPositionsOfNonZerosInPivotColumn add: rowPivot.
							rowPivot := i]
						ifFalse: [rowPositionsOfNonZerosInPivotColumn add: i]].
			i := i - 1].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rightHandSideB swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			aip == nil ifFalse: [rowPositionsOfNonZerosInPivotColumn at: markowitzPivotColCount put: rowPivot]].
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPvMarkoFast3</class-id> <category>solution</category>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	"Optimized for speed."

	| rowi maxRowElement scaling |
	(m == aMatrix nrow and: [n == aMatrix ncol]) 
		ifFalse: 
			[m := aMatrix nrow.
			n := aMatrix ncol.
			matrixA := StMSparseMatrix new: m.
			privateIndicesOfNonZerosInPivotRow := OrderedCollection new.
			rowPositionsOfNonZerosInPivotColumn := OrderedCollection new].
	rightHandSideB := saveOriginal ifTrue: [aVector copy] ifFalse: [aVector].
	1 to: m
		do: 
			[:i | 
			rowi := (aMatrix at: i) asSparseRow.
			maxRowElement := rowi maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			scaling := 1.0d / maxRowElement.
			matrixA at: i
				put: (rowi times: scaling conditionedWithTol: singularPivotTolerance).
			rightHandSideB at: i times: scaling]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatParPvMarkoFast3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Search from bottom to top."
	"Optimized for speed. No check for singular pivot."
	"Do partial pivoting."
	"criterion := mag / (2.0d raisedTo: rowiCount)."
	"Rows are explicitly scaled in preSolve:."
	"Pivot size are nieither checked nor stored."

	| lookForFirstNonZeroInPivotCol i rowi aip criterionMax rowPivot criterion max |
	rowPositionsOfNonZerosInPivotColumn setIndices.
	lookForFirstNonZeroInPivotCol := true.
	i := m.
	[lookForFirstNonZeroInPivotCol]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifTrue: [i &gt; p ifFalse: [StMSingularMatrixError raiseSignal]]
				ifFalse: 
					[markowitzPivotColCount := 0.
					aip &lt; 0 ifTrue: [aip := 0.0d - aip].
					max := aip.
					criterionMax := aip / (2.0d raisedTo: rowi tally).
					rowPivot := i.
					lookForFirstNonZeroInPivotCol := false].
			i := i - 1].
	[i &gt;= p]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifFalse: 
					[markowitzPivotColCount := markowitzPivotColCount + 1.
					aip &lt; 0 ifTrue: [aip := 0.0d - aip].
					criterion := aip / (2.0d raisedTo: rowi tally).
					criterion &gt; criterionMax
						ifTrue: 
							[max := aip.
							criterionMax := criterion.
							rowPositionsOfNonZerosInPivotColumn add: rowPivot.
							rowPivot := i]
						ifFalse: [rowPositionsOfNonZerosInPivotColumn add: i]].
			i := i - 1].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rightHandSideB swap: p with: rowPivot.
			aip == nil ifFalse: [rowPositionsOfNonZerosInPivotColumn at: markowitzPivotColCount put: rowPivot]].
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGEFullMat3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	"Ignore elements below pivot. They should be zeros"
	"rightHandSideB may be multidimensional."

	| rowp app bp rowi aip factor |
	rowp := matrixA at: p.
	app := rowp at: p.
	bp := rightHandSideB at: p.
	p + 1 to: m
		do: 
			[:i | 
			rowi := matrixA at: i.
			aip := rowi at: p.
			aip = 0
				ifFalse: 
					[factor := aip / app.
					p + 1 to: n do: [:j | rowi at: j minusNumber: factor * (rowp at: j)].
					rightHandSideB at: i put: (rightHandSideB at: i)
							- (bp * factor)]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGEFullMat3</class-id> <category>solution</category>

<body package="xMath" selector="postSolve">postSolve
	"Do nothing."</body>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	saveOriginal 
		ifTrue: 
			[matrixA := aMatrix copy asFullMatrix.
			rightHandSideB := aVector copy]
		ifFalse: 
			[matrixA := aMatrix asFullMatrix.
			rightHandSideB := aVector].
	(m == matrixA nrow and: [n == matrixA ncol]) 
		ifFalse: 
			[m := matrixA nrow.
			n := matrixA ncol.
			pivotValues := StMFullColumn new: m.
			rowOrder := StMArray new: m.
			colOrder := StMArray new: n].
	m = n 
		ifTrue: 
			[1 to: m
				do: 
					[:i | 
					rowOrder at: i put: i.
					colOrder at: i put: i]]
		ifFalse: 
			[1 to: m do: [:i | rowOrder at: i put: i].
			1 to: n do: [:j | colOrder at: j put: j]]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGEFullMat3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"DU is upper triangular with nonzero and arbitrary diagonals."

	| rowi sum |
	answerX := rightHandSideB class new: n.
	answerX at: n put: (rightHandSideB at: m)
			/ (matrixA at: m and: n).
	n - 1
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixA at: i.
			sum := (answerX at: n)
						* (rowi at: n).
			i + 1 to: n - 1 do: [:j | sum := sum + ((answerX at: j)
								* (rowi at: j))].
			answerX at: i put: (rightHandSideB at: i)
					- sum / (rowi at: i)]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGEFullMatFullPv3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGEFullMatFullPv3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Do full pivoting."

	| max pivotRow pivotCol rowi aij mag |
	max := 0.
	pivotRow := p.
	pivotCol := p.
	p to: m
		do: 
			[:i | 
			rowi := matrixA at: i.
			p to: n
				do: 
					[:j | 
					aij := rowi at: j.
					aij = 0
						ifFalse: 
							[mag := aij.
							mag &lt; 0 ifTrue: [mag := 0.0d - mag].
							mag &gt; max
								ifTrue: 
									[max := mag.
									pivotRow := i.
									pivotCol := j]]]].
	p == pivotRow
		ifFalse: 
			[matrixA swap: p with: pivotRow.
			rightHandSideB swap: p with: pivotRow.
			rowOrder swap: p with: pivotRow].
	p == pivotCol
		ifFalse: 
			[matrixA do: [:row | row swap: p with: pivotCol].
			colOrder swap: p with: pivotCol].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGEFullMatFullPv3</class-id> <category>solution</category>

<body package="xMath" selector="applyColOrderOnAnswerX">applyColOrderOnAnswerX
	| answer |
	answer := answerX class new: n.
	1 to: n do: [:i | answer at: (colOrder at: i) put: (answerX at: i)].
	answerX := answer</body>

<body package="xMath" selector="postSolve">postSolve
	self applyColOrderOnAnswerX.
	super postSolve</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPvPrecise3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGESpMatParPvPrecise3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Search from bottom to top."
	"Use scaling vector and partial pivoting with actual swapping of rows."
	"Check for singular pivot."
	"Criterion is largest pivot in column."

	| max rowPivot aip mag lookForFirstNonZeroInPivotCol i |
	rowPositionsOfNonZerosInPivotColumn setIndices.
	lookForFirstNonZeroInPivotCol := true.
	i := m.
	[lookForFirstNonZeroInPivotCol]
		whileTrue: 
			[aip := (matrixA at: i)
						at: p.
			aip == nil
				ifTrue: [i &gt; p ifFalse: [StMSingularMatrixError raiseSignal]]
				ifFalse: 
					[markowitzPivotColCount := 0.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					max := mag.
					rowPivot := i.
					lookForFirstNonZeroInPivotCol := false].
			i := i - 1].
	[i &gt;= p]
		whileTrue: 
			[aip := (matrixA at: i)
						at: p.
			aip == nil
				ifFalse: 
					[markowitzPivotColCount := markowitzPivotColCount + 1.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					mag &gt; max
						ifTrue: 
							[max := mag.
							rowPositionsOfNonZerosInPivotColumn add: rowPivot.
							rowPivot := i]
						ifFalse: [rowPositionsOfNonZerosInPivotColumn add: i]].
			i := i - 1].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rightHandSideB swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot.
			aip == nil ifFalse: [rowPositionsOfNonZerosInPivotColumn at: markowitzPivotColCount put: rowPivot]].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGESpMatParPvPrecise3</class-id> <category>solution</category>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	"A conditioned copy of aMatrix is solved."

	| rowi maxRowElement |
	(m == aMatrix nrow and: [n == aMatrix ncol]) 
		ifFalse: 
			[m := aMatrix nrow.
			n := aMatrix ncol.
			matrixA := StMSparseMatrix new: m.
			rowScalings := StMFullColumn new: m.
			pivotValues := StMFullColumn new: m.
			rowOrder := StMArray new: m.
			privateIndicesOfNonZerosInPivotRow := OrderedCollection new.
			rowPositionsOfNonZerosInPivotColumn := OrderedCollection new].
	rightHandSideB := saveOriginal ifTrue: [aVector copy] ifFalse: [aVector].
	1 to: m
		do: 
			[:i | 
			rowi := (aMatrix at: i) asSparseRow.
			maxRowElement := rowi maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			rowScalings at: i put: 1.0d / maxRowElement.
			matrixA at: i
				put: (rowi conditionedWithTol: singularPivotTolerance * maxRowElement).
			rowOrder at: i put: i]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGEFullMatParPv3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGEFullMatParPv3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Use scalings. Do row pivoting."

	| app max rowPivot aip mag |
	app := (matrixA at: p) at: p.
	max := app * (rowScalings at: p).
	max &lt; 0 ifTrue: [max := 0.0d - max].
	rowPivot := p.
	p + 1 to: m
		do: 
			[:i | 
			aip := (matrixA at: i) at: p.
			aip = 0 
				ifFalse: 
					[mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					mag &gt; max 
						ifTrue: 
							[max := mag.
							rowPivot := i]]].
	p == rowPivot 
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rightHandSideB swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMGEFullMatParPv3</class-id> <category>solution</category>

<body package="xMath" selector="postSolve">postSolve
	"Do nothing."</body>

<body package="xMath" selector="preSolve:with:saveOriginal:">preSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	super
		preSolve: aMatrix
		with: aVector
		saveOriginal: saveOriginal.
	(rowScalings == nil or: [rowScalings size ~= m])
		ifTrue: [self findScalingsForRows: 1 to: m]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixDecomposition3</class-id> <category>back substitution</category>

<body package="xMath" selector="applyRowOrderOnRightHandSideB">applyRowOrderOnRightHandSideB
	| answer |
	answer := rightHandSideB class new: m.
	1 to: m do: [:i | answer at: i put: (rightHandSideB at: (rowOrder at: i))].
	rightHandSideB := answer</body>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"aD is a diagonal matrix."
	"aU is upper triangular with the ones in the diagonal omitted."

	self subclassResponsibility</body>

<body package="xMath" selector="backSubstituteIntoU">backSubstituteIntoU
	"U is upper triangular with ones in the diagonal."

	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixDecomposition3</class-id> <category>forward substitution</category>

<body package="xMath" selector="forwardSubstituteIntoL">forwardSubstituteIntoL
	"aL is lower triangular with the ones in the diagonal omitted."

	self subclassResponsibility</body>

<body package="xMath" selector="forwardSubstituteIntoLD">forwardSubstituteIntoLD
	"LD is lower triangular with nonzero and arbitrary diagonals."

	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMMatrixDecomposition3</class-id> <category>solution</category>

<body package="xMath" selector="basicSolve:with:saveOriginal:">basicSolve: aMatrix with: aVector saveOriginal: saveOriginal 
	self decompose: aMatrix saveOriginal: saveOriginal.
	^self forAndBackSub: aVector saveOriginal: saveOriginal</body>

<body package="xMath" selector="postSolve">postSolve
	"Do nothing."</body>

<body package="xMath" selector="preSolve:saveOriginal:">preSolve: aMatrix saveOriginal: saveOriginal 
	matrixA := saveOriginal 
				ifTrue: [aMatrix copy asFullMatrix]
				ifFalse: [aMatrix asFullMatrix].
	(m == matrixA nrow and: [n == matrixA ncol]) 
		ifFalse: 
			[m := matrixA nrow.
			n := matrixA ncol.
			pivotValues := StMFullColumn new: m.
			rowOrder := StMArray new: m.
			colOrder := StMArray new: n].
	m = n 
		ifTrue: 
			[1 to: m
				do: 
					[:i | 
					rowOrder at: i put: i.
					colOrder at: i put: i]]
		ifFalse: 
			[1 to: m do: [:i | rowOrder at: i put: i].
			1 to: n do: [:j | colOrder at: j put: j]].
	(rowScalings == nil or: [rowScalings size ~= m]) 
		ifTrue: [self findScalingsForRows: 1 to: m]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixCroutDecomposition3</class-id> <category>solution</category>

<body package="xMath" selector="decompose:saveOriginal:">decompose: aMatrix saveOriginal: saveOriginal 
	self preSolve: aMatrix saveOriginal: saveOriginal.
	1 to: m
		do: 
			[:p | 
			self formLij: p.
			self doPivoting: p.
			self formUij: p]</body>

<body package="xMath" selector="forAndBackSub:saveOriginal:">forAndBackSub: aVector saveOriginal: saveOriginal 
	rightHandSideB := saveOriginal
				ifTrue: [aVector copy]
				ifFalse: [aVector].
	self applyRowOrderOnRightHandSideB.
	self forwardSubstituteIntoLD.
	self backSubstituteIntoU.
	^answerX</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMCroutFullMat3</class-id> <category>forward substitution</category>

<body package="xMath" selector="forwardSubstituteIntoLD">forwardSubstituteIntoLD
	"LD is lower triangular with nonzero and arbitrary diagonals."

	| vectorc rowi sum rhsZeroElement |
	vectorc := rightHandSideB class new: n.
	rhsZeroElement := self rhsZeroElement.
	1 to: n
		do: 
			[:i | 
			rowi := matrixA at: i.
			sum := rhsZeroElement copy.
			1 to: i - 1 do: [:j | sum := (rowi at: j)
							* (vectorc at: j) + sum].
			vectorc at: i put: (rightHandSideB at: i)
					- sum / (rowi at: i)].
	^rightHandSideB := vectorc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMCroutFullMat3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoU">backSubstituteIntoU
	"U is upper triangular with ones in the diagonal."

	| rowi sum rhsZeroElement |
	answerX := rightHandSideB class new: n.
	rhsZeroElement := self rhsZeroElement.
	n
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixA at: i.
			sum := rhsZeroElement copy.
			i + 1 to: n do: [:j | sum := (rowi at: j)
							* (answerX at: j) + sum].
			answerX at: i put: (rightHandSideB at: i)
					- sum]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMCroutFullMat3</class-id> <category>solution</category>

<body package="xMath" selector="formLij:">formLij: p 
	| sum rowi |
	p to: m
		do: 
			[:i | 
			sum := 0.0d.
			rowi := matrixA at: i.
			1 to: p - 1 do: [:k | sum := (rowi at: k)
							* (matrixA at: k and: p) + sum].
			rowi at: p minusNumber: sum]</body>

<body package="xMath" selector="formUij:">formUij: p 
	| rowp lpp sum upj |
	rowp := matrixA at: p.
	lpp := rowp at: p.
	p + 1 to: n
		do: 
			[:j | 
			sum := 0.0d.
			1 to: p - 1 do: [:k | sum := (rowp at: k)
							* (matrixA at: k and: j) + sum].
			upj := (rowp at: j)
						- sum / lpp.
			rowp at: j put: upj]</body>

<body package="xMath" selector="inverse:">inverse: aMatrix 
	"ForAndBackSub be optimized for the identity matrix."

	| matrixAinverse |
	self decompose: aMatrix.
	rightHandSideB := StMFullColumn new: m.
	matrixAinverse := StMFullMatrix new: m by: n.
	1 to: n
		do: 
			[:j | 
			rightHandSideB zeroSelf.
			rightHandSideB at: j put: 1.0d.
			self forAndBackSubNoSave: rightHandSideB.
			matrixAinverse at: 1 and: j putFullColumn: answerX].
	^matrixAinverse</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMCroutFullMatParPv3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMCroutFullMatParPv3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Use scalings. Do row pivoting."

	| app max rowPivot aip mag |
	app := (matrixA at: p)
				at: p.
	max := app * (rowScalings at: p).
	max &lt; 0 ifTrue: [max := 0.0d - max].
	rowPivot := p.
	p + 1 to: m
		do: 
			[:i | 
			aip := (matrixA at: i)
						at: p.
			aip = 0
				ifFalse: 
					[mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					mag &gt; max
						ifTrue: 
							[max := mag.
							rowPivot := i]]].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMMatrixLDU3</class-id> <category>solution</category>

<body package="xMath" selector="decompose:saveOriginal:">decompose: aMatrix saveOriginal: saveOriginal 
	self preSolve: aMatrix saveOriginal: saveOriginal.
	1 to: m
		do: 
			[:p | 
			self doPivoting: p.
			self forwardEliminateWithPivot: p]</body>

<body package="xMath" selector="forAndBackSub:saveOriginal:">forAndBackSub: aVector saveOriginal: saveOriginal 
	rightHandSideB := saveOriginal
				ifTrue: [aVector copy]
				ifFalse: [aVector].
	self applyRowOrderOnRightHandSideB.
	self forwardSubstituteIntoL.
	self backSubstituteIntoDU.
	^answerX</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUSpMat3</class-id> <category>solution</category>

<body package="xMath" selector="preSolve:saveOriginal:">preSolve: aMatrix saveOriginal: saveOriginal 
	"A conditioned copy of aMatrix is solved."

	| rowi maxRowElement |
	(m == aMatrix nrow and: [n == aMatrix ncol]) 
		ifFalse: 
			[m := aMatrix nrow.
			n := aMatrix ncol.
			matrixA := StMSparseMatrix new: m.
			matrixL := StMSparseMatrix new: m by: n.
			matrixD := StMDiagonalMatrix new: m.
			matrixU := StMSparseMatrix new: m by: n.
			rowScalings := StMFullColumn new: m.
			pivotValues := StMFullColumn new: m.
			rowOrder := StMArray new: m.
			privateIndicesOfNonZerosInPivotRow := OrderedCollection new.
			rowPositionsOfNonZerosInPivotColumn := OrderedCollection new].
	1 to: m
		do: 
			[:i | 
			rowi := (aMatrix at: i) asSparseRow.
			maxRowElement := rowi maxElement.
			maxRowElement &gt; 0 ifFalse: [StMSingularMatrixError raiseSignal].
			rowScalings at: i put: 1.0d / maxRowElement.
			matrixA at: i
				put: (rowi conditionedWithTol: singularPivotTolerance * maxRowElement).
			rowOrder at: i put: i]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUSpMat3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	| rowp app rowi aip factor jIndex j apj i rowpValues rowUp |
	rowp := matrixA at: p.
	rowpValues := rowp valueArray.
	app := rowp at: p.
	self privateIndicesOfNonZerosInPivotRow: rowp withoutKey: p.
	1 to: markowitzPivotColCount
		do: 
			[:idum | 
			i := rowPositionsOfNonZerosInPivotColumn at: idum.
			rowi := matrixA at: i.
			aip := rowi removeKey: p.
			factor := aip / app.
			matrixL
				at: i
				and: p
				put: factor.
			1 to: markowitzPivotRowCount
				do: 
					[:index | 
					jIndex := privateIndicesOfNonZerosInPivotRow at: index.
					j := rowp basicAt: jIndex.
					apj := rowpValues at: jIndex.
					rowi at: j minusNumber: factor * apj]].
	matrixD at: p put: app.
	rowUp := matrixU at: p.
	1 to: markowitzPivotRowCount
		do: 
			[:index | 
			jIndex := privateIndicesOfNonZerosInPivotRow at: index.
			j := rowp basicAt: jIndex.
			apj := rowpValues at: jIndex.
			rowUp at: j put: apj / app]</body>

<body package="xMath" selector="privateIndicesOfNonZerosInPivotRow:withoutKey:">privateIndicesOfNonZerosInPivotRow: pivotRow withoutKey: discardKey 
	"pivotRow is aStMSparseRow."

	| count index key |
	count := 0.
	index := 1.
	markowitzPivotRowCount := pivotRow tally - 1.
	privateIndicesOfNonZerosInPivotRow setIndices.
	[count &lt; markowitzPivotRowCount]
		whileTrue: 
			[key := pivotRow basicAt: index.
			key == nil ifFalse: [key == discardKey
					ifFalse: 
						[count := count + 1.
						privateIndicesOfNonZerosInPivotRow add: index]].
			index := index + 1]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUSpMat3</class-id> <category>forward substitution</category>

<body package="xMath" selector="forwardSubstituteIntoL">forwardSubstituteIntoL
	"aL is lower triangular with the ones in the diagonal omitted."

	| vectorc rowi rowiValues count index sum j duij rhsZeroElement |
	vectorc := rightHandSideB class new: n.
	vectorc at: 1 put: (rightHandSideB at: 1).
	rhsZeroElement := self rhsZeroElement.
	2 to: n
		do: 
			[:i | 
			rowi := matrixL at: i.
			rowiValues := rowi valueArray.
			markowitzPivotRowCount := rowi tally.
			count := 0.
			index := 1.
			sum := rhsZeroElement copy.
			[count &lt; markowitzPivotRowCount]
				whileTrue: 
					[j := rowi basicAt: index.
					j == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							count := count + 1.
							sum := sum + ((vectorc at: j)
											* duij)].
					index := index + 1].
			vectorc at: i put: (rightHandSideB at: i)
					- sum].
	^rightHandSideB := vectorc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUSpMat3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"aD is a diagonal matrix."
	"aU is upper triangular with the ones in the diagonal omitted."

	| rowi rowiValues count index sum j duij rhsZeroElement |
	1 to: m do: [:i | rightHandSideB at: i put: (rightHandSideB at: i)
				/ (matrixD at: i)].
	answerX := rightHandSideB class new: n.
	answerX at: n put: (rightHandSideB at: n).
	rhsZeroElement := self rhsZeroElement.
	n - 1
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixU at: i.
			rowiValues := rowi valueArray.
			markowitzPivotRowCount := rowi tally.
			count := 0.
			index := 1.
			sum := rhsZeroElement copy.
			[count &lt; markowitzPivotRowCount]
				whileTrue: 
					[j := rowi basicAt: index.
					j == nil
						ifFalse: 
							[duij := rowiValues basicAt: index.
							count := count + 1.
							sum := sum + ((answerX at: j)
											* duij)].
					index := index + 1].
			answerX at: i put: (rightHandSideB at: i)
					- sum]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUFullMat3</class-id> <category>solution</category>

<body package="xMath" selector="inverse:saveOriginal:">inverse: aMatrix saveOriginal: saveOriginal 
	"ForAndBackSub be optimized for the identity matrix."

	| matrixAinverse |
	self decompose: aMatrix saveOriginal: saveOriginal.
	rightHandSideB := StMFullColumn new: m.
	matrixAinverse := StMFullMatrix new: m by: n.
	1 to: n
		do: 
			[:j | 
			rightHandSideB zeroSelf.
			rightHandSideB at: j put: 1.0d.
			self forAndBackSub: rightHandSideB saveOriginal: saveOriginal.
			matrixAinverse
				at: 1
				and: j
				putFullColumn: answerX].
	^matrixAinverse</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUFullMat3</class-id> <category>forward substitution</category>

<body package="xMath" selector="forwardSubstituteIntoL">forwardSubstituteIntoL
	"L is lower triangular with nonzero and ones in diagonal."

	| vectorc rowi sum rhsZeroElement |
	vectorc := rightHandSideB class new: n.
	rhsZeroElement := self rhsZeroElement.
	1 to: n
		do: 
			[:i | 
			rowi := matrixA at: i.
			sum := rhsZeroElement copy.
			1 to: i - 1 do: [:j | sum := (rowi at: j)
							* (vectorc at: j) + sum].
			vectorc at: i put: (rightHandSideB at: i)
					- sum].
	^rightHandSideB := vectorc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUFullMat3</class-id> <category>back substitution</category>

<body package="xMath" selector="backSubstituteIntoDU">backSubstituteIntoDU
	"DU is upper triangular with nonzero and arbitrary diagonals."

	| rowi sum |
	answerX := rightHandSideB class new: n.
	answerX at: n put: (rightHandSideB at: m)
			/ (matrixA at: m and: n).
	n - 1
		to: 1
		by: -1
		do: 
			[:i | 
			rowi := matrixA at: i.
			sum := (answerX at: n)
						* (rowi at: n).
			i + 1 to: n - 1 do: [:j | sum := sum + ((answerX at: j)
								* (rowi at: j))].
			answerX at: i put: (rightHandSideB at: i)
					- sum / (rowi at: i)]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUFullMatParPv3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUFullMatParPv3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Use scalings. Do row pivoting."

	| app max rowPivot aip mag |
	app := (matrixA at: p)
				at: p.
	max := app * (rowScalings at: p).
	max &lt; 0 ifTrue: [max := 0.0d - max].
	rowPivot := p.
	p + 1 to: m
		do: 
			[:i | 
			aip := (matrixA at: i)
						at: p.
			aip = 0
				ifFalse: 
					[mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					mag &gt; max
						ifTrue: 
							[max := mag.
							rowPivot := i]]].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMLDUFullMatParPv3</class-id> <category>forward elimination</category>

<body package="xMath" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	"Save factors in lower triangle for LU decomposition."

	| rowp app rowi aip factor |
	rowp := matrixA at: p.
	app := rowp at: p.
	p + 1 to: m
		do: 
			[:i | 
			rowi := matrixA at: i.
			aip := rowi at: p.
			factor := aip / app.
			rowi at: p put: factor.
			factor = 0 ifFalse: [p + 1 to: n do: [:j | rowi at: j minusNumber: factor * (rowp at: j)]]]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUSpMatParPvPrecise3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUSpMatParPvPrecise3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Search from bottom to top."
	"Do scaling and partial pivoting with actual swapping of rows."
	"Check for singular pivot."

	| max rowPivot aip mag lookForFirstNonZeroInPivotCol i |
	rowPositionsOfNonZerosInPivotColumn setIndices.
	lookForFirstNonZeroInPivotCol := true.
	i := m.
	[lookForFirstNonZeroInPivotCol]
		whileTrue: 
			[aip := (matrixA at: i)
						at: p.
			aip == nil
				ifTrue: [i &gt; p ifFalse: [StMSingularMatrixError raiseSignal]]
				ifFalse: 
					[markowitzPivotColCount := 0.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					max := mag.
					rowPivot := i.
					lookForFirstNonZeroInPivotCol := false].
			i := i - 1].
	[i &gt;= p]
		whileTrue: 
			[aip := (matrixA at: i)
						at: p.
			aip == nil
				ifFalse: 
					[markowitzPivotColCount := markowitzPivotColCount + 1.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					mag &gt; max
						ifTrue: 
							[max := mag.
							rowPositionsOfNonZerosInPivotColumn add: rowPivot.
							rowPivot := i]
						ifFalse: [rowPositionsOfNonZerosInPivotColumn add: i]].
			i := i - 1].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot.
			matrixL swap: p with: rowPivot.
			aip == nil ifFalse: [rowPositionsOfNonZerosInPivotColumn at: markowitzPivotColCount put: rowPivot]].
	pivotValues at: p put: max.
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUSpMatParPvMarko3 class</class-id> <category>testing</category>

<body package="xMath" selector="isAbstractClass">isAbstractClass
	^false</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMLDUSpMatParPvMarko3</class-id> <category>pivoting</category>

<body package="xMath" selector="doPivoting:">doPivoting: p 
	"Search from bottom to top."
	"Check for singular pivot."
	"Do scaling. Do partial pivoting."
	"criterion := mag / (2.0d raisedTo: rowiCount)."

	| lookForFirstNonZeroInPivotCol i rowi aip mag max criterionMax rowPivot criterion |
	rowPositionsOfNonZerosInPivotColumn setIndices.
	lookForFirstNonZeroInPivotCol := true.
	i := m.
	[lookForFirstNonZeroInPivotCol]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifTrue: [i &gt; p ifFalse: [StMSingularMatrixError raiseSignal]]
				ifFalse: 
					[markowitzPivotColCount := 0.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					max := mag.
					criterionMax := mag / (2.0d raisedTo: rowi tally).
					rowPivot := i.
					lookForFirstNonZeroInPivotCol := false].
			i := i - 1].
	[i &gt;= p]
		whileTrue: 
			[rowi := matrixA at: i.
			aip := rowi at: p.
			aip == nil
				ifFalse: 
					[markowitzPivotColCount := markowitzPivotColCount + 1.
					mag := aip * (rowScalings at: i).
					mag &lt; 0 ifTrue: [mag := 0.0d - mag].
					criterion := mag / (2.0d raisedTo: rowi tally).
					criterion &gt; criterionMax
						ifTrue: 
							[max := mag.
							criterionMax := criterion.
							rowPositionsOfNonZerosInPivotColumn add: rowPivot.
							rowPivot := i]
						ifFalse: [rowPositionsOfNonZerosInPivotColumn add: i]].
			i := i - 1].
	p == rowPivot
		ifFalse: 
			[matrixA swap: p with: rowPivot.
			rowScalings swap: p with: rowPivot.
			rowOrder swap: p with: rowPivot.
			matrixL swap: p with: rowPivot.
			aip == nil ifFalse: [rowPositionsOfNonZerosInPivotColumn at: markowitzPivotColCount put: rowPivot]].
	max &lt; singularPivotTolerance ifTrue: [StMSingularMatrixError raiseSignal]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullColumn class</class-id> <category>accessing</category>

<body package="xMath" selector="veryShortName">veryShortName
	^'Col'</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn class</class-id> <category>instance creation</category>

<body package="xMath" selector="fromCollection:aBlock:">fromCollection: aCollection aBlock: aBlock 
	| size aFullColumn |
	size := aCollection size.
	aFullColumn := self new: size.
	1 to: size
		do: [:i | aFullColumn at: i put: (aBlock value: (aCollection at: i))].
	^aFullColumn</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>accessing</category>

<body package="xMath" selector="ncol">ncol
	^1</body>

<body package="xMath" selector="nrow">nrow
	"Answer the number of indexable fields in the receiver. This value is the 
	same as the largest legal subscript. Primitive is specified here to override 
	SequenceableCollection size."

	&lt;primitive: 62&gt;
	^self basicSize</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>basic ops</category>

<body package="xMath" selector="minusFullColumn:">minusFullColumn: aFullColumn 
	^super minusFullVector: aFullColumn</body>

<body package="xMath" selector="minusFullColumn:times:">minusFullColumn: aFullColumn times: aNumber 
	^super minusFullVector: aFullColumn times: aNumber</body>

<body package="xMath" selector="plusFullColumn:">plusFullColumn: aFullColumn 
	^super plusFullVector: aFullColumn</body>

<body package="xMath" selector="plusFullColumn:times:">plusFullColumn: aFullColumn times: aNumber 
	^super plusFullVector: aFullColumn times: aNumber</body>

<body package="xMath" selector="times:minusFullColumn:">times: beta minusFullColumn: aFullColumn 
	^super times: beta minusFullVector: aFullColumn</body>

<body package="xMath" selector="times:minusFullColumn:times:">times: beta minusFullColumn: aFullColumn times: alpha 
	^super
		times: beta
		minusFullVector: aFullColumn
		times: alpha</body>

<body package="xMath" selector="times:plusFullColumn:">times: alpha plusFullColumn: aFullColumn 
	^super times: alpha plusFullVector: aFullColumn</body>

<body package="xMath" selector="times:plusFullColumn:times:">times: beta plusFullColumn: aFullColumn times: alpha 
	^super
		times: beta
		plusFullVector: aFullColumn
		times: alpha</body>

<body package="xMath" selector="timesFullColumn:">timesFullColumn: aFullColumn 
	self halt: 'Column times: Column is not a valid operation.'</body>

<body package="xMath" selector="timesFullMatrix:">timesFullMatrix: aFullMatrix 
	"a*b = a(i)b(1,j)"

	^aFullMatrix nrow == 1
		ifTrue: [self timesFullRow: (aFullMatrix at: 1)]
		ifFalse: [self error: 'StM: Incompatible row size.']</body>

<body package="xMath" selector="timesFullRow:">timesFullRow: aFullRow 
	"a*b = a(i)b(j)"

	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (aFullRow times: (self at: i))].
	^answer</body>

<body package="xMath" selector="timesFullRow:times:">timesFullRow: aFullRow times: double 
	"a*b*scalar = a(i)b(j)*scalar"

	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow.
	1 to: nrow
		do: [:i | answer at: i put: (aFullRow times: double * (self at: i)) asFullRow].
	^answer</body>

<body package="xMath" selector="timesSparseMatrix:">timesSparseMatrix: aSparseMatrix 
	"a*b = a(i)b(1,j)"

	^aSparseMatrix nrow == 1
		ifTrue: [self timesSparseRow: (aSparseMatrix at: 1)]
		ifFalse: [self error: 'StM: Incompatible row size.']</body>

<body package="xMath" selector="timesSparseRow:">timesSparseRow: aSparseRow 
	"a*b = a(i)b(j)"

	| nrow answer |
	nrow := self nrow.
	answer := StMSparseMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (aSparseRow times: (self at: i))].
	^answer</body>

<body package="xMath" selector="timesSparseRow:times:">timesSparseRow: aSparseRow times: double 
	"a*b*scalar = a(i)b(j)*scalar"

	| nrow answer |
	nrow := self nrow.
	answer := StMSparseMatrix new: nrow.
	1 to: nrow do: [:i | answer at: i put: (aSparseRow times: double * (self at: i))].
	^answer</body>

<body package="xMath" selector="timesTransposeFullColumn:">timesTransposeFullColumn: aFullColumn 
	"a*bT = a(i)b(j)"

	^self timesFullRow: aFullColumn transpose</body>

<body package="xMath" selector="timesTransposeFullMatrix:">timesTransposeFullMatrix: aFullMatrix 
	"a*bT = a(i)b(j,1)"

	^self timesTransposeFullColumn: aFullMatrix asFullColumn</body>

<body package="xMath" selector="timesTransposeSparseColumn:">timesTransposeSparseColumn: aSparseColumn 
	"a*bT = a(i)b(j)"

	^self timesSparseRow: aSparseColumn transpose</body>

<body package="xMath" selector="timesTransposeSparseMatrix:">timesTransposeSparseMatrix: aSparseMatrix 
	"a*bT = a(i)b(j,1)"

	^self timesTransposeSparseColumn: aSparseMatrix asSparseColumn</body>

<body package="xMath" selector="transpose">transpose
	"Return a row with the same elements."
	"This method is much faster than the obvious way."

	^self shallowCopy changeClassToThatOf: (StMFullRow new: 0)</body>

<body package="xMath" selector="transposeTimesFullColumn:">transposeTimesFullColumn: aFullColumn 
	"colT*col = row*col."

	^self dot: aFullColumn</body>

<body package="xMath" selector="transposeTimesFullMatrix:">transposeTimesFullMatrix: aFullMatrix 
	^self transpose timesFullMatrix: aFullMatrix</body>

<body package="xMath" selector="transposeTimesSparseMatrix:">transposeTimesSparseMatrix: aSparseMatrix 
	^self transpose timesSparseMatrix: aSparseMatrix</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>ops on self</category>

<body package="xMath" selector="at:minusFullColumn:">at: i minusFullColumn: aFullColumn 
	super at: i minusFullVector: aFullColumn</body>

<body package="xMath" selector="at:minusFullColumn:times:">at: i minusFullColumn: aFullColumn times: aNumber 
	super
		at: i
		minusFullVector: aFullColumn
		times: aNumber</body>

<body package="xMath" selector="at:plusFullColumn:">at: i plusFullColumn: aFullColumn 
	super at: i plusFullVector: aFullColumn</body>

<body package="xMath" selector="at:plusFullColumn:times:">at: i plusFullColumn: aFullColumn times: aNumber 
	super
		at: i
		plusFullVector: aFullColumn
		times: aNumber</body>

<body package="xMath" selector="at:putFullColumn:">at: i1 putFullColumn: aFullColumn 
	super at: i1 putFullVector: aFullColumn</body>

<body package="xMath" selector="at:putFullColumn:times:">at: i1 putFullColumn: aFullColumn times: aNumber 
	super
		at: i1
		putFullVector: aFullColumn
		times: aNumber</body>

<body package="xMath" selector="equalFullColumn:">equalFullColumn: aFullColumn 
	super equalFullVector: aFullColumn</body>

<body package="xMath" selector="equalFullColumn:at:">equalFullColumn: aFullColumn at: ii1 
	super equalFullVector: aFullColumn at: ii1</body>

<body package="xMath" selector="equalFullColumn:times:">equalFullColumn: aFullColumn times: aNumber 
	super equalFullVector: aFullColumn times: aNumber</body>

<body package="xMath" selector="equalFullMatrix:at:and:">equalFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (aFullMatrix at: iiOffset + i and: jj1)]</body>

<body package="xMath" selector="equalSelfMinusFullColumn:">equalSelfMinusFullColumn: aFullColumn 
	super equalSelfMinusFullVector: aFullColumn</body>

<body package="xMath" selector="equalSelfMinusFullColumn:at:">equalSelfMinusFullColumn: aFullColumn at: ii1 
	super equalSelfMinusFullVector: aFullColumn at: ii1</body>

<body package="xMath" selector="equalSelfMinusFullColumn:times:">equalSelfMinusFullColumn: aFullColumn times: aNumber 
	super equalSelfMinusFullVector: aFullColumn times: aNumber</body>

<body package="xMath" selector="equalSelfMinusFullMatrix:at:and:">equalSelfMinusFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (self at: i)
				- (aFullMatrix at: iiOffset + i and: jj1)]</body>

<body package="xMath" selector="equalSelfMinusSparseColumn:">equalSelfMinusSparseColumn: aSparseColumn 
	super equalSelfMinusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfMinusSparseColumn:times:">equalSelfMinusSparseColumn: aSparseColumn times: aNumber 
	super equalSelfMinusSparseVector: aSparseColumn times: aNumber</body>

<body package="xMath" selector="equalSelfPlusFullColumn:">equalSelfPlusFullColumn: aFullColumn 
	super equalSelfPlusFullVector: aFullColumn</body>

<body package="xMath" selector="equalSelfPlusFullColumn:at:">equalSelfPlusFullColumn: aFullColumn at: ii1 
	super equalSelfPlusFullVector: aFullColumn at: ii1</body>

<body package="xMath" selector="equalSelfPlusFullColumn:times:">equalSelfPlusFullColumn: aFullColumn times: aNumber 
	super equalSelfPlusFullVector: aFullColumn times: aNumber</body>

<body package="xMath" selector="equalSelfPlusFullMatrix:at:and:">equalSelfPlusFullMatrix: aFullMatrix at: ii1 and: jj1 
	| iiOffset |
	iiOffset := ii1 - 1.
	1 to: self size do: [:i | self at: i put: (self at: i)
				+ (aFullMatrix at: iiOffset + i and: jj1)]</body>

<body package="xMath" selector="equalSelfPlusSparseColumn:">equalSelfPlusSparseColumn: aSparseColumn 
	super equalSelfPlusSparseVector: aSparseColumn</body>

<body package="xMath" selector="equalSelfPlusSparseColumn:times:">equalSelfPlusSparseColumn: aSparseColumn times: aNumber 
	super equalSelfPlusSparseVector: aSparseColumn times: aNumber</body>

<body package="xMath" selector="equalSelfTimes:minusFullColumn:times:">equalSelfTimes: alpha minusFullColumn: aFullColumn times: beta 
	super
		equalSelfTimes: alpha
		minusFullVector: aFullColumn
		times: beta</body>

<body package="xMath" selector="equalSelfTimes:plusFullColumn:times:">equalSelfTimes: alpha plusFullColumn: aFullColumn times: beta 
	super
		equalSelfTimes: alpha
		plusFullVector: aFullColumn
		times: beta</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>converting</category>

<body package="xMath" selector="asFullColumn">asFullColumn
	"Do nothing."</body>

<body package="xMath" selector="asFullMatrix">asFullMatrix
	| nrow answer |
	nrow := self nrow.
	answer := StMFullMatrix new: nrow by: 1.
	1 to: nrow do: [:i | (answer at: i)
			at: 1 put: (self at: i)].
	^answer</body>

<body package="xMath" selector="asFullRow">asFullRow
	^self shallowCopy changeClassToThatOf: (StMFullRow new: 0)</body>

<body package="xMath" selector="asZeroColumn">asZeroColumn
	^StMZeroColumn new: self nrow</body>

<body package="xMath" selector="value:">value: x 
	"self is a column of block formulas."
	"Return evaluation at x."

	| nrow answer |
	nrow := self nrow.
	answer := StMFullColumn new: nrow.
	1 to: nrow do: [:i | answer at: i put: ((self at: i)
				value: x)].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>As yet unclassified</category>

<body package="xMath" selector="equal:tol:">equal: aArray tol: tol 
	"Equal to within a box of side 2*tol."

	| n answer i |
	n := self size.
	answer := true.
	i := 1.
	
	[((self at: i) equal: (aArray at: i) tol: tol) ifFalse: [answer := false].
	answer and: 
			[i := i + 1.
			i &lt;= n]] 
			whileTrue.
	^answer</body>

<body package="xMath" selector="equal:tolBox:">equal: aArray tolBox: tol 
	"Equal to within a box of side 2*tol."

	| n answer i |
	n := self size.
	answer := true.
	i := 1.
	
	[((self at: i) equal: (aArray at: i) tol: tol) ifFalse: [answer := false].
	answer and: 
			[i := i + 1.
			i &lt;= n]] 
			whileTrue.
	^answer</body>

<body package="xMath" selector="equal:tolRadius:">equal: aFullColumn tolRadius: tol 
	^(self minusFullColumn: aFullColumn) length &lt;= tol</body>

<body package="xMath" selector="fitSelfInBox:">fitSelfInBox: aBoundingBox 
	aBoundingBox isDefined 
		ifTrue: 
			[aBoundingBox origin: (self min: aBoundingBox minCorner)
				corner: (self max: aBoundingBox maxCorner)]
		ifFalse: [aBoundingBox origin: self copy corner: self copy]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMFullColumn</class-id> <category>CADSM</category>

<body package="xMath" selector="asJun3dPoint">asJun3dPoint
	^Jun3dPoint 
		x: (self at: 1)
		y: (self at: 2)
		z: (self at: 3)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerArray class</class-id> <category>instance creation</category>

<body package="xMath" selector="zero:">zero: n 
	self shouldNotImplement</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerArray</class-id> <category>basic ops</category>

<body package="xMath" selector="transpose">transpose
	"Return a row with the same elements."

	| n answer |
	n := self size.
	answer := StMFullRow new: n.
	1 to: n do: [:i | answer at: i put: (self at: i)].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAnglesDDot class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: angledot 
	| answer |
	answer := super new: 3.
	answer initialize: angledot.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAnglesDDot</class-id> <category>accessing</category>

<body package="xMath" selector="aAddot">aAddot
	^aAddot</body>

<body package="xMath" selector="aEulerAngles">aEulerAngles
	^aEulerAnglesDot aEulerAngles</body>

<body package="xMath" selector="aEulerAnglesDot">aEulerAnglesDot
	^aEulerAnglesDot</body>

<body package="xMath" selector="alpF">alpF
	^alpF</body>

<body package="xMath" selector="alpf">alpf
	^alpf</body>

<body package="xMath" selector="alpF:">alpF: anObject
	alpF := anObject</body>

<body package="xMath" selector="alpf:">alpf: anObject
	^alpf := anObject</body>

<body package="xMath" selector="aTime">aTime
	^aEulerAnglesDot aTime</body>

<body package="xMath" selector="cAddot">cAddot
	^cAddot</body>

<body package="xMath" selector="rotOrder">rotOrder
	^aEulerAnglesDot rotOrder</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDDot</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	| rotOrder cA cAdot |
	aEulerAnglesDot calc.
	rotOrder := aEulerAnglesDot rotOrder.
	cA := aEulerAnglesDot cA.
	cAdot := aEulerAnglesDot cAdot.
	cAddot := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle angleDot angleDDot matAddot |
			axis := rotOrder at: i.
			angle := (aEulerAnglesDot aEulerAngles at: i) value.
			angleDot := (aEulerAnglesDot at: i) value.
			angleDDot := (self at: i) value.
			matAddot := axis == 1 
						ifTrue: 
							[StMFullMatrix 
								rotatex: angle
								rotDot: angleDot
								rotDDot: angleDDot]
						ifFalse: 
							[axis == 2 
								ifTrue: 
									[StMFullMatrix 
										rotatey: angle
										rotDot: angleDot
										rotDDot: angleDDot]
								ifFalse: 
									[axis == 3 
										ifTrue: 
											[StMFullMatrix 
												rotatez: angle
												rotDot: angleDot
												rotDDot: angleDDot]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cAddot at: i put: matAddot].
	aAddot := ((cAddot at: 1) 
				timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cAddot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cA at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAddot at: 3)))</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	| rotOrder cA cAdot aTime |
	aEulerAnglesDot calcSymbolic.
	rotOrder := aEulerAnglesDot rotOrder.
	cA := aEulerAnglesDot cA.
	cAdot := aEulerAnglesDot cAdot.
	cAddot := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle angleDot angleDDot matAddot |
			axis := rotOrder at: i.
			angle := aEulerAnglesDot aEulerAngles at: i.
			angleDot := aEulerAnglesDot at: i.
			angleDDot := self at: i.
			matAddot := axis == 1 
						ifTrue: 
							[StMFullMatrix 
								rotateSymbolicx: angle
								rotDot: angleDot
								rotDDot: angleDDot]
						ifFalse: 
							[axis == 2 
								ifTrue: 
									[StMFullMatrix 
										rotateSymbolicy: angle
										rotDot: angleDot
										rotDDot: angleDDot]
								ifFalse: 
									[axis == 3 
										ifTrue: 
											[StMFullMatrix 
												rotateSymbolicz: angle
												rotDot: angleDot
												rotDDot: angleDDot]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cAddot at: i put: matAddot].
	aAddot := ((cAddot at: 1) 
				timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cAddot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cAdot at: 1) 
							timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cA at: 1) 
							timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cAdot at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAddot at: 3))).
	aTime := self aTime.
	aTime ifNil: 
			[| zero zeroCol |
			zero := 0 asConstant.
			zeroCol := StMFullColumn 
						with: zero
						with: zero
						with: zero.
			alpF := zeroCol.
			alpf := zeroCol]
		ifNotNil: 
			[alpF := aEulerAnglesDot omeF differentiateWRT: aTime.
			alpf := aEulerAnglesDot omef differentiateWRT: aTime]</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDDot</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize:">initialize: angledot 
	aEulerAnglesDot := angledot</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDDot</class-id> <category>basic ops</category>

<body package="xMath" selector="simplified">simplified
	| answer |
	answer := super simplified.
	answer initialize: aEulerAnglesDot.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAngles class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^(super new: 3) initialize</body>

<body package="xMath" selector="symbolic:with:with:">symbolic: firstObject with: secondObject with: thirdObject 
	^self 
		with: firstObject
		with: secondObject
		with: thirdObject</body>

<body package="xMath" selector="with:with:with:">with: firstObject with: secondObject with: thirdObject 
	^(super 
		with: firstObject
		with: secondObject
		with: thirdObject)
		initialize;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAngles</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	rotOrder := Array 
				with: 1
				with: 2
				with: 3</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAngles</class-id> <category>accessing</category>

<body package="xMath" selector="aA">aA
	^aA</body>

<body package="xMath" selector="aTime">aTime
	self do: [:aAngle | aAngle aIndependentVariable ifNotNil: [:aVar | ^aVar]].
	^nil</body>

<body package="xMath" selector="cA">cA
	^cA</body>

<body package="xMath" selector="rotOrder">rotOrder
	^rotOrder</body>

<body package="xMath" selector="rotOrder:">rotOrder: col 
	rotOrder := col</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAngles</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	cA := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle matA |
			axis := rotOrder at: i.
			angle := (self at: i) value.
			matA := axis == 1 
						ifTrue: [StMFullMatrix rotatex: angle]
						ifFalse: 
							[axis == 2 
								ifTrue: [StMFullMatrix rotatey: angle]
								ifFalse: 
									[axis == 3 
										ifTrue: [StMFullMatrix rotatez: angle]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cA at: i put: matA].
	aA := (cA at: 1) timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	cA := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle matA |
			axis := rotOrder at: i.
			angle := self at: i.
			matA := axis == 1 
						ifTrue: [StMFullMatrix rotateSymbolicx: angle]
						ifFalse: 
							[axis == 2 
								ifTrue: [StMFullMatrix rotateSymbolicy: angle]
								ifFalse: 
									[axis == 3 
										ifTrue: [StMFullMatrix rotateSymbolicz: angle]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cA at: i put: matA].
	aA := ((cA at: 1) 
				timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))) simplified</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: var 
	| answer |
	answer := StMEulerAnglesDot with: self.
	1 to: 3
		do: 
			[:i | 
			| angle angleVel |
			angle := self at: i.
			angleVel := (angle differentiateWRT: var) simplified.
			answer at: i put: angleVel].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAnglesDot class</class-id> <category>instance creation</category>

<body package="xMath" selector="with:">with: angle 
	| answer |
	answer := super new: 3.
	answer initialize: angle.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerAnglesDot</class-id> <category>accessing</category>

<body package="xMath" selector="aAdot">aAdot
	^aAdot</body>

<body package="xMath" selector="aEulerAngles">aEulerAngles
	^aEulerAngles</body>

<body package="xMath" selector="aTime">aTime
	^aEulerAngles aTime</body>

<body package="xMath" selector="cA">cA
	^aEulerAngles cA</body>

<body package="xMath" selector="cAdot">cAdot
	^cAdot</body>

<body package="xMath" selector="omeF">omeF
	^omeF</body>

<body package="xMath" selector="omef">omef
	^omef</body>

<body package="xMath" selector="rotOrder">rotOrder
	^aEulerAngles rotOrder</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDot</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	| rotOrder cA |
	aEulerAngles calc.
	rotOrder := aEulerAngles rotOrder.
	cA := aEulerAngles cA.
	cAdot := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle angleDot matAdot |
			axis := rotOrder at: i.
			angle := (aEulerAngles at: i) value.
			angleDot := (self at: i) value.
			matAdot := axis == 1 
						ifTrue: [StMFullMatrix rotatex: angle rotDot: angleDot]
						ifFalse: 
							[axis == 2 
								ifTrue: [StMFullMatrix rotatey: angle rotDot: angleDot]
								ifFalse: 
									[axis == 3 
										ifTrue: [StMFullMatrix rotatez: angle rotDot: angleDot]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cAdot at: i put: matAdot].
	aAdot := ((cAdot at: 1) 
				timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))).
	omeF := ((((cA at: 1) column: 1) times: (self at: 1)) 
				+ ((((cA at: 1) timesFullMatrix: (cA at: 2)) column: 2) times: (self at: 2)) 
					+ ((aEulerAngles aA column: 3) times: (self at: 3))) simplified.
	omef := (aEulerAngles aA transposeTimesFullColumn: omeF) simplified</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	| rotOrder cA |
	aEulerAngles calcSymbolic.
	rotOrder := aEulerAngles rotOrder.
	cA := aEulerAngles cA.
	cAdot := Array new: 3.
	1 to: 3
		do: 
			[:i | 
			| axis angle angleDot matAdot |
			axis := rotOrder at: i.
			angle := aEulerAngles at: i.
			angleDot := self at: i.
			matAdot := axis == 1 
						ifTrue: [StMFullMatrix rotateSymbolicx: angle rotDot: angleDot]
						ifFalse: 
							[axis == 2 
								ifTrue: [StMFullMatrix rotateSymbolicy: angle rotDot: angleDot]
								ifFalse: 
									[axis == 3 
										ifTrue: [StMFullMatrix rotateSymbolicz: angle rotDot: angleDot]
										ifFalse: 
											[self 
												error: 'Euler angle rotation order must be any permutation of 1,2,3 without consecutive repeats.']]].
			cAdot at: i put: matAdot].
	aAdot := ((cAdot at: 1) 
				timesFullMatrix: ((cA at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cAdot at: 2) timesFullMatrix: (cA at: 3))) 
					+ ((cA at: 1) timesFullMatrix: ((cA at: 2) timesFullMatrix: (cAdot at: 3))).
	omeF := ((((cA at: 1) column: 1) times: (self at: 1)) 
				+ ((((cA at: 1) timesFullMatrix: (cA at: 2)) column: 2) times: (self at: 2)) 
					+ ((aEulerAngles aA column: 3) times: (self at: 3))) simplified.
	omef := (aEulerAngles aA transposeTimesFullColumn: omeF) simplified</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: var 
	| answer |
	answer := StMEulerAnglesDDot with: self.
	1 to: 3
		do: 
			[:i | 
			| angleVel angleAcc |
			angleVel := self at: i.
			angleAcc := (angleVel differentiateWRT: var) simplified.
			answer at: i put: angleAcc].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDot</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize:">initialize: angle 
	aEulerAngles := angle</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerAnglesDot</class-id> <category>basic ops</category>

<body package="xMath" selector="simplified">simplified
	| answer |
	answer := super simplified.
	answer initialize: aEulerAngles.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParametersDot class</class-id> <category>instance creation</category>

<body package="xMath" selector="fromqEOp:andOmegaOpO:">fromqEOp: qEOp andOmegaOpO: omeOpO 
	^self new fromqEOp: qEOp andOmegaOpO: omeOpO</body>

<body package="xMath" selector="fromqEOp:andOmegaOpp:">fromqEOp: qEOp andOmegaOpp: omeOpp 
	^self new fromqEOp: qEOp andOmegaOpp: omeOpp</body>

<body package="xMath" selector="new">new
	^(super new: 4) initialize</body>

<body package="xMath" selector="with:">with: aEulerParameters 
	| answer |
	answer := super new: 4.
	answer initialize: aEulerParameters.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParametersDot</class-id> <category>initialize-release</category>

<body package="xMath" selector="fromqEOp:andOmegaOpO:">fromqEOp: qEOp andOmegaOpO: omeOpO 
	| aB |
	qEOp calcABC.
	aB := qEOp aB.
	self equalFullColumn: (aB transposeTimesFullColumn: (omeOpO times: 0.5d)).
	self qE: qEOp.
	self calc</body>

<body package="xMath" selector="fromqEOp:andOmegaOpp:">fromqEOp: qEOp andOmegaOpp: omeOpp 
	| aC |
	qEOp calcABC.
	aC := qEOp aC.
	self equalFullColumn: (aC transposeTimesFullColumn: (omeOpp times: 0.5d)).
	self qE: qEOp.
	self calc</body>

<body package="xMath" selector="initialize">initialize
	aAdot := StMFullMatrix new: 3 by: 3.
	aBdot := StMFullMatrix new: 3 by: 4.
	aCdot := StMFullMatrix new: 3 by: 4.
</body>

<body package="xMath" selector="initialize:">initialize: aEulerParameters 
	self initialize.
	qE := aEulerParameters</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDot</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	qE calc.
	self calcAdotBdotCdot</body>

<body package="xMath" selector="calcAdotBdotCdot">calcAdotBdotCdot
	"aAdot, aBdot and aCdot are all calculated together and only here."

	| aE1dot aE2dot aE3dot aE4dot mE1dot mE2dot mE3dot |
	aE1dot := self at: 1.
	aE2dot := self at: 2.
	aE3dot := self at: 3.
	aE4dot := self at: 4.
	mE1dot := 0.0d - aE1dot.
	mE2dot := 0.0d - aE2dot.
	mE3dot := 0.0d - aE3dot.
	(aBdot at: 1)
		at: 1 put: aE4dot;
		at: 2 put: mE3dot;
		at: 3 put: aE2dot;
		at: 4 put: mE1dot.
	(aBdot at: 2)
		at: 1 put: aE3dot;
		at: 2 put: aE4dot;
		at: 3 put: mE1dot;
		at: 4 put: mE2dot.
	(aBdot at: 3)
		at: 1 put: mE2dot;
		at: 2 put: aE1dot;
		at: 3 put: aE4dot;
		at: 4 put: mE3dot.
	(aCdot at: 1)
		at: 1 put: aE4dot;
		at: 2 put: aE3dot;
		at: 3 put: mE2dot;
		at: 4 put: mE1dot.
	(aCdot at: 2)
		at: 1 put: mE3dot;
		at: 2 put: aE4dot;
		at: 3 put: aE1dot;
		at: 4 put: mE2dot.
	(aCdot at: 3)
		at: 1 put: aE2dot;
		at: 2 put: mE1dot;
		at: 3 put: aE4dot;
		at: 4 put: mE3dot.
	aAdot := (self aB timesTransposeFullMatrix: aCdot) times: 2.0d</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	qE calcSymbolic.
	self calcSymbolicAdotBdotCdot</body>

<body package="xMath" selector="calcSymbolicAdotBdotCdot">calcSymbolicAdotBdotCdot
	"aAdot, aBdot and aCdot are all calculated together and only here."

	| aE1dot aE2dot aE3dot aE4dot mE1dot mE2dot mE3dot |
	aE1dot := self at: 1.
	aE2dot := self at: 2.
	aE3dot := self at: 3.
	aE4dot := self at: 4.
	mE1dot := aE1dot negated.
	mE2dot := aE2dot negated.
	mE3dot := aE3dot negated.
	(aBdot at: 1)
		at: 1 put: aE4dot;
		at: 2 put: mE3dot;
		at: 3 put: aE2dot;
		at: 4 put: mE1dot.
	(aBdot at: 2)
		at: 1 put: aE3dot;
		at: 2 put: aE4dot;
		at: 3 put: mE1dot;
		at: 4 put: mE2dot.
	(aBdot at: 3)
		at: 1 put: mE2dot;
		at: 2 put: aE1dot;
		at: 3 put: aE4dot;
		at: 4 put: mE3dot.
	(aCdot at: 1)
		at: 1 put: aE4dot;
		at: 2 put: aE3dot;
		at: 3 put: mE2dot;
		at: 4 put: mE1dot.
	(aCdot at: 2)
		at: 1 put: mE3dot;
		at: 2 put: aE4dot;
		at: 3 put: aE1dot;
		at: 4 put: mE2dot.
	(aCdot at: 3)
		at: 1 put: aE2dot;
		at: 2 put: mE1dot;
		at: 3 put: aE4dot;
		at: 4 put: mE3dot.
	aAdot := (self aB timesFullMatrix: aCdot transpose) times: 2.0d</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: var 
	| answer |
	answer := StMEulerParametersDDot with: self.
	1 to: 4
		do: 
			[:i | 
			| angleVel angleAcc |
			angleVel := self at: i.
			angleAcc := (angleVel differentiateWRT: var) simplified.
			answer at: i put: angleAcc].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDot</class-id> <category>accessing</category>

<body package="xMath" selector="aA">aA
	^qE aA</body>

<body package="xMath" selector="aAdot">aAdot
	^aAdot</body>

<body package="xMath" selector="aB">aB
	^qE aB</body>

<body package="xMath" selector="aBdot">aBdot
	^aBdot</body>

<body package="xMath" selector="aC">aC
	^qE aC</body>

<body package="xMath" selector="aCdot">aCdot
	^aCdot</body>

<body package="xMath" selector="dAdt">dAdt
	^aAdot</body>

<body package="xMath" selector="omeF">omeF
	^(self aB timesFullColumn: self) times: 2.0d</body>

<body package="xMath" selector="omeOpO">omeOpO
	^(self aB timesFullColumn: self)
		times: 2.0d</body>

<body package="xMath" selector="qE:">qE: eulerParameters 
	qE := eulerParameters</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDot</class-id> <category>ops on self</category>

<body package="xMath" selector="zeroSelf">zeroSelf
	super zeroSelf.
	self calc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDot</class-id> <category>basic ops</category>

<body package="xMath" selector="simplified">simplified
	| answer |
	answer := super simplified.
	answer initialize: qE.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot class</class-id> <category>instance creation</category>

<body package="xMath" selector="fromqEdot:qEddot:">fromqEdot: qEdot qEddot: qEddot 
	^self new fromqEdot: qEdot qEddot: qEddot</body>

<body package="xMath" selector="new">new
	^(super new: 4) initialize</body>

<body package="xMath" selector="with:">with: aEulerParametersDot 
	| answer |
	answer := super new: 4.
	answer initialize: aEulerParametersDot.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot</class-id> <category>accessing</category>

<body package="xMath" selector="aA">aA
	^qEdot aA</body>

<body package="xMath" selector="aAddot">aAddot
	^aAddot</body>

<body package="xMath" selector="aAdot">aAdot
	^qEdot aAdot</body>

<body package="xMath" selector="aB">aB
	^qEdot aB</body>

<body package="xMath" selector="aBddot">aBddot
	^aBddot</body>

<body package="xMath" selector="aBdot">aBdot
	^qEdot aBdot</body>

<body package="xMath" selector="aC">aC
	^qEdot aC</body>

<body package="xMath" selector="aCddot">aCddot
	^aCddot</body>

<body package="xMath" selector="aCdot">aCdot
	^qEdot aCdot</body>

<body package="xMath" selector="alpF">alpF
	^(self aBdot timesFullColumn: qEdot) + (self aB timesFullColumn: self) 
		times: 2.0d</body>

<body package="xMath" selector="alpOpO">alpOpO
	^(self aBdot timesFullColumn: qEdot) + (self aB timesFullColumn: self) 
		times: 2.0d</body>

<body package="xMath" selector="fromqEdot:qEddot:">fromqEdot: aqEdot qEddot: qEddot 
	qEdot := aqEdot.
	1 to: 4 do: [:i | self at: i put: (qEddot at: i)]</body>

<body package="xMath" selector="qEdot:">qEdot: aMbDEulerParametersDot 
	qEdot := aMbDEulerParametersDot</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	qEdot calc.
	self calcAddotBddotCddot</body>

<body package="xMath" selector="calcAddotBddotCddot">calcAddotBddotCddot
	"aAddot, aBddot and aCddot are all calculated together and only here.

	aA := aB*aCT.
	aAdot := aBdot*aCT + aB*aCTdot
	Since  aBdot*aCT = aB*aCTdot (prove by direct evaluation).
	Therefore, aAdot := 2*aBdot*aCT := 2*aB*aCTdot.
	aAddot := 2*aBdot*aCTdot + 2*aB*aCTddot.
	"

	| aE1ddot aE2ddot aE3ddot aE4ddot mE1ddot mE2ddot mE3ddot |
	aE1ddot := self at: 1.
	aE2ddot := self at: 2.
	aE3ddot := self at: 3.
	aE4ddot := self at: 4.
	mE1ddot := 0.0d - aE1ddot.
	mE2ddot := 0.0d - aE2ddot.
	mE3ddot := 0.0d - aE3ddot.
	(aBddot at: 1)
		at: 1 put: aE4ddot;
		at: 2 put: mE3ddot;
		at: 3 put: aE2ddot;
		at: 4 put: mE1ddot.
	(aBddot at: 2)
		at: 1 put: aE3ddot;
		at: 2 put: aE4ddot;
		at: 3 put: mE1ddot;
		at: 4 put: mE2ddot.
	(aBddot at: 3)
		at: 1 put: mE2ddot;
		at: 2 put: aE1ddot;
		at: 3 put: aE4ddot;
		at: 4 put: mE3ddot.
	(aCddot at: 1)
		at: 1 put: aE4ddot;
		at: 2 put: aE3ddot;
		at: 3 put: mE2ddot;
		at: 4 put: mE1ddot.
	(aCddot at: 2)
		at: 1 put: mE3ddot;
		at: 2 put: aE4ddot;
		at: 3 put: aE1ddot;
		at: 4 put: mE2ddot.
	(aCddot at: 3)
		at: 1 put: aE2ddot;
		at: 2 put: mE1ddot;
		at: 3 put: aE4ddot;
		at: 4 put: mE3ddot.
	aAddot := (self aBdot timesTransposeFullMatrix: self aCdot) 
				+ (self aB timesTransposeFullMatrix: aCddot) times: 2.0d</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	qEdot calcSymbolic.
	self calcSymbolicAddotBddotCddot</body>

<body package="xMath" selector="calcSymbolicAddotBddotCddot">calcSymbolicAddotBddotCddot
	"aAddot, aBddot and aCddot are all calculated together and only here.

	aA := aB*aCT.
	aAdot := aBdot*aCT + aB*aCTdot
	Since  aBdot*aCT = aB*aCTdot (prove by direct evaluation).
	Therefore, aAdot := 2*aBdot*aCT := 2*aB*aCTdot.
	aAddot := 2*aBdot*aCTdot + 2*aB*aCTddot.
	"

	| aE1ddot aE2ddot aE3ddot aE4ddot mE1ddot mE2ddot mE3ddot |
	aE1ddot := self at: 1.
	aE2ddot := self at: 2.
	aE3ddot := self at: 3.
	aE4ddot := self at: 4.
	mE1ddot := aE1ddot negated.
	mE2ddot := aE2ddot negated.
	mE3ddot := aE3ddot negated.
	(aBddot at: 1)
		at: 1 put: aE4ddot;
		at: 2 put: mE3ddot;
		at: 3 put: aE2ddot;
		at: 4 put: mE1ddot.
	(aBddot at: 2)
		at: 1 put: aE3ddot;
		at: 2 put: aE4ddot;
		at: 3 put: mE1ddot;
		at: 4 put: mE2ddot.
	(aBddot at: 3)
		at: 1 put: mE2ddot;
		at: 2 put: aE1ddot;
		at: 3 put: aE4ddot;
		at: 4 put: mE3ddot.
	(aCddot at: 1)
		at: 1 put: aE4ddot;
		at: 2 put: aE3ddot;
		at: 3 put: mE2ddot;
		at: 4 put: mE1ddot.
	(aCddot at: 2)
		at: 1 put: mE3ddot;
		at: 2 put: aE4ddot;
		at: 3 put: aE1ddot;
		at: 4 put: mE2ddot.
	(aCddot at: 3)
		at: 1 put: aE2ddot;
		at: 2 put: mE1ddot;
		at: 3 put: aE4ddot;
		at: 4 put: mE3ddot.
	aAddot := (self aBdot timesFullMatrix: self aCdot transpose) 
				+ (self aB timesFullMatrix: aCddot transpose) times: 2.0d</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	aAddot := StMFullMatrix new: 3 by: 3.
	aBddot := StMFullMatrix new: 3 by: 4.
	aCddot := StMFullMatrix new: 3 by: 4</body>

<body package="xMath" selector="initialize:">initialize: aEulerParametersDot 
	self initialize.
	qEdot := aEulerParametersDot</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot</class-id> <category>ops on self</category>

<body package="xMath" selector="zeroSelf">zeroSelf
	super zeroSelf.
	self calc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParametersDDot</class-id> <category>basic ops</category>

<body package="xMath" selector="simplified">simplified
	| answer |
	answer := super simplified.
	answer initialize: qEdot.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParameters class</class-id> <category>instance creation</category>

<body package="xMath" selector="new">new
	^(super new: 4) initialize</body>

<body package="xMath" selector="symbolic:with:with:with:">symbolic: aE1 with: aE2 with: aE3 with: aE4 
	^(self new)
		at: 1 put: aE1;
		at: 2 put: aE2;
		at: 3 put: aE3;
		at: 4 put: aE4;
		calcSymbolic;
		yourself</body>

<body package="xMath" selector="with:with:with:with:">with: aE1 with: aE2 with: aE3 with: aE4 
	^(self new)
		at: 1 put: aE1 asDouble;
		at: 2 put: aE2 asDouble;
		at: 3 put: aE3 asDouble;
		at: 4 put: aE4 asDouble;
		conditionSelf;
		calc;
		yourself</body>

<body package="xMath" selector="withAxis:theta:">withAxis: axis theta: theta 
	^self new withAxis: axis theta: theta</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMEulerParameters</class-id> <category>initialize-release</category>

<body package="xMath" selector="initialize">initialize
	aA := StMFullMatrix new: 3 by: 3.
	aB := StMFullMatrix new: 3 by: 4.
	aC := StMFullMatrix new: 3 by: 4</body>

<body package="xMath" selector="withAxis:theta:">withAxis: axis theta: theta 
	| halfTheta sinHalfTheta cosHalfTheta |
	halfTheta := theta / 2.0d.
	sinHalfTheta := halfTheta sin.
	cosHalfTheta := halfTheta cos.
	self at: 1 putFullVector: axis copy normalizeSelf * sinHalfTheta.
	self at: 4 put: cosHalfTheta.
	self conditionSelf.
	self calc</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParameters</class-id> <category>accessing</category>

<body package="xMath" selector="aA">aA
	^aA</body>

<body package="xMath" selector="aB">aB
	^aB</body>

<body package="xMath" selector="aC">aC
	^aC</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParameters</class-id> <category>calc</category>

<body package="xMath" selector="calc">calc
	self calcABC</body>

<body package="xMath" selector="calc1">calc1
	self calcBC.
	aA := aB timesTransposeFullMatrix: aC</body>

<body package="xMath" selector="calcABC">calcABC
	"aA, aB and aC are all calculated together and only here."

	| aE1 aE2 aE3 aE4 mE1 mE2 mE3 |
	aE1 := self at: 1.
	aE2 := self at: 2.
	aE3 := self at: 3.
	aE4 := self at: 4.
	mE1 := aE1 negated.
	mE2 := aE2 negated.
	mE3 := aE3 negated.
	(aB at: 1) at: 1 put: aE4; at: 2 put: mE3; at: 3 put: aE2; at: 4 put: mE1.
	(aB at: 2) at: 1 put: aE3; at: 2 put: aE4; at: 3 put: mE1; at: 4 put: mE2.
	(aB at: 3) at: 1 put: mE2; at: 2 put: aE1; at: 3 put: aE4; at: 4 put: mE3.
	(aC at: 1) at: 1 put: aE4; at: 2 put: aE3; at: 3 put: mE2; at: 4 put: mE1.
	(aC at: 2) at: 1 put: mE3; at: 2 put: aE4; at: 3 put: aE1; at: 4 put: mE2.
	(aC at: 3) at: 1 put: aE2; at: 2 put: mE1; at: 3 put: aE4; at: 4 put: mE3.
	aA := aB timesTransposeFullMatrix: aC</body>

<body package="xMath" selector="calcBC">calcBC
	"aB and aC are all calculated together and only here."

	| aE1 aE2 aE3 aE4 mE1 mE2 mE3 |
	aE1 := self at: 1.
	aE2 := self at: 2.
	aE3 := self at: 3.
	aE4 := self at: 4.
	mE1 := aE1 negated.
	mE2 := aE2 negated.
	mE3 := aE3 negated.
	(aB at: 1) at: 1 put: aE4; at: 2 put: mE3; at: 3 put: aE2; at: 4 put: mE1.
	(aB at: 2) at: 1 put: aE3; at: 2 put: aE4; at: 3 put: mE1; at: 4 put: mE2.
	(aB at: 3) at: 1 put: mE2; at: 2 put: aE1; at: 3 put: aE4; at: 4 put: mE3.
	(aC at: 1) at: 1 put: aE4; at: 2 put: aE3; at: 3 put: mE2; at: 4 put: mE1.
	(aC at: 2) at: 1 put: mE3; at: 2 put: aE4; at: 3 put: aE1; at: 4 put: mE2.
	(aC at: 3) at: 1 put: aE2; at: 2 put: mE1; at: 3 put: aE4; at: 4 put: mE3.
</body>

<body package="xMath" selector="calcSymbolic">calcSymbolic
	self calc</body>

<body package="xMath" selector="calcSymbolic1">calcSymbolic1
	self calcBC.
	aA := aB timesFullMatrix: aC transpose</body>

<body package="xMath" selector="differentiateWRT:">differentiateWRT: var 
	| answer |
	answer := StMEulerParametersDot with: self.
	1 to: 4
		do: 
			[:i | 
			| angle angleVel |
			angle := self at: i.
			angleVel := (angle differentiateWRT: var) simplified.
			answer at: i put: angleVel].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StMath.StMEulerParameters</class-id> <category>ops on self</category>

<body package="xMath" selector="conditionSelf">conditionSelf
	super conditionSelf.
	self normalizeSelf</body>
</methods>


<initialize>
<class-id>StCAD.StMath.StMMachineAccuracy</class-id>
</initialize>

<initialize>
<class-id>StCAD.StMath.StMDifferenceOperator</class-id>
</initialize>

<initialize>
<class-id>StCAD.StMath.StMSingularMatrixError</class-id>
</initialize>

<initialize>
<class-id>StCAD.StMath.StMIntegrator</class-id>
</initialize>

<initialize>
<class-id>StCAD.StMath.StMUnits</class-id>
</initialize>


</st-source>
