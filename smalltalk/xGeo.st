<?xml version="1.0"?>

<st-source>
<time-stamp>From VisualWorks®, 7.5 of April 16, 2007 on November 17, 2026 at 4:52:37 pm</time-stamp>


<class>
<name>NewEventModel</name>
<environment>StCAD.StGeo</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>eventTable </inst-vars>
<class-inst-vars>eventsTriggered </class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.NewEventModel</class-id>
<body>
	Description: 
	
	NewEventModel tracks event handlers using its own event table instead of the class variable
in Object, as is done with standard Digitalk events.  In this way, we can depend on garbage
collection to clean up events when an object is no longer referenced by anyone.  Without
this approach, you would be forced to send the #release message to all object's when you were
done with them, and efficiency would be compromised.

	Instance Variables:

	eventTable - &lt;IdentityDictionary with key: Symbol and value: KindOf: EvaluableAction&gt;	
		Holds the equivalent of the class variable EventHandlers in Object.

</body>
</comment>

<class>
<name>Exception</name>
<environment>StCAD.StGeo</environment>
<super>Core.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Obsolete</name>
<environment>StCAD.StGeo</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Obsolete classes</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.Obsolete</class-id>
<body>Subclasses are obsolete classes that must be converted when read from BOSS.

Instance Variables:
</body>
</comment>

<class>
<name>GEOSpringDamperForce</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Obsolete</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Obsolete classes</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSelections</name>
<environment>StCAD.StGeo</environment>
<super>Core.OrderedCollection</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOSelections</class-id>
<body>CADSelections stores the selections made by the user. It can intelligently answer the desired item from the selections.

Instance Variables: *Indexed*
</body>
</comment>

<class>
<name>GEOCartesianFrame2</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.NewEventModel</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>refFrame rFfF aAFf rOfO aAOf dependentFrames body </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id>
<body>Cartesian frame system.

Instance Variables:

refFrame	&lt;nil or GEOCartesianFrame&gt;	base frame of current frame.
rFfF	&lt;StMFullColumn&gt;	displacement from base frame origin to current frame origin in base frame components.
aAFf	&lt;StMFullMatrix&gt;	transformation matrix such that {IJK}F := [aAFf] {ijk}f.
rOfO	&lt;StMFullColumn&gt;	displacement from world frame origin to current frame origin in world frame components.
aAOf	&lt;StMFullMatrix&gt;	transformation matrix such that {IJK}O := [aAOf] {ijk}f.
dependentFrames	&lt;IdentitySet&gt;	set of dependent frames.
body	&lt;aObject&gt;	any object associated with the current frame.</body>
</comment>

<class>
<name>NearParallelIntersectionError</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GeometryAsTextParser</name>
<environment>StCAD.StGeo</environment>
<super>Kernel.ExternalLanguageParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>level </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StGeo</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<shared-variable>
<name>NameToGEOdict</name>
<environment>StCAD.StGeo.GeometryAsTextParser</environment>
<private>false</private>
<constant>false</constant>
<category>dictionary</category>
<initializer>StCAD.StGeo.GeometryAsTextParser initialize</initializer>
<attributes>
<package>xGeo</package>
</attributes>
</shared-variable>

<class>
<name>GEOContainedItem</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.NewEventModel</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>container </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOGeneralForce</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Obsolete</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Obsolete classes</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSolidModelingItem</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOWingedEdge</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSolidModelingItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>vertex1 vertex2 face12 face21 edge11 edge12 edge21 edge22 </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOItem</name>
<environment>StCAD.StGeo</environment>
<super>Core.Object</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOMomentsOfVolume</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>m1 mX mY mZ mXX mYY mZZ mXY mXZ mYZ rPcP aJPP aJpp aAPp </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOMomentsOfVolume</class-id>
<body>The volume is defined in the P frame which is usually the part frame.
I am an array of 14 elements containing:

1		vol			integ (1) dV
2		mX			integ (X) dV
3		mY			integ (Y) dV
4		mZ			integ (Z) dV
5		mXX		integ (XX) dV
6		mYY		integ (YY) dV
7		mZZ		integ (ZZ) dV
8		mXY		integ (XY) dV
9		mXZ		integ (XZ) dV
10		mYZ		integ (YZ) dV
11		rPcP		P origin to centroid in P components.
12		aJPP		moment of inertia matrix about P and its axes
13		aJpp		moment of inertia matrix about principal origin and axes
14		aAPp		{IJK}P := [aAPp] {ijk}prin</body>
</comment>

<class>
<name>GEOInertiaMatrixSolver</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>m aJPP aJoo rPoP aAPo aJcmP aJcmPcopy rPcmP aJpp aAPp colOrder </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOInertiaMatrixSolver</class-id>
<body>Refer: Edward Haug's book and 91moment.doc

Define
rIJK = displacement from I to J in K components.

If a body is defined in the frame O.
rOpO := [xOpO yOpO zOpO]T
rOpOTilde := 	|	0 	-z	y	|
				|	z	0	-x	|
				|	-y	x	0	|OpO
Center of mass
rOcmO := integral(rOpO*dmass) / mass
Moment of inertia about the origin O and the frame O axes
aJOO := -integral(rOpOTilde*rOpOTilde*dmass)

New frame o
rOpO := rOoO + aAOo*ropo.
rocmO := rOcmO - rOoO := displacement from o frame origin to center of mass in O components.

From definition
aJOO := aAOo*aJoo*aAOoT - mass*(rOoOTilde*rOoOTilde + rOoOTilde*rocmOTilde + rocmOTilde*rOoOTilde)
Therefore
aJoo := aAOoT*[aJOO + mass*(rOoOTilde*rOoOTilde + rOoOTilde*rocmOTilde + rocmOTilde*rOoOTilde)]*aAOo

aJcmO is the aJ about the cm and the O axes.
This matrix is not valid after the calculation of aJpp.

aJpp is the aJ about the cm and the principal axes.
{IJK}O := [aAOp]{ijk}p
</body>
</comment>

<class>
<name>GEOConstraint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAbsoluteConstraint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOConstraint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFunction</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.CADFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>NoSelectionError</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>NotesEditor</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StDoc.Editor</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoItem </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAnyGraphic</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>refFrame </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Marker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOWEVertex</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSolidModelingItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>point edge </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOWorldFrame2</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCartesianFrame2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSpringDamperTorque</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Obsolete</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Obsolete classes</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORelativeConstraint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOConstraint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markerI markerJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Exception</name>
<environment>CADSM.UI.STEP</environment>
<super>Core.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>FunctionParser</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StMath.SymbolicParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>container geoIJs units </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>ForceFunctionParser</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.FunctionParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFunctionIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoIJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOvrIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOvIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOForceIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAngleIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOWEFace</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSolidModelingItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>edge polyline </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAnimationData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>nframe icurrent istart iend isForward framesPerSecond </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSSdotSddotData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>s sdot sddot </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCurveSSdotSddotData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSSdotSddotData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>curve </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOKineIKineJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>kineI kineJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORelPosVelAccData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>time rFfF aAFf vFfF omeFfF aFfF alpFfF rOfO aAOf vOfO omeOfO aOfO alpOfO </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOForceTorqueData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aFIO aTIO </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFourierTransformData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>f aFx aFy </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPosVelAccData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rOfO aAOf vOfO omeOfO aOfO alpOfO </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTimePosVelAccData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOPosVelAccData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>time </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTimePosVelAccDynData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOTimePosVelAccData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfpf aAfp mass aJpp </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>ForceTorqueItem</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markerI markerJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>ForceTorqueGeneral</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.ForceTorqueItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markerK aFIeKe aTIeKe </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOConstraintSet</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOConstraint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>constraints </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOConstraintSet</class-id>
<body>Composite Pattern: composite is a subclass of component. Hence ConstraintSet is a subclass of Constraint.

Instance Variables:

constraints	&lt;ClassOfVariable&gt;	description of variable's function</body>
</comment>

<class>
<name>GEORotationMatrixConstraintSet</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOConstraintSet</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAnyFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFeatureDecorator</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>feature </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEODormantFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFeatureDecorator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>isCut </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSketchedFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>sketch </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORevolvedFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSketchedFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>angStart angEnd </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAngleIJz</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAngleIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTime</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunction</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>CouplerFunctionParser</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.FunctionParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOrIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSketch</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>graphics </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFunctionIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markerK axisK </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTorqueIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJKi</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOForceIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJKi</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOvIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJKi</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOrIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJKi</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPlane</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCurve</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEquationCurve</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCurve</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfpfEqn </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEllipse</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCurve</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xRadius yRadius </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCircle</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOEllipse</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFilleting</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSolidModel</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSolidModelingItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>vertexs edges faces boundingBox momentsOfVolume </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOProjectionFrame2</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCartesianFrame2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rOPO aAOP aAOPT pixelPerMetre </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOExtrudedFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOSketchedFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>zStart zEnd </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTreeNode</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoItem children displayString </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEOTree</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORectangle</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCurve</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xLength yLength </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>MotionFunctionParser</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.FunctionParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTorqueIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAnyPart</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markers </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPartLike</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyPart</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>featureOrder solidModel </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPart</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOPartLike</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAssembly</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyPart</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>anyParts constraintSets </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSimulationData</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOData</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>errorTolPosKine errorTolAccKine iterMaxPosKine iterMaxAccKine tstart hmin hmax tend hout corAbsTol corRelTol intAbsTol intRelTol iterMaxDyn orderMax translationLimit rotationLimit </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOKineIForceIKineJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOKineIKineJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>forceI </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORelativeConstraintSet</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOConstraintSet</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markerI markerJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEORelativeConstraintSet</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORackPinJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>pitchRadius aConstant </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTranslationalJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOInPlaneJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>offset </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFixedJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPointInPlaneJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOInPlaneJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCVCVJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>coeffRestitution </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPlanarJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOInPlaneJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEONoRotationJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORevoluteJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOLineInPlaneJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOInPlaneJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOParallelGearJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>ratio aConstant </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORevCylJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>distanceIJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOScrewJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>pitch aConstant </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOUniversalJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOKineIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEORelativeConstraintSet</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOGearJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>radiusI radiusJ aConstant </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCylSphJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>distanceIJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPerpendicularJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAngleJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>theIzJz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOMotion</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEORelativeConstraintSet</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xIJ yIJ zIJ phiIJ theIJ psiIJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOTranslationalMotion</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOMotion</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAllowZRotation</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOMotion</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORotationalMotion</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOMotion</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEORobotAxis</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOKineIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSphericalJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOInLineJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOPointInLineJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOInLineJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCylindricalJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOInLineJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOdAngleIJy</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAngleIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOFeatureOrder</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyFeature</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>features </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOomeIJKi</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJKi</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>ForceTorqueInLine</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.ForceTorqueItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>tensionFunc twistFunc </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOGeneralTorque</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Obsolete</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Obsolete classes</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEulerAngles</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StMath.StMEulerArray</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars>aA </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEulerAngleszyx</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOEulerAngles</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEulerAnglesxyz</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOEulerAngles</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEulerAngleszxz</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOEulerAngles</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSphSphJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>distanceIJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>SurfaceChangedException</name>
<environment>CADSM.UI.STEP</environment>
<super>CADSM.UI.STEP.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEONotDoneFeature</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFeatureDecorator</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOdAngleIJx</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAngleIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOGravity</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOContainedItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>gXYZ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOGeneralMotion</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOMotion</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rotOrder </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOAnyMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOCurveMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>s rFfFCurve </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>guideFrame </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOMassMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>mass aJppx aJppy aJppz density </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Frame</name>
<environment>StCAD.PDMS</environment>
<super>StCAD.StGeo.GEOMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Geo</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Frame</name>
<environment>StCAD.POVRay</environment>
<super>StCAD.StGeo.GEOMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Geo</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOSurfaceMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>s rFfFSurface </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>Frame</name>
<environment>StCAD.MOSES</environment>
<super>StCAD.StGeo.GEOMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Geo</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOomeIJ</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOFunctionIJ</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>RefPoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOAnyGraphic</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>markers </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>RefCurve</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.RefPoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfCurvef </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>RefSurface</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.RefPoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfSurfacef </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<shared-variable>
<name>NameToClassDict</name>
<environment>StCAD.StGeo.GEOJoint</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xGeo</package>
</attributes>
</shared-variable>

<class>
<name>CurveMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.Marker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>s </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>SurfaceMarker</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.CurveMarker</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOLine</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCurve</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>startPoint endPoint </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOLine</class-id>
<body>For GEOLine, its refFrame is equal to sketch refFrame. No need to introduce a new GEOCartesianFrame.

Instance Variables:

startPoint	&lt;ClassOfVariable&gt;	description of variable's function
endPoint	&lt;ClassOfVariable&gt;	description of variable's function</body>
</comment>

<class>
<name>GEOPolyline</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOCurve</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfpointsf isClosed </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOPolyline</class-id>
<body>The points are defined relative to the first point, i.e. the first point is always (0,0,0).

Instance Variables:

points	&lt;OrderedCollection&gt;	vertices of polyline.
isClosed	&lt;Boolean&gt;		first point = last point.</body>
</comment>

<class>
<name>DXFPolyline</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOPolyline</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cFlag </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOEulerParameters</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StMath.StMEulerParameters</super>
<private>false</private>
<indexed-type>objects</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOConstantVelocityJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<class>
<name>GEOBoundingBox</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOItem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>minCorner maxCorner </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<comment>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id>
<body>This class is obselete. It is required to read *.asm created with freecad8 or CADSM1 or earlier versions.</body>
</comment>

<class>
<name>GEOParallelAxesJoint</name>
<environment>StCAD.StGeo</environment>
<super>StCAD.StGeo.GEOJoint</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>GEO</category>
<attributes>
<package>xGeo</package>
</attributes>
</class>

<methods>
<class-id>Core.Number</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self printForExport</body>
</methods>


<methods>
<class-id>StCAD.StGeo.NewEventModel class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #changed;
		add: #release;
		add: #cut;
		add: #getName;
		add: #getCADObject;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.NewEventModel</class-id> <category>events</category>

<body package="xGeo" selector="changed">changed
	self triggerEvent: #changed</body>

<body package="xGeo" selector="cut">cut
	"My domain has cut me and does not reference me. But it is ok for me to 
	reference the domain in case there is an undo."

	self triggerEvent: #release</body>

<body package="xGeo" selector="release">release
	"Release myself from the domain and release all that I am holding to."

	self triggerEvent: #release.
	super release</body>
</methods>

<methods>
<class-id>StCAD.StGeo.NewEventModel</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^self class aCADSMClass</body>

<body package="xGeo" selector="cadObject">cadObject
	^self triggerEvent: #getCADObject</body>

<body package="xGeo" selector="cadObject:">cadObject: cadObject 
	self removeActionsForEvent: #getCADObject.
	cadObject notNil ifTrue: [self
			when: #getCADObject
			ask: cadObject
			perform: #yourself]</body>

<body package="xGeo" selector="myEventTable">myEventTable
	^eventTable</body>

<body package="xGeo" selector="myEventTable:">myEventTable: anEventTable 
	eventTable := anEventTable</body>

<body package="xGeo" selector="name">name
	^self triggerEvent: #getName</body>

<body package="xGeo" selector="name:">name: name 
	| reversed shortName |
	reversed := name asString reverse.
	shortName := (reversed copyUpTo: $/) reverse.
	self removeActionsForEvent: #getName.
	name notNil ifTrue: [self
			when: #getName
			ask: shortName asSymbol
			perform: #yourself]</body>

<body package="xGeo" selector="privateSetEventTable:">privateSetEventTable: dictionary 
	"private "

	eventTable := dictionary</body>
</methods>

<methods>
<class-id>StCAD.StGeo.NewEventModel</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	super postCopy.
	eventTable := nil</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSpringDamperForce class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOSpringDamperForce 
	(eventTable container markerI markerJ setLength setForce stiffness damping) 
	to 
	StCAD.StGeo.ForceTorqueInLine 
	(eventTable container markerI markerJ tensionFunc twistFunc)"

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.ForceTorqueInLine basicNew.
			^
			[:oldObj | 
			| new units rIJ0 tension0 k c rIJ vrIJ tension cadString geoName stop start |
			new := Array new: 6.
			new
				replaceFrom: 1
				to: 4
				with: oldObj
				startingAt: 1.
			units := StCAD.StMath.StMUnits new.
			rIJ0 := oldObj at: oldObj size - 3.
			tension0 := oldObj at: oldObj size - 2.
			k := oldObj at: oldObj size - 1.
			c := oldObj at: oldObj size.
			rIJ0 := rIJ0 isNil
						ifTrue: [0.0d]
						ifFalse: [rIJ0 / units length].
			tension0 := tension0 isNil
						ifTrue: [0.0d]
						ifFalse: [tension0 / units force].
			k := k isNil
						ifTrue: [0.0d]
						ifFalse: [k / units force * units length].
			c := c isNil
						ifTrue: [0.0d]
						ifFalse: [c / units force * units velocity].
			rIJ0 := StMConstant with: rIJ0.
			tension0 := StMConstant with: tension0.
			k := StMConstant with: k.
			c := StMConstant with: c.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			rIJ := StCAD.StGeo.GEOrIJ with: oldObj.
			vrIJ := StCAD.StGeo.GEOvrIJ with: oldObj.
			tension := StMSum
						with: tension0
						plus: k * (rIJ - rIJ0)
						plus: c * vrIJ.
			cadString := tension cadString.
			geoName := oldObj name.
			stop := 1.
			
			[start := cadString findString: geoName startingAt: stop.
			start ~= 0]
				whileTrue: 
					[stop := start + geoName size - 1.
					cadString := cadString
								changeFrom: start
								to: stop
								with: 'self'.
					stop := start + 3].
			oldObj tensionFunc: (StCAD.StMath.BasicUserFunction
					with: cadString
					myUnit: units force
					units: units).
			oldObj twistFunc: nil.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2 class</class-id> <category>instance creation</category>

<body package="xGeo" selector="new">new
	^super new initialize</body>

<body package="xGeo" selector="refFrame:rFfF:aAFf:">refFrame: frame rFfF: r aAFf: aA 
	^self new
		refFrame: frame
		rFfF: r
		aAFf: aA</body>

<body package="xGeo" selector="refFrame:rFfF:xPoint:zPoint:">refFrame: aFrame rFfF: origin xPoint: xPoint zPoint: zPoint 
	^self new
		refFrame: aFrame
		rFfF: origin
		xPoint: xPoint
		zPoint: zPoint</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2 class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getvOfO;
		add: #getomeOfO;
		add: #getaOfO;
		add: #getalpOfO;
		yourself</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2 class</class-id> <category>ops</category>

<body package="xGeo" selector="rFpFfromrFfF:aAFf:rfpf:">rFpFfromrFfF: rFfF aAFf: aAFf rfpf: rfpf 
	^rFfF plusFullColumn: (aAFf timesFullColumn: rfpf)</body>

<body package="xGeo" selector="rfpffromrFfF:aAFf:rFpF:">rfpffromrFfF: rFfF aAFf: aAFf rFpF: rFpF 
	^aAFf transposeTimesFullColumn: (rFpF minusFullColumn: rFfF)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>initialize-release</category>

<body package="xGeo" selector="coincideWithRefFrame">coincideWithRefFrame
	self rFfF: (StMFullColumn zero: 3) aAFf: (StMFullMatrix identity: 3)</body>

<body package="xGeo" selector="cut">cut
	refFrame removeDependentFrame: self.
	super cut</body>

<body package="xGeo" selector="initialize">initialize
	dependentFrames := IdentitySet new</body>

<body package="xGeo" selector="release">release
	"release self."

	refFrame ifNotNil: [refFrame removeDependentFrame: self].
	refFrame := nil.
	body notNil 
		ifTrue: 
			[body releaseRefFrame.
			body := nil].
	super release</body>

<body package="xGeo" selector="uncut">uncut
	refFrame addDependentFrame: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>copy</category>

<body package="xGeo" selector="copyrFfFandAFfFrom:">copyrFfFandAFfFrom: frame 
	rFfF := frame rFfF copy.
	aAFf := frame aAFf copy.
	self changed</body>

<body package="xGeo" selector="frozenCopy">frozenCopy
	"Used in handle tracking."

	| answer |
	answer := self shallowCopy.
	answer copyrFfFandAFfFrom: self.
	^answer</body>

<body package="xGeo" selector="postCopy">postCopy
	"OK for copy to reference the refFrame and body. But they do not know of this new copy. User still 
	needs to connect explicitly."

	super postCopy.
	rFfF := rFfF copy.
	aAFf := aAFf copy.
	rOfO := nil.
	aAOf := nil.
	dependentFrames := IdentitySet new</body>

<body package="xGeo" selector="preSave">preSave
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>change</category>

<body package="xGeo" selector="changed">changed
	rOfO := nil.
	aAOf := nil.
	dependentFrames do: [:dependentFrame | dependentFrame changed].
	body == nil ifFalse: [body refFrameChanged].
	super changed</body>

<body package="xGeo" selector="conditionA">conditionA
	aAFf := StMFullMatrix 
				rotationMatrixFromOrigin: (StMFullColumn  zero: 3)
				zPoint: (aAFf column: 3)
				xPoint: (aAFf column: 1).
	dependentFrames do: [:dependentFrame | dependentFrame conditionA]</body>

<body package="xGeo" selector="quietlyChanged">quietlyChanged
	rOfO := nil.
	aAOf := nil.
	dependentFrames do: [:dependentFrame | dependentFrame quietlyChanged]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>calc</category>

<body package="xGeo" selector="axis:dotFrame:axis:">axis: i dotFrame: frame axis: j 
	^(self aAOf column: i)
		dot: (frame aAOf column: j)</body>

<body package="xGeo" selector="calc">calc
	"Calculate all dependent instance variables."

	| rOFO aAOF |
	refFrame isNil
		ifTrue: 
			[rOfO := rFfF.
			aAOf := aAFf]
		ifFalse: 
			[rOFO := refFrame rOfO.
			aAOF := refFrame aAOf.
			rOfO := rOFO + (aAOF timesFullColumn: rFfF).
			aAOf := aAOF timesFullMatrix: aAFf]</body>

<body package="xGeo" selector="calcAll">calcAll
	self calc.
	dependentFrames do: [:dependentFrame | dependentFrame calcAll]</body>

<body package="xGeo" selector="dataAxesIntersectLine:axisLength:tolerance:">dataAxesIntersectLine: geoLine axisLength: length tolerance: tol 
	"
	Find the minimum distance to any axis. 
	General formula: 
	Line is P(t) = P0 + tv. 
	Line is Q(u) = Q0 + uw. 
	Minimize P(t) - Q(u). 
	Therefore 
	t = w*(P0 - Q0) v*w - v*(P0 - Q0) w*w / (v*v w*w - v*w v*w). 
	u = w*(P0 - Q0) v*v - v*(P0 - Q0) w*v / (v*v w*w - v*w v*w). 
	
	For x axis, P0 = (0,0,0), v = (1,0,0). 
	t = w*(- Q0) w1 - (- Q01) w*w / (w*w - w1w1) = Q01 w*w - w*Q0 w1 / (w*w - w1w1). 
	u = w*(- Q0) - (- Q01) w1 / (w*w - w1w1) = Q01 w1 - w*Q0 / (w*w - w1w1). 
	For y axis, P0 = (0,0,0), v = (0,1,0). 
	For z axis, P0 = (0,0,0), v = (0,0,1). 
	"

	| rfstartf rfendf q0 w wdotw i q0i wi wwmwiwi t u qIntsec minVector minDist wdotq0 |
	rfstartf := self rfpffromrOpO: geoLine rOstartO.
	rfendf := self rfpffromrOpO: geoLine rOendO.
	q0 := rfstartf.
	w := rfendf - rfstartf.
	wdotw := w sumOfSquares.
	wdotq0 := w dot: q0.
	i := 0.
	
	[i := i + 1.
	i &lt;= 3]
		whileTrue: 
			[q0i := q0 at: i.
			wi := w at: i.
			wwmwiwi := wdotw - (wi * wi).
			wwmwiwi &gt; StMMachineAccuracy OfDoubleTimesFour
				ifTrue: 
					[t := q0i * wdotw - (wdotq0 * wi) / wwmwiwi.
					u := q0i * wi - wdotq0 / wwmwiwi.
					qIntsec := q0 + (w times: u).
					minVector := qIntsec copy at: i minusNumber: t.
					minDist := minVector length.
					minDist &lt;= tol ifTrue: [^Array
							with: true
							with: i
							with: t
							with: u]]].
	^Array with: false</body>

<body package="xGeo" selector="dataAxesIntersectLine:tolerance:">dataAxesIntersectLine: geoLine tolerance: tol
	"
	Find the minimum distance to any axis. 
	General formula: 
	Line is P(t) = P0 + tv. 
	Line is Q(t) = Q0 + uw. 
	Substitute x = Q(t) gives (Q + tw - P) dot v = 0. 
	Therefore 
	t = (P - Q) dot v / (w dot v). 
	Intersection point is at 
	Q + ((P - Q) dot v / (w dot v)) w. 
	
	For xy plane P = (0,0,0), v = (0,0,1). 
	"

	| rfstartf rfendf lineVector parameter rfIntsecf distStartIntsec |
	rfstartf := self rfpffromrOpO: geoLine rOstartO.
	rfendf := self rfpffromrOpO: geoLine rOendO.
	lineVector := rfendf - rfstartf.
	parameter := (rfstartf at: 3)
				/ (lineVector at: 3).
	rfIntsecf := rfstartf minus: lineVector times: parameter.
	distStartIntsec := parameter * lineVector length.
	^Array
		with: parameter
		with: rfIntsecf
		with: distStartIntsec</body>

<body package="xGeo" selector="dataXYPlaneIntersectLine:">dataXYPlaneIntersectLine: geoLine 
	"
	Find the intesection of the line on the xy plane. 
	General formula: 
	Plane is (x - P) dot v = 0. 
	Line is Q(t) = Q + tw. 
	Substitute x = Q(t) gives (Q + tw - P) dot v = 0. 
	Therefore 
	t = (P - Q) dot v / (w dot v). 
	Intersection point is at 
	Q + ((P - Q) dot v / (w dot v)) w. 
	
	For xy plane P = (0,0,0), v = (0,0,1). 
	"

	| rfstartf rfendf lineVector parameter rfIntsecf distStartIntsec |
	rfstartf := self rfpffromrOpO: geoLine rOstartO.
	rfendf := self rfpffromrOpO: geoLine rOendO.
	lineVector := rfendf - rfstartf.
	parameter := 0.0d - (rfstartf at: 3) / (lineVector at: 3).
	rfIntsecf := rfstartf plus: lineVector times: parameter.
	distStartIntsec := parameter * lineVector length.
	^Array
		with: parameter
		with: rfIntsecf
		with: distStartIntsec</body>

<body package="xGeo" selector="distXYPlaneIntersectLine:">distXYPlaneIntersectLine: geoLine 
	| data |
	data := self dataXYPlaneIntersectLine: geoLine.
	^data at: 3</body>

<body package="xGeo" selector="removeFramesBetweenSelfAnd:">removeFramesBetweenSelfAnd: aFrame 
	| newrFfF newAFf |
	newrFfF := aFrame rfpffromrOpO: self rOfO.
	newAFf := aFrame aAOf transpose timesFullMatrix: self aAOf.
	self
		refFrame: aFrame
		rFfF: newrFfF
		aAFf: newAFf</body>

<body package="xGeo" selector="removeIntermediateFrame:">removeIntermediateFrame: aFrame 
	| aboveFrame middleFrame belowFrame newrFfF newAFf |
	aboveFrame := self.
	
	[middleFrame := aboveFrame refFrame.
	middleFrame ~~ aFrame and: [middleFrame isInterface not]]
		whileTrue: [aboveFrame := middleFrame].
	middleFrame == aFrame
		ifTrue: 
			[belowFrame := middleFrame refFrame.
			newrFfF := middleFrame rFpFfromrfpf: aboveFrame rFfF.
			newAFf := middleFrame aAFf timesFullMatrix: aboveFrame aAFf.
			aboveFrame
				refFrame: belowFrame
				rFfF: newrFfF
				aAFf: newAFf]</body>

<body package="xGeo" selector="rotateAt:axisF:theta:">rotateAt: rFpvF axisF: axisF theta: theta 
	"Right hand rotation about axisF thru rFpvF."

	| eulerParameter aAthe |
	eulerParameter := GEOEulerParameters withAxis: axisF theta: theta.
	aAthe := eulerParameter aA.
	rFfF := rFpvF + (aAthe timesFullColumn: rFfF - rFpvF).
	aAFf := aAthe timesFullMatrix: aAFf.
	self changed</body>

<body package="xGeo" selector="rotateAt:axisf:theta:">rotateAt: rFpvF axisf: axisf theta: theta 
	"Right hand rotation about axisf thru rFpvF."

	| axisF |
	axisF := aAFf timesFullColumn: axisf.
	self
		rotateAt: rFpvF
		axisF: axisF
		theta: theta</body>

<body package="xGeo" selector="rotateAxisF:theta:">rotateAxisF: i theta: theta 
	| axisF |
	axisF := (StMFullColumn zero: 3).
	axisF at: i put: 1.0d.
	self
		rotateAt: rFfF
		axisF: axisF
		theta: theta</body>

<body package="xGeo" selector="rotateAxisf:theta:">rotateAxisf: i theta: theta 
	| axisf |
	axisf := (StMFullColumn zero: 3).
	axisf at: i put: 1.0d.
	self
		rotateAt: rFfF
		axisf: axisf
		theta: theta</body>

<body package="xGeo" selector="xyPlaneIntersectLine:">xyPlaneIntersectLine: geoLine 
	"
	Find the intesection of the line on the xy plane. 
	General formula: 
	Plane is (x - P) dot v = 0. 
	Line is Q(t) = Q + tw. 
	Substitute x = Q(t) gives (Q + tw - P) dot v = 0. 
	Therefore 
	t = (P - Q) dot v / (w dot v). 
	Intersection point is at 
	Q + ((P - Q) dot v / (w dot v)) w. 
	
	For xy plane P = (0,0,0), v = (0,0,1). 
	"

	| rfstartf rfendf lineVector denominator |
	rfstartf := self rfpffromrOpO: geoLine rOstartO.
	rfendf := self rfpffromrOpO: geoLine rOendO.
	lineVector := rfendf - rfstartf.
	denominator := lineVector at: 3.
	denominator abs &gt; 0.1d
		ifTrue: [^rfstartf minus: lineVector times: (rfstartf at: 3)
					/ denominator]
		ifFalse: 
			[Dialog warn: 'It is not possible to locate a point \in a plane viewing it on edge.' withCRs.
			NearParallelIntersectionError raiseSignal]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>testing</category>

<body package="xGeo" selector="isAssembly">isAssembly
	^false</body>

<body package="xGeo" selector="isInterface">isInterface
	^false</body>

<body package="xGeo" selector="isPart">isPart
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>printing</category>

<body package="xGeo" selector="logString:">logString: string 
	refFrame logString: string</body>

<body package="xGeo" selector="printOn:">printOn: aStream 
	| title |
	title := self class name.
	aStream nextPutAll: ((title at: 1) isVowel
			ifTrue: ['an ']
			ifFalse: ['a ']).
	aStream print: self class.
	aStream space.
	aStream nextPutAll: 'on'.
	aStream space.
	aStream print: body</body>

<body package="xGeo" selector="store2DOn:level:">store2DOn: aStream level: level 
	aStream tabToLevel: level; nextPutAll: 'Position2D'; cr.
	aStream tabToLevel: level; tab; nextPutAll: (rFfF at: 1) printForExport; tab; nextPutAll: (rFfF at: 2) printForExport; cr.
	aStream tabToLevel: level; nextPutAll: 'Angle'; cr.
	aStream tabToLevel: level; tab; nextPutAll: (aAFf bryantAngles at: 3) printForExport; cr</body>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream
		storeLevel: level
		title: 'Position3D'
		object: rFfF.
	aStream
		storeLevel: level
		title: 'RotationMatrix'
		object: aAFf</body>

<body package="xGeo" selector="storePOVOn:level1:">storePOVOn: aStream level1: level 
	| array |
	array := GEOEulerAngleszyx fromA: aAFf.
	array := array 
				collect: [:angle | angle radiansToDegrees asFloat printString].
	aStream storePOVLevel: level
		title: ('rotate %&lt;&lt;3s&gt;,&lt;2s&gt;,&lt;1s&gt;&gt;' expandMacrosWithArguments: array).
	array := rFfF collect: [:disp | disp asFloat printString].
	aStream storePOVLevel: level
		title: ('translate %&lt;&lt;1s&gt;,&lt;2s&gt;,&lt;3s&gt;&gt;' expandMacrosWithArguments: array)</body>

<body package="xGeo" selector="storeVelocityOn:level:">storeVelocityOn: aStream level: level 
	aStream
		storeLevel: level
		title: 'Velocity3D'
		object: (self vOfO notNil
				ifTrue: [self vOfO]
				ifFalse: [(StMFullColumn zero: 3)]).
	aStream
		storeLevel: level
		title: 'Omega3D'
		object: (self omeOfO notNil
				ifTrue: [self omeOfO]
				ifFalse: [(StMFullColumn zero: 3)])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>accessing</category>

<body package="xGeo" selector="aAFf">aAFf
	^aAFf</body>

<body package="xGeo" selector="aAFf:">aAFf: aA 
	aAFf := aA.
	self changed</body>

<body package="xGeo" selector="aAOF">aAOF
	^refFrame aAOf</body>

<body package="xGeo" selector="aAOf">aAOf
	^aAOf ifNil: 
			[aAOf := refFrame ifNil: [aAFf]
						ifNotNil: [refFrame aAOf timesFullMatrix: aAFf]]</body>

<body package="xGeo" selector="addDependentFrame:">addDependentFrame: aFrame 
	dependentFrames add: aFrame</body>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	"Do nothing."</body>

<body package="xGeo" selector="addSub:">addSub: aSub 
	"aSub maybe already in a tree. Make sure aSub is released by its aSup."

	aSub removeSup.
	self cSub add: aSub.
	aSub aSup: self.
	^aSub</body>

<body package="xGeo" selector="aEulerParametersFf">aEulerParametersFf
	^aAFf eulerParameters</body>

<body package="xGeo" selector="aEulerxyzFf">aEulerxyzFf
	^aAFf bryantAngles</body>

<body package="xGeo" selector="alpOfO">alpOfO
	| answer |
	answer := self triggerEvent: #getalpOfO.
	answer == nil
		ifTrue: 
			[answer := StMFullColumn zero: 3.
			self alpOfO: answer].
	^answer</body>

<body package="xGeo" selector="alpOfO:">alpOfO: alpOfO 
	self removeActionsForEvent: #getalpOfO.
	alpOfO notNil ifTrue: [self
			when: #getalpOfO
			ask: alpOfO
			perform: #yourself]</body>

<body package="xGeo" selector="aMFf">aMFf
	| aAFf1 aAFf2 aAFf3 answer |
	aAFf1 := aAFf at: 1.
	aAFf2 := aAFf at: 2.
	aAFf3 := aAFf at: 3.
	answer := Jun3dTransformation basicNew.
	answer
		setA: (aAFf1 at: 1);
		setB: (aAFf2 at: 1);
		setC: (aAFf3 at: 1);
		setP: 0.0d.
	answer
		setD: (aAFf1 at: 2);
		setE: (aAFf2 at: 2);
		setF: (aAFf3 at: 2);
		setQ: 0.0d.
	answer
		setG: (aAFf1 at: 3);
		setH: (aAFf2 at: 3);
		setI: (aAFf3 at: 3);
		setR: 0.0d.
	answer
		setL: (rFfF at: 1);
		setM: (rFfF at: 2);
		setN: (rFfF at: 3);
		setS: 1.0d.
	^answer</body>

<body package="xGeo" selector="aMFfT">aMFfT
	| aAFf1 aAFf2 aAFf3 answer |
	aAFf1 := aAFf at: 1.
	aAFf2 := aAFf at: 2.
	aAFf3 := aAFf at: 3.
	answer := Jun3dTransformation basicNew.
	answer
		setA: (aAFf1 at: 1);
		setB: (aAFf1 at: 2);
		setC: (aAFf1 at: 3);
		setP: 0.0d.
	answer
		setD: (aAFf2 at: 1);
		setE: (aAFf2 at: 2);
		setF: (aAFf2 at: 3);
		setQ: 0.0d.
	answer
		setG: (aAFf3 at: 1);
		setH: (aAFf3 at: 2);
		setI: (aAFf3 at: 3);
		setR: 0.0d.
	answer
		setL: (rFfF at: 1);
		setM: (rFfF at: 2);
		setN: (rFfF at: 3);
		setS: 1.0d.
	^answer</body>

<body package="xGeo" selector="aOfO">aOfO
	| answer |
	answer := self triggerEvent: #getaOfO.
	answer == nil
		ifTrue: 
			[answer := StMFullColumn zero: 3.
			self aOfO: answer].
	^answer</body>

<body package="xGeo" selector="aOfO:">aOfO: aOfO 
	self removeActionsForEvent: #getaOfO.
	aOfO notNil ifTrue: [self
			when: #getaOfO
			ask: aOfO
			perform: #yourself]</body>

<body package="xGeo" selector="aRefFrame">aRefFrame
	^refFrame</body>

<body package="xGeo" selector="aSup">aSup
	^refFrame</body>

<body package="xGeo" selector="aSup:">aSup: aaRefFrame 
	refFrame := aaRefFrame.
	^aaRefFrame</body>

<body package="xGeo" selector="body">body
	^body</body>

<body package="xGeo" selector="body:">body: aObject 
	body := aObject</body>

<body package="xGeo" selector="cSub">cSub
	^dependentFrames</body>

<body package="xGeo" selector="fixedAtRef">fixedAtRef
	rFfF := (StMFullColumn zero: 3).
	aAFf := (StMFullMatrix identity: 3).
	self changed</body>

<body package="xGeo" selector="interface">interface
	^refFrame interface</body>

<body package="xGeo" selector="isFace">isFace
	^false</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self rFfF magnifySelf: aDouble.
	self rOfO: nil.
	self vOfO: nil.
	self aOfO: nil</body>

<body package="xGeo" selector="menu">menu
	^nil</body>

<body package="xGeo" selector="omeOfO">omeOfO
	| answer |
	answer := self triggerEvent: #getomeOfO.
	answer == nil
		ifTrue: 
			[answer := StMFullColumn zero: 3.
			self omeOfO: answer].
	^answer</body>

<body package="xGeo" selector="omeOfO:">omeOfO: omeOfO 
	self removeActionsForEvent: #getomeOfO.
	omeOfO notNil ifTrue: [self
			when: #getomeOfO
			ask: omeOfO
			perform: #yourself]</body>

<body package="xGeo" selector="positionMemento">positionMemento
	| aMemento |
	aMemento := GFMemento originator: self.
	aMemento addActionSelector: #rFfF:aAFf: arguments: (Array with: rFfF copy with: aAFf copy).
	^aMemento</body>

<body package="xGeo" selector="quietlyrFfF:aAFf:">quietlyrFfF: rFpF aAFf: aAFp 
	"Must be used from the root on down."
	"Then the root must perform changed."

	rFfF := rFpF.
	aAFf := aAFp.
	rOfO := nil.
	aAOf := nil</body>

<body package="xGeo" selector="quietlyrOfO:aAOf:">quietlyrOfO: rOpO aAOf: aAOp 
	"Must be used from the root on down."
	"Then the root must perform changed."

	rFfF := refFrame rfpffromrOpO: rOpO.
	aAFf := refFrame aAOf transpose timesFullMatrix: aAOp.
	rOfO := rOpO.
	aAOf := aAOp</body>

<body package="xGeo" selector="quietlyvOfO:omeOfO:">quietlyvOfO: vOpO omeOfO: omeOfO 
	self vOfO: vOpO.
	self omeOfO: omeOfO</body>

<body package="xGeo" selector="rDbodycenterPx">rDbodycenterPx
	^self interface projectionFrame rDpPxfromrOpO: body rOcenterO</body>

<body package="xGeo" selector="rDfD">rDfD
	^self interface projectionFrame rDpPxfromrOpO: rOfO</body>

<body package="xGeo" selector="rDoriginPx">rDoriginPx
	^self interface projectionFrame rDpPxfromrOpO: self rOfO</body>

<body package="xGeo" selector="rDpPxfromrfpf:">rDpPxfromrfpf: rfpf 
	^self interface projectionFrame rDpPxfromrOpO: (self rOpOfromrfpf: rfpf)</body>

<body package="xGeo" selector="refFrame">refFrame
	^refFrame</body>

<body package="xGeo" selector="refFrame:">refFrame: aFrame 
	self setRefFrame: aFrame.
	self changed</body>

<body package="xGeo" selector="refFrame:rFfF:aAFf:">refFrame: aFrame rFfF: r aAFf: aA 
	self setRefFrame: aFrame.
	rFfF := r.
	aAFf := aA.
	self changed</body>

<body package="xGeo" selector="refFrame:rFfF:xPoint:yPoint:">refFrame: aFrame rFfF: origin xPoint: xPoint yPoint: yPoint 
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: origin
				xPoint: xPoint
				yPoint: yPoint.
	self
		refFrame: aFrame
		rFfF: origin
		aAFf: aA</body>

<body package="xGeo" selector="refFrame:rFfF:xPoint:zPoint:">refFrame: aFrame rFfF: origin xPoint: xPoint zPoint: zPoint 
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: origin
				xPoint: xPoint
				zPoint: zPoint.
	self
		refFrame: aFrame
		rFfF: origin
		aAFf: aA</body>

<body package="xGeo" selector="refFrame:rFfF:zPoint:xPoint:">refFrame: aFrame rFfF: origin zPoint: zPoint xPoint: xPoint 
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: origin
				zPoint: zPoint
				xPoint: xPoint.
	self
		refFrame: aFrame
		rFfF: origin
		aAFf: aA</body>

<body package="xGeo" selector="removeDependentFrame:">removeDependentFrame: frame 
	^dependentFrames remove: frame ifAbsent: [nil]</body>

<body package="xGeo" selector="removeSub:">removeSub: aSub 
	^(self cSub remove: aSub ifAbsent: [nil]) ifNotNil: 
			[:aaSub | 
			aaSub aSup: nil.
			aaSub]</body>

<body package="xGeo" selector="removeSup">removeSup
	self aSup ifNotNil: [:aaSup | aaSup removeSub: self]</body>

<body package="xGeo" selector="rFfF">rFfF
	^rFfF</body>

<body package="xGeo" selector="rFfF:">rFfF: col 
	rFfF := col.
	self changed</body>

<body package="xGeo" selector="rFfF:aAFf:">rFfF: r aAFf: aA 
	rFfF := r.
	aAFf := aA.
	self changed</body>

<body package="xGeo" selector="rFpFfromrfpf:">rFpFfromrfpf: rfpf 
	^rFfF + (aAFf timesFullColumn: rfpf)</body>

<body package="xGeo" selector="rfpffromrFpF:">rfpffromrFpF: rFpF 
	^aAFf transpose timesFullColumn: rFpF - rFfF</body>

<body package="xGeo" selector="rFpFfromrOpO:">rFpFfromrOpO: rOpO 
	^self refFrame rfpffromrOpO: rOpO</body>

<body package="xGeo" selector="rfpffromrOpO:">rfpffromrOpO: rOpO 
	^self aAOf transpose timesFullColumn: rOpO - self rOfO</body>

<body package="xGeo" selector="rOfO">rOfO
	^rOfO ifNil: 
			[rOfO := refFrame ifNil: [rFfF]
						ifNotNil: [refFrame rOfO + (refFrame aAOf timesFullColumn: rFfF)]]</body>

<body package="xGeo" selector="rOfO:">rOfO: aFullColumn 
	rOfO := aFullColumn</body>

<body package="xGeo" selector="rOpOfromrfpf:">rOpOfromrfpf: rfpf 
	^self rOfO + (self aAOf timesFullColumn: rfpf)</body>

<body package="xGeo" selector="setRefFrame:">setRefFrame: aFrame 
	"Receiver must be dependent on only one refFrame."

	refFrame notNil ifTrue: [refFrame removeDependentFrame: self].
	refFrame := aFrame.
	refFrame notNil ifTrue: [refFrame addDependentFrame: self]</body>

<body package="xGeo" selector="storeMemento:for:">storeMemento: aMemento for: anObject 
	refFrame notNil ifTrue: [refFrame storeMemento: aMemento for: anObject]</body>

<body package="xGeo" selector="translateBy:">translateBy: shiftXYZ 
	self rFfF: rFfF + shiftXYZ</body>

<body package="xGeo" selector="translateSelfBy:">translateSelfBy: delta 
	self rFfF: self rFfF + delta</body>

<body package="xGeo" selector="unitx">unitx
	^StMFullColumn
		with: 1.0d
		with: 0.0d
		with: 0.0d</body>

<body package="xGeo" selector="unity">unity
	^StMFullColumn
		with: 0.0d
		with: 1.0d
		with: 0.0d</body>

<body package="xGeo" selector="unitz">unitz
	^StMFullColumn
		with: 0.0d
		with: 0.0d
		with: 1.0d</body>

<body package="xGeo" selector="vOfO">vOfO
	| answer |
	answer := self triggerEvent: #getvOfO.
	answer == nil
		ifTrue: 
			[answer := StMFullColumn zero: 3.
			self vOfO: answer].
	^answer</body>

<body package="xGeo" selector="vOfO:">vOfO: vOfO 
	self removeActionsForEvent: #getvOfO.
	vOfO notNil ifTrue: [self
			when: #getvOfO
			ask: vOfO
			perform: #yourself]</body>

<body package="xGeo" selector="xyplaneCoeffs">xyplaneCoeffs</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCartesianFrame2</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aRefFrame |
	aRefFrame := CADSM.Geo.CADSMGeoCartesianFrame new.
	aCADSMTest at: self put: aRefFrame.
	aRefFrame rFfF: rFfF copy.
	aRefFrame aAFf: aAFf copy.
	^aRefFrame</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser class</class-id> <category>class initialization</category>

<body package="xGeo" selector="initialize">initialize
	"StCAD.StGeo.GeometryAsTextParser initialize."

	| block |
	NameToGEOdict := IdentityDictionary new.
	block := 
			[:class | 
			class subclasses isEmpty 
				ifTrue: 
					[| symbol |
					symbol := class nameString asSymbol.
					(NameToGEOdict at: symbol ifAbsent: nil) isNil 
						ifTrue: [NameToGEOdict at: symbol put: class]
						ifFalse: [self halt]]
				ifFalse: [class subclasses do: [:subclass | block value: subclass]]].
	StCAD.StGeo.GEORelativeConstraintSet subclasses 
		do: [:subclass | block value: subclass].
	StCAD.StGeo.ForceTorqueItem subclasses 
		do: [:subclass | block value: subclass].
	^NameToGEOdict</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>scanning</category>

<body package="xGeo" selector="nextString">nextString
	| newStream tab cr element |
	newStream := (source contentsSpecies new: 64) writeStream.
	hereChar isSeparator
		ifTrue: [source skipSeparators]
		ifFalse: [newStream nextPut: hereChar].
	tab := Character tab.
	cr := Character cr.
	[source atEnd]
		whileFalse: 
			[element := source next.
			element = tab
				ifTrue: 
					[hereChar := element.
					^newStream contents]
				ifFalse: [element = cr
						ifTrue: 
							[hereChar := element.
							^newStream contents]].
			newStream nextPut: element].
	^newStream contents</body>

<body package="xGeo" selector="scan:">scan: inputStream 
	"Bind the input stream, fill the character buffers and first token 
	buffer"

	inputStream skipThrough: Character cr.
	super scan: inputStream</body>

<body package="xGeo" selector="xDigit">xDigit
	"form a number"

	tokenType := #number.
	hereChar == nil ifFalse: [source skip: -1].
	token := Number importFrom: source.
	hereChar := source next</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>public access</category>

<body package="xGeo" selector="parse:as:">parse: string as: construct 
	self initScanner;
		init: string
		notifying: nil
		failBlock: nil; perform: construct.
	^stack</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>geometry</category>

<body package="xGeo" selector="asmt">asmt =
	null Assembly</body>

<body package="xGeo" selector="geoIJSeries">geoIJSeries =
		[
		| fullname |
		fullname := '/' , self nextString.
		self scanToken.
		fullname asSymbol]
	word=#FXonI  signedNumber *
	word=#FYonI  signedNumber *
	word=#FZonI  signedNumber *
	word=#TXonI  signedNumber *
	word=#TYonI  signedNumber *
	word=#TZonI  signedNumber * [
		| TZs TYs TXs FZs FYs FXs fullname assembly geoIJ block ntime nsize dataSeries |
		TZs := stack removeLast.
		TYs := stack removeLast.
		TXs := stack removeLast.
		FZs := stack removeLast.
		FYs := stack removeLast.
		FXs := stack removeLast.
		fullname := stack removeLast.
		assembly := stack removeLast.
		ntime := assembly timeSeries size.
		nsize := ntime + 1.
		block := [:array | array size = nsize ifFalse: [self notify: 'The time series above do not have consistent sizes.' at: mark]].
		block value: TZs.
		block value: TYs.
		block value: TXs.
		block value: FZs.
		block value: FYs.
		block value: FXs.
		geoIJ := nil.
		geoIJ isNil ifTrue: [geoIJ := assembly jointList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly motionList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly generalConstraintSetList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly forceTorqueList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		block := [:i | 
			| answer |
			answer := GEOForceTorqueData new.
			answer aFIO: (StMFullColumn with: (FXs at: i) with: (FYs at: i) with: (FZs at: i)).
			answer aTIO: (StMFullColumn with: (TXs at: i) with: (TYs at: i) with: (TZs at: i)).
			answer].
		geoIJ inputData: (block value: 1).
		ntime := assembly timeSeries size.
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		geoIJ dataSeries: dataSeries.
		assembly]</body>

<body package="xGeo" selector="geoIJSeries1">geoIJSeries1 =
	(#/ word) * [
		| fullname |
		fullname := ''.
		stack removeLast do: [:name | fullname := fullname , '/' , name].
		fullname asSymbol]
	word=#FXonI  signedNumber *
	word=#FYonI  signedNumber *
	word=#FZonI  signedNumber *
	word=#TXonI  signedNumber *
	word=#TYonI  signedNumber *
	word=#TZonI  signedNumber * [
		| TZs TYs TXs FZs FYs FXs fullname assembly geoIJ block ntime nsize dataSeries |
		TZs := stack removeLast.
		TYs := stack removeLast.
		TXs := stack removeLast.
		FZs := stack removeLast.
		FYs := stack removeLast.
		FXs := stack removeLast.
		fullname := stack removeLast.
		assembly := stack removeLast.
		ntime := assembly timeSeries size.
		nsize := ntime + 1.
		block := [:array | array size = nsize ifFalse: [self notify: 'The time series above do not have consistent sizes.' at: mark]].
		block value: TZs.
		block value: TYs.
		block value: TXs.
		block value: FZs.
		block value: FYs.
		block value: FXs.
		geoIJ := nil.
		geoIJ isNil ifTrue: [geoIJ := assembly jointList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly motionList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly generalConstraintSetList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly forceTorqueList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		block := [:i | 
			| answer |
			answer := GEOForceTorqueData new.
			answer aFIO: (StMFullColumn with: (FXs at: i) with: (FYs at: i) with: (FZs at: i)).
			answer aTIO: (StMFullColumn with: (TXs at: i) with: (TYs at: i) with: (TZs at: i)).
			answer].
		geoIJ inputData: (block value: 1).
		ntime := assembly timeSeries size.
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		geoIJ dataSeries: dataSeries.
		assembly]</body>

<body package="xGeo" selector="null">null =</body>

<body package="xGeo" selector="tension">tension
	^(tokenType == #word and: [token = 'tension'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque tensionFunc: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="twist">twist
	^(tokenType == #word and: [token = 'twist'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque twistFunc: function.
			self scanToken.
			true]
		ifFalse: [false]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>geometry2</category>

<body package="xGeo" selector="angIJJ1">angIJJ1
	^(tokenType == #word and: [token = 'angIJJ1']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion phiIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="angIJJ2">angIJJ2
	^(tokenType == #word and: [token = 'angIJJ2']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion theIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="angIJJ3">angIJJ3
	^(tokenType == #word and: [token = 'angIJJ3']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion psiIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="Angle">Angle =
	word=#Angle signedNumber [
			| angle refFrame cos sin msin aAFf |
			angle := stack removeLast.
			refFrame := stack removeLast.
			cos := angle cos.
			sin := angle sin.
			msin := sin negated.
			aAFf := refFrame aAFf.
			(aAFf at: 1) at: 1 put: cos; at: 2 put: msin; at: 3 put: 0.0d.
			(aAFf at: 2) at: 1 put: sin; at: 2 put: cos; at: 3 put: 0.0d.
			(aAFf at: 3) at: 1 put: 0.0d; at: 2 put: 0.0d; at: 3 put: 1.0d.
			refFrame]</body>

<body package="xGeo" selector="AnimationParameters">AnimationParameters =
	word=#AnimationParameters [
		StCAD.StGeo.GEOAnimationData new]
	word=#nframe number 
	word=#icurrent number 
	word=#istart number 
	word=#iend number 
	word=#isForward word 
	word=#framesPerSecond number [
		| framesPerSecond isForward iend istart icurrent nframe aniData assembly |
		framesPerSecond := stack removeLast.
		isForward := stack removeLast asLowercase = 'true'.
		iend := stack removeLast.
		istart := stack removeLast.
		icurrent := stack removeLast.
		nframe := stack removeLast.
		aniData := stack removeLast.
		assembly := stack removeLast.
		aniData nframe: nframe; icurrent: icurrent; istart: istart; iend: iend; isForward: isForward; framesPerSecond: framesPerSecond.
		assembly animationData: aniData.
		assembly]</body>

<body package="xGeo" selector="Assembly">Assembly =
	word=#Assembly [
		GEOAssembly new]
	Notes
	Name
	RefFrame
	RefPoints
	RefCurves
	RefSurfaces
	Parts
	KinematicIJs
	ConstraintSets
	ForceTorques
	ConstantGravity
	SimulationParameters
	AnimationParameters
	(TimeSeries | ) [
		| assembly |
		assembly := stack removeLast.
		assembly partList do: [:part | part privateBuildSolidModel].
		assembly jointList do: [:item | item validateFormulas].
		assembly motionList do: [:item | item validateFormulas].
		assembly forceTorqueList do: [:item | item validateFormulas].
		assembly]</body>

<body package="xGeo" selector="Circle">Circle =
	word=#Circle [
		GEOCircle new]
	RefFrame2D
	word=#Radius number [
		| radius circle |
		radius := stack removeLast.
		circle := stack removeLast.
		circle radius: radius.
		circle]</body>

<body package="xGeo" selector="ConstantGravity">ConstantGravity =
	word=#ConstantGravity signedNumber signedNumber signedNumber [
		| gZ gY gX assembly gXYZ |
		gZ := stack removeLast.
		gY := stack removeLast.
		gX := stack removeLast.
		assembly := stack removeLast.
		gXYZ := assembly gravity gXYZ.
		gXYZ at: 1 put: gX.
		gXYZ at: 2 put: gY.
		gXYZ at: 3 put: gZ.
		assembly]</body>

<body package="xGeo" selector="ConstraintSets">ConstraintSets =
	word=#ConstraintSets
	Joints
	Motions
	(Limits | )
	GeneralConstraintSets</body>

<body package="xGeo" selector="CurveCurveContact">CurveCurveContact =
	word=#CurveCurveContact [
		StCAD.StGeo.GEOCVCVJoint new]
	Name
	MarkerI
	MarkerJ
	word=#coeffRestitution signedNumber [
		| coeffRestitution contact |
		coeffRestitution := stack removeLast.
		contact := stack removeLast.
		contact coeffRestitution: coeffRestitution.
		contact]</body>

<body package="xGeo" selector="CurveCurveContactSeries">CurveCurveContactSeries =
	word=#CurveCurveContactSeries [
		| fullname |
		fullname := '/' , self nextString.
		self scanToken.
		fullname asSymbol]
	word=#FXonI  signedNumber *
	word=#FYonI  signedNumber *
	word=#FZonI  signedNumber *
	word=#TXonI  signedNumber *
	word=#TYonI  signedNumber *
	word=#TZonI  signedNumber * 
	word=#sI signedNumber *
	word=#sdotI signedNumber *
	word=#sddotI signedNumber *
	word=#sJ signedNumber *
	word=#sdotJ signedNumber *
	word=#sddotJ signedNumber * [
		| sddotJs sdotJs sJs sddotIs sdotIs sIs TZs TYs TXs FZs FYs FXs fullname assembly geoIJ block ntime nsize dataSeries markerI markerJ |
		sddotJs := stack removeLast.
		sdotJs := stack removeLast.
		sJs := stack removeLast.
		sddotIs := stack removeLast.
		sdotIs := stack removeLast.
		sIs := stack removeLast.
		TZs := stack removeLast.
		TYs := stack removeLast.
		TXs := stack removeLast.
		FZs := stack removeLast.
		FYs := stack removeLast.
		FXs := stack removeLast.
		fullname := stack removeLast.
		assembly := stack removeLast.
		ntime := assembly timeSeries size.
		nsize := ntime + 1.
		block := [:array | array size = nsize ifFalse: [self notify: 'The time series above do not have consistent sizes.' at: mark]].
		block value: sddotJs.
		block value: sdotJs.
		block value: sJs.
		block value: sddotIs.
		block value: sdotIs.
		block value: sIs.
		block value: TZs.
		block value: TYs.
		block value: TXs.
		block value: FZs.
		block value: FYs.
		block value: FXs.
		geoIJ := nil.
		geoIJ isNil ifTrue: [geoIJ := assembly jointList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly motionList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly generalConstraintSetList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		geoIJ isNil ifTrue: [geoIJ := assembly forceTorqueList detect: [:geoItem | geoItem fullName = fullname] ifNone: nil].
		block := [:i | 
			| answer |
			answer := GEOForceTorqueData new.
			answer aFIO: (StMFullColumn with: (FXs at: i) with: (FYs at: i) with: (FZs at: i)).
			answer aTIO: (StMFullColumn with: (TXs at: i) with: (TYs at: i) with: (TZs at: i)).
			answer].
		geoIJ inputData: (block value: 1).
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		geoIJ dataSeries: dataSeries.
		block := [:i | 
			| answer |
			answer := StCAD.StGeo.GEOSSdotSddotData new.
			answer s: (StMFullColumn with: (sIs at: i)).
			answer sdot: (StMFullColumn with: (sdotIs at: i)).
			answer sddot: (StMFullColumn with: (sddotIs at: i)).
			answer].
		markerI := geoIJ aMarkerI.
		markerI inputData: (block value: 1).
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		markerI dataSeries: dataSeries.
		block := [:i | 
			| answer |
			answer := StCAD.StGeo.GEOSSdotSddotData new.
			answer s: (StMFullColumn with: (sJs at: i)).
			answer sdot: (StMFullColumn with: (sdotJs at: i)).
			answer sddot: (StMFullColumn with: (sddotJs at: i)).
			answer].
		markerJ := geoIJ aMarkerJ.
		markerJ inputData: (block value: 1).
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		markerJ dataSeries: dataSeries.
		assembly]</body>

<body package="xGeo" selector="CurveMarker">CurveMarker =
	word=#CurveMarker [
		StCAD.StGeo.GEOCurveMarker new]
	Name
	word=#s signedNumber [
		| s marker |
		s := stack removeLast.
		marker := stack removeLast.
		marker sets: s.
		marker]</body>

<body package="xGeo" selector="CurveMarkers">CurveMarkers =
	word=#CurveMarkers
	CurveMarker * [
		| markers refItem |
		markers := stack removeLast.
		refItem := stack removeLast.
		refItem addCurveMarkers: markers.
		refItem]</body>

<body package="xGeo" selector="CurvePoints">CurvePoints =
	word=#CurvePoints
	word=#Number number *
	word=#s signedNumber *
	word=#x signedNumber *
	word=#y signedNumber *
	word=#z signedNumber * [
		| zs ys xs ss ns spline n rFpointsF |
		zs := stack removeLast.
		ys := stack removeLast.
		xs := stack removeLast.
		ss := stack removeLast.
		ns := stack removeLast.
		spline := stack removeLast.
		n := ns size.
		(xs size = n and: [ys size = n  and: [zs size = n]])
			ifFalse: [self notify: 'Some data points are not valid.'.].
		rFpointsF := ns class new: n.
		1 to: n do: [:i | rFpointsF at: i put: (StMFullColumn with: (xs at: i) with: (ys at: i) with: (zs at: i))].
		spline xs: ss.
		spline ys: rFpointsF.
		spline]</body>

<body package="xGeo" selector="Cut">Cut =
	word=#Cut [
		GEOExtrudedFeature new]
	word=#zStart signedNumber [
		| zStart cut |
		zStart := stack removeLast.
		cut := stack removeLast.
		cut zStart: zStart.
		cut]
	word=#zEnd signedNumber [
		| zEnd cut |
		zEnd := stack removeLast.
		cut := stack removeLast.
		cut zEnd: zEnd.
		cut]
	Sketch</body>

<body package="xGeo" selector="DataPoints">DataPoints =
	word=#DataPoints
	word=#Number number *
	word=#s signedNumber *
	word=#x signedNumber *
	word=#y signedNumber *
	word=#z signedNumber * [
		| zs ys xs ss ns spline n rFpointsF |
		zs := stack removeLast.
		ys := stack removeLast.
		xs := stack removeLast.
		ss := stack removeLast.
		ns := stack removeLast.
		spline := stack removeLast.
		n := ns size.
		(xs size = n and: [ys size = n  and: [zs size = n]])
			ifFalse: [self notify: 'Some data points are not valid.'.].
		rFpointsF := ns class new: n.
		1 to: n do: [:i | rFpointsF at: i put: (StMFullColumn with: (xs at: i) with: (ys at: i) with: (zs at: i))].
		spline xs: ss.
		spline ys: rFpointsF.
		spline]</body>

<body package="xGeo" selector="Ellipse">Ellipse =
	word=#Ellipse [
		GEOEllipse new]
	RefFrame2D
	word=#xRadius number
	word=#yRadius number [
		| yRadius xRadius ellipse |
		yRadius := stack removeLast.
		xRadius := stack removeLast.
		ellipse := stack removeLast.
		ellipse xRadius: xRadius yRadius: yRadius.
		ellipse]</body>

<body package="xGeo" selector="Extrusion">Extrusion =
	word=#Extrusion [
		GEOExtrudedFeature new]
	word=#zStart signedNumber [
		| zStart extrusion |
		zStart := stack removeLast.
		extrusion := stack removeLast.
		extrusion zStart: zStart.
		extrusion]
	word=#zEnd signedNumber [
		| zEnd extrusion |
		zEnd := stack removeLast.
		extrusion := stack removeLast.
		extrusion zEnd: zEnd.
		extrusion]
	Sketch [
		| sketch extrusion |
		sketch := stack removeLast.
		extrusion := stack removeLast.
		extrusion sketch: sketch.
		extrusion]</body>

<body package="xGeo" selector="Feature">Feature =
	Extrusion | Cut</body>

<body package="xGeo" selector="FeatureOrder">FeatureOrder =
	word=#FeatureOrder
	Feature * [
		| features anyPart |
		features := stack removeLast.
		anyPart := stack removeLast.
		anyPart addFeatureOrder: features.
		anyPart]</body>

<body package="xGeo" selector="ForceTorque">ForceTorque =
	InLineForceTorque | GeneralForceTorque</body>

<body package="xGeo" selector="ForceTorques">ForceTorques =
	word=#ForceTorques
	ForceTorque * [
		| forceTorques assembly |
		forceTorques := stack removeLast.
		assembly := stack removeLast.
		assembly addForceTorques: forceTorques.
		assembly]</body>

<body package="xGeo" selector="ForceTorqueSeries">ForceTorqueSeries =
	(word=#InlineForceTorqueSeries | word=#GeneralForceTorqueSeries) geoIJSeries</body>

<body package="xGeo" selector="FxOnI">FxOnI
	^(tokenType == #word and: [token = 'FxOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aFIeKe at: 1 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="FyOnI">FyOnI
	^(tokenType == #word and: [token = 'FyOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aFIeKe at: 2 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="FzOnI">FzOnI
	^(tokenType == #word and: [token = 'FzOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aFIeKe at: 3 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="GeneralConstraintSet">GeneralConstraintSet =
	word=#GeneralConstraintSet [
		StCAD.StGeo.GEOConstraintSet new]</body>

<body package="xGeo" selector="GeneralConstraintSets">GeneralConstraintSets =
	word=#GeneralConstraintSets
	GeneralConstraintSet * [
		| generalConstraintSets assembly |
		generalConstraintSets := stack removeLast.
		assembly := stack removeLast.
		assembly addGeneralConstraintSets: generalConstraintSets.
		assembly]</body>

<body package="xGeo" selector="GeneralConstraintSetSeries">GeneralConstraintSetSeries =
	(word=#GeneralConstraintSetSeries) geoIJSeries</body>

<body package="xGeo" selector="GeneralForceTorque">GeneralForceTorque =
	word=#GeneralForceTorque [
		StCAD.StGeo.ForceTorqueGeneral new]
	Name
	MarkerI
	MarkerJ
	FxOnI
	FyOnI
	FzOnI
	TxOnI
	TyOnI
	TzOnI
	MarkerK</body>

<body package="xGeo" selector="GeneralMotion">GeneralMotion =
	word=#GeneralMotion [
		StCAD.StGeo.GEOGeneralMotion new]
	Name
	MarkerI
	MarkerJ
	rIJI1
	rIJI2
	rIJI3
	angIJJ1
	angIJJ2
	angIJJ3
	RotationOrder</body>

<body package="xGeo" selector="GeneralSpline">GeneralSpline =
	word=#GeneralSpline [
		| spline |
		spline:= StCAD.StMath.StMGeneralSpline new.
		spline x: StMIndependentVariable new.
		spline]
	word=#Order number [
		| order spline |
		order := stack removeLast.
		spline := stack removeLast.
		spline degree: order.
		spline]
	DataPoints [
		| spline refCurve |
		spline := stack removeLast.
		refCurve := stack removeLast.
		refCurve rfCurvef: spline computeDerivatives.
		refCurve]</body>

<body package="xGeo" selector="Graphic">Graphic =
	Rectangle | Circle | Ellipse | Polyline</body>

<body package="xGeo" selector="Graphics">Graphics =
	word=#Graphics
	Graphic * [
		| graphics sketch |
		graphics := stack removeLast.
		sketch := stack removeLast.
		sketch addGraphics: graphics.
		sketch]</body>

<body package="xGeo" selector="InLineForceTorque">InLineForceTorque =
	word=#InLineForceTorque [
		StCAD.StGeo.ForceTorqueInLine new]
	Name
	MarkerI
	MarkerJ
	tension
	twist</body>

<body package="xGeo" selector="Joint">Joint =
	CurveCurveContact | PlanarJoint | RackPinionJoint | ScrewJoint | GearJoint | AngleJoint | OtherJoint</body>

<body package="xGeo" selector="Joints">Joints =
	word=#Joints
	Joint * [
		| joints assembly |
		joints := stack removeLast.
		assembly := stack removeLast.
		assembly addJoints: joints.
		assembly]</body>

<body package="xGeo" selector="JointSeries">JointSeries =
	((word=#ConstantVelocityJointSeries
	| word=#CylindricalJointSeries
	| word=#FixedJointSeries
	| word=#InLineJointSeries
	| word=#InPlaneJointSeries
	| word=#NoRotationJointSeries
	| word=#ParallelAxesJointSeries
	| word=#PerpendicularJointSeries
	| word=#PlanarJointSeries
	| word=#RackPinionJointSeries
	| word=#RevoluteJointSeries
	| word=#ScrewJointSeries
	| word=#SphericalJointSeries
	| word=#TranslationalJointSeries
	| word=#UniversalJointSeries) geoIJSeries) | CurveCurveContactSeries</body>

<body package="xGeo" selector="KinematicIJ">KinematicIJ =
	word=#KinematicIJ [
		StCAD.StGeo.GEOKineIJ new]
	Name
	MarkerI
	MarkerJ</body>

<body package="xGeo" selector="KinematicIJs">KinematicIJs =
	word=#KinematicIJs
	KinematicIJ * [
		| kinematicIJs assembly |
		kinematicIJs := stack removeLast.
		assembly := stack removeLast.
		assembly addKinematicIJs: kinematicIJs.
		assembly]</body>

<body package="xGeo" selector="Marker">Marker =
	word=#Marker [
		StCAD.StGeo.Marker new]
	Name
	RefFrame</body>

<body package="xGeo" selector="MarkerI">MarkerI
	^(tokenType == #word and: [token = 'MarkerI'])
		ifTrue: 
			[| components assembly markerI geoIJ |
			components := self nextString tokensBasedOn: $/.
			components removeFirst.
			components := components collect: [:component | component asSymbol].
			geoIJ := stack last.
			assembly := stack first.
			markerI := assembly findMarkerNamed: components.
			markerI isNil ifTrue: [self notify: 'MarkerI has not been defined.' at: mark].
			geoIJ aMarkerI: markerI.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="MarkerI1">MarkerI1 =
	word=#MarkerI
	(#/ word) * [
		| nameComponents geoIJ assembly markerI |
		nameComponents := stack removeLast collect: [:component | component asSymbol].
		geoIJ := stack removeLast.
		assembly := stack first.
		markerI := assembly findMarkerNamed: nameComponents.
		markerI isNil ifTrue: [self notify: 'MarkerI has not been defined.' at: mark].
		geoIJ aMarkerI: markerI.
		geoIJ]</body>

<body package="xGeo" selector="MarkerJ">MarkerJ
	^(tokenType == #word and: [token = 'MarkerJ'])
		ifTrue: 
			[| components assembly markerJ geoIJ |
			components := self nextString tokensBasedOn: $/.
			components removeFirst.
			components := components collect: [:component | component asSymbol].
			geoIJ := stack last.
			assembly := stack first.
			markerJ := assembly findMarkerNamed: components.
			markerJ isNil ifTrue: [self notify: 'MarkerJ has not been defined.' at: mark].
			geoIJ aMarkerJ: markerJ.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="MarkerK">MarkerK =
	word=#MarkerK
	(word=#I [#I] | word=#J [#J] | word=#O [#O]) [
		| markerK forceTorque |
		markerK := stack removeLast.
		forceTorque := stack removeLast.
		forceTorque markerK: markerK.
		forceTorque]</body>

<body package="xGeo" selector="Markers">Markers =
	word=#Markers
	Marker * [
		| markers refItem |
		markers := stack removeLast.
		refItem := stack removeLast.
		refItem addMarkers: markers.
		refItem]</body>

<body package="xGeo" selector="Motion">Motion =
	GeneralMotion | RotationMotion | TranslationMotion | AllowZRotation</body>

<body package="xGeo" selector="MotionJoint">MotionJoint =
	word=#MotionJoint
	(#/ word) * [
		| nameComponents geoIJ assembly joint |
		nameComponents := stack removeLast collect: [:component | component asSymbol].
		geoIJ := stack removeLast.
		assembly := stack first.
		joint := assembly jointList detect: [:jt | jt name = nameComponents last].
		joint isNil ifTrue: [self notify: 'MotionJoint has not been defined.' at: mark].
		geoIJ aMarkerI: joint aMarkerI.
		geoIJ aMarkerJ: joint aMarkerJ.
		geoIJ]</body>

<body package="xGeo" selector="Motions">Motions =
	word=#Motions
	Motion * [
		| motions assembly |
		motions := stack removeLast.
		assembly := stack removeLast.
		assembly addMotions: motions.
		assembly]</body>

<body package="xGeo" selector="MotionSeries">MotionSeries =
	(word=#RotationalMotionSeries | word=#TranslationalMotionSeries | word=#GeneralMotionSeries) geoIJSeries</body>

<body package="xGeo" selector="rIJI1">rIJI1
	^(tokenType == #word and: [token = 'rIJI1']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion xIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="rIJI2">rIJI2
	^(tokenType == #word and: [token = 'rIJI2']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion yIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="rIJI3">rIJI3
	^(tokenType == #word and: [token = 'rIJI3']) 
		ifTrue: 
			[| aGeneralMotion function |
			aGeneralMotion := stack last.
			function := StCAD.StMath.BasicUserFunction 
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			aGeneralMotion zIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="RotationOrder">RotationOrder =
	word=#RotationOrder number number number [
		| axis3 axis2 axis1 aGeneralMotion |
		axis3 := stack removeLast.
		axis2 := stack removeLast.
		axis1 := stack removeLast.
		aGeneralMotion := stack removeLast.
		aGeneralMotion rotOrder: (Array with: axis1 with: axis2 with: axis3).
		aGeneralMotion]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>geometry3</category>

<body package="xGeo" selector="AllowZRotation">AllowZRotation =
	word=#AllowRotation [
		StCAD.StGeo.GEOAllowZRotation new]
	Name
	MotionJoint</body>

<body package="xGeo" selector="Name">Name
	^(tokenType == #word and: [token = 'Name'])
		ifTrue: 
			[| geoItem name |
			geoItem := stack last.
			name := self nextString.
			geoItem name: name.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="Name1">Name1 =
	word=#Name word [
		| assembly name |
		name := stack removeLast.
		assembly := stack removeLast.
		assembly name: name.
		assembly]</body>

<body package="xGeo" selector="Notes">Notes
	^(tokenType == #word and: [token = 'Notes'])
		ifTrue: 
			[| assembly notes |
			assembly := stack last.
			notes := self nextString expandMacros copyWithout: $".
			assembly notes: (Text readFrom: notes).
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="Omega3D">Omega3D =
	word=#Omega3D signedNumber signedNumber signedNumber [
		| omeOfO3 omeOfO2 omeOfO1 refFrame omeOfO |
		omeOfO3 := stack removeLast.
		omeOfO2 := stack removeLast.
		omeOfO1 := stack removeLast.
		refFrame := stack removeLast.
		omeOfO := StMFullColumn new: 3.
		omeOfO at: 1 put: omeOfO1.
		omeOfO at: 2 put: omeOfO2.
		omeOfO at: 3 put: omeOfO3.
		refFrame omeOfO: omeOfO.
		refFrame]</body>

<body package="xGeo" selector="OtherJoint">OtherJoint
	| geoClass |
	(tokenType == #word and: [(geoClass := NameToGEOdict at: token asSymbol) notNil])
		ifTrue: 
			[self scanToken.
			stack addLast: geoClass new.
			self Name
				ifTrue: 
					[self MarkerI
						ifTrue: 
							[self MarkerJ ifTrue: [^true].
							^self expected: 'MarkerJ'].
					^self expected: 'MarkerI'].
			^self expected: 'Name'].
	^false</body>

<body package="xGeo" selector="Part">Part =
	word=#Part [
		GEOPart new]
	Name
	RefFrame
	FeatureOrder
	PrincipalMassMarker
	RefPoints
	RefCurves
	RefSurfaces</body>

<body package="xGeo" selector="Parts">Parts =
	word=#Parts
	Part * [
		| parts assembly |
		parts := stack removeLast.
		assembly := stack removeLast.
		assembly addParts: parts.
		assembly]</body>

<body package="xGeo" selector="PartSeries">PartSeries =
	(word=#AssemblySeries | word=#PartSeries) [
		| fullname |
		fullname := '/' , self nextString.
		self scanToken.
		fullname asSymbol]
	word=#X signedNumber *
	word=#Y signedNumber *
	word=#Z signedNumber *
	word=#Bryantx signedNumber *
	word=#Bryanty signedNumber *
	word=#Bryantz signedNumber *
	word=#VX signedNumber *
	word=#VY signedNumber *
	word=#VZ signedNumber *
	word=#OmegaX signedNumber *
	word=#OmegaY signedNumber *
	word=#OmegaZ signedNumber *
	word=#AX signedNumber *
	word=#AY signedNumber *
	word=#AZ signedNumber *
	word=#AlphaX signedNumber *
	word=#AlphaY signedNumber *
	word=#AlphaZ signedNumber * [
		| AlphaZs AlphaYs AlphaXs AZs AYs AXs OmegaZs OmegaYs OmegaXs VZs VYs VXs Bryantzs Bryantys Bryantxs Zs Ys Xs fullname assembly part block ntime nsize dataSeries |
		AlphaZs := stack removeLast.
		AlphaYs := stack removeLast.
		AlphaXs := stack removeLast.
		AZs := stack removeLast.
		AYs := stack removeLast.
		AXs := stack removeLast.
		OmegaZs := stack removeLast.
		OmegaYs := stack removeLast.
		OmegaXs := stack removeLast.
		VZs := stack removeLast.
		VYs := stack removeLast.
		VXs := stack removeLast.
		Bryantzs := stack removeLast.
		Bryantys := stack removeLast.
		Bryantxs := stack removeLast.
		Zs := stack removeLast.
		Ys := stack removeLast.
		Xs := stack removeLast.
		fullname := stack removeLast.
		assembly := stack removeLast.
		ntime := assembly timeSeries size.
		nsize := ntime + 1.
		block := [:array | array size = nsize ifFalse: [self notify: 'The time series above do not have consistent sizes.' at: mark]].
		block value: AlphaZs.
		block value: AlphaYs.
		block value: AlphaXs.
		block value: AZs.
		block value: AYs.
		block value: AXs.
		block value: OmegaZs.
		block value: OmegaYs.
		block value: OmegaXs.
		block value: VZs.
		block value: VYs.
		block value: VXs.
		block value: Bryantzs.
		block value: Bryantys.
		block value: Bryantxs.
		block value: Zs.
		block value: Ys.
		block value: Xs.
		part := assembly fullName = fullname 
				ifTrue: [assembly] 
				ifFalse: [assembly partList detect: [:anyPart | anyPart fullName = fullname]].
		block := [:i | 
			| answer |
			answer := GEOPosVelAccData new.
			answer rOfO: (StMFullColumn with: (Xs at: i) with: (Ys at: i) with: (Zs at: i)).
			answer aAOf: ((StCAD.StGeo.GEOEulerAnglesxyz with: (Bryantxs at: i) with: (Bryantys at: i) with: (Bryantzs at: i)) calc; aA).
			answer vOfO: (StMFullColumn with: (VXs at: i) with: (VYs at: i) with: (VZs at: i)).
			answer omeOfO: (StMFullColumn with: (OmegaXs at: i) with: (OmegaYs at: i) with: (OmegaZs at: i)).
			answer aOfO: (StMFullColumn with: (AXs at: i) with: (AYs at: i) with: (AZs at: i)).
			answer alpOfO: (StMFullColumn with: (AlphaXs at: i) with: (AlphaYs at: i) with: (AlphaZs at: i)).
			answer].
		part inputData: (block value: 1).
		ntime := assembly timeSeries size.
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		part dataSeries: dataSeries.
		assembly]</body>

<body package="xGeo" selector="PartSeries1">PartSeries1 =
	(word=#AssemblySeries | word=#PartSeries) (#/ word) * [
		| fullname |
		fullname := ''.
		stack removeLast do: [:name | fullname := fullname , '/' , name].
		fullname asSymbol]
	word=#X signedNumber *
	word=#Y signedNumber *
	word=#Z signedNumber *
	word=#Bryantx signedNumber *
	word=#Bryanty signedNumber *
	word=#Bryantz signedNumber *
	word=#VX signedNumber *
	word=#VY signedNumber *
	word=#VZ signedNumber *
	word=#OmegaX signedNumber *
	word=#OmegaY signedNumber *
	word=#OmegaZ signedNumber *
	word=#AX signedNumber *
	word=#AY signedNumber *
	word=#AZ signedNumber *
	word=#AlphaX signedNumber *
	word=#AlphaY signedNumber *
	word=#AlphaZ signedNumber * [
		| AlphaZs AlphaYs AlphaXs AZs AYs AXs OmegaZs OmegaYs OmegaXs VZs VYs VXs Bryantzs Bryantys Bryantxs Zs Ys Xs fullname assembly part block ntime nsize dataSeries |
		AlphaZs := stack removeLast.
		AlphaYs := stack removeLast.
		AlphaXs := stack removeLast.
		AZs := stack removeLast.
		AYs := stack removeLast.
		AXs := stack removeLast.
		OmegaZs := stack removeLast.
		OmegaYs := stack removeLast.
		OmegaXs := stack removeLast.
		VZs := stack removeLast.
		VYs := stack removeLast.
		VXs := stack removeLast.
		Bryantzs := stack removeLast.
		Bryantys := stack removeLast.
		Bryantxs := stack removeLast.
		Zs := stack removeLast.
		Ys := stack removeLast.
		Xs := stack removeLast.
		fullname := stack removeLast.
		assembly := stack removeLast.
		ntime := assembly timeSeries size.
		nsize := ntime + 1.
		block := [:array | array size = nsize ifFalse: [self notify: 'The time series above do not have consistent sizes.' at: mark]].
		block value: AlphaZs.
		block value: AlphaYs.
		block value: AlphaXs.
		block value: AZs.
		block value: AYs.
		block value: AXs.
		block value: OmegaZs.
		block value: OmegaYs.
		block value: OmegaXs.
		block value: VZs.
		block value: VYs.
		block value: VXs.
		block value: Bryantzs.
		block value: Bryantys.
		block value: Bryantxs.
		block value: Zs.
		block value: Ys.
		block value: Xs.
		part := assembly fullName = fullname 
				ifTrue: [assembly] 
				ifFalse: [assembly partList detect: [:anyPart | anyPart fullName = fullname]].
		block := [:i | 
			| answer |
			answer := GEOPosVelAccData new.
			answer rOfO: (StMFullColumn with: (Xs at: i) with: (Ys at: i) with: (Zs at: i)).
			answer aAOf: ((StCAD.StGeo.GEOEulerAnglesxyz with: (Bryantxs at: i) with: (Bryantys at: i) with: (Bryantzs at: i)) calc; aA).
			answer vOfO: (StMFullColumn with: (VXs at: i) with: (VYs at: i) with: (VZs at: i)).
			answer omeOfO: (StMFullColumn with: (OmegaXs at: i) with: (OmegaYs at: i) with: (OmegaZs at: i)).
			answer aOfO: (StMFullColumn with: (AXs at: i) with: (AYs at: i) with: (AZs at: i)).
			answer alpOfO: (StMFullColumn with: (AlphaXs at: i) with: (AlphaYs at: i) with: (AlphaZs at: i)).
			answer].
		part inputData: (block value: 1).
		ntime := assembly timeSeries size.
		dataSeries := OrderedCollection new: ntime.
		1 to: ntime do: [:i | dataSeries add: (block value: i + 1)].
		part dataSeries: dataSeries.
		assembly]</body>

<body package="xGeo" selector="PlanarJoint">PlanarJoint =
	word=#PlanarJoint [
		StCAD.StGeo.GEOPlanarJoint new]
	Name
	MarkerI
	MarkerJ
	word=#offset signedNumber [
		| offset joint |
		offset := stack removeLast.
		joint := stack removeLast.
		joint offset: offset.
		joint]</body>

<body package="xGeo" selector="Polyline">Polyline =
	word=#Polyline [
		GEOPolyline new]
	RefFrame2D
	Vertices</body>

<body package="xGeo" selector="Position2D">Position2D =
	word=#Position2D signedNumber signedNumber [
		| y x refFrame rFfF |
		y := stack removeLast.
		x := stack removeLast.
		refFrame := stack removeLast.
		rFfF := refFrame rFfF.
		rFfF at: 1 put: x.
		rFfF at: 2 put: y.
		rFfF at: 3 put: 0.0d.
		refFrame]</body>

<body package="xGeo" selector="Position3D">Position3D =
	word=#Position3D signedNumber signedNumber signedNumber [
		| z y x refFrame rFfF |
		z := stack removeLast.
		y := stack removeLast.
		x := stack removeLast.
		refFrame := stack removeLast.
		rFfF := refFrame rFfF.
		rFfF at: 1 put: x.
		rFfF at: 2 put: y.
		rFfF at: 3 put: z.
		refFrame]</body>

<body package="xGeo" selector="PrincipalMassMarker">PrincipalMassMarker =
	word=#PrincipalMassMarker [
		StCAD.StGeo.GEOMassMarker new]
	Name
	RefFrame
	word=#Mass number [
		| mass massMarker |
		mass := stack removeLast.
		massMarker := stack removeLast.
		massMarker mass: mass.
		massMarker]
	word=#MomentOfInertias number number number [
		| aJppz aJppy aJppx massMarker |
		aJppz := stack removeLast.
		aJppy := stack removeLast.
		aJppx := stack removeLast.
		massMarker := stack removeLast.
		massMarker aJppx: aJppx.
		massMarker aJppy: aJppy.
		massMarker aJppz: aJppz.
		massMarker]
	word=#Density number [
		| density massMarker |
		density := stack removeLast.
		massMarker := stack removeLast.
		massMarker density: density.
		massMarker]
	[
		| massMarker part |
		massMarker := stack removeLast.
		part := stack removeLast.
		massMarker container: part.
		part massMarker: massMarker.
		massMarker refFrame refFrame: part refFrame.
		massMarker guideFrame: part refFrame.
		part]</body>

<body package="xGeo" selector="RackPinionJoint">RackPinionJoint =
	word=#RackPinionJoint [
		StCAD.StGeo.GEORackPinJoint new]
	Name
	MarkerI
	MarkerJ
	word=#pitchRadius signedNumber [
		| pitchRadius joint |
		pitchRadius := stack removeLast.
		joint := stack removeLast.
		joint pitchRadius: pitchRadius.
		joint]</body>

<body package="xGeo" selector="Rectangle">Rectangle =
	word=#Rectangle [
		GEORectangle new]
	RefFrame2D
	word=#xLength number 
	word=#yLength number [
		| yLength xLength rectangle |
		yLength := stack removeLast.
		xLength := stack removeLast.
		rectangle := stack removeLast.
		rectangle xLength: xLength; yLength: yLength.
		rectangle]</body>

<body package="xGeo" selector="RefCurve">RefCurve =
	word=#RefCurve [
		StCAD.StGeo.RefCurve new]
	RefFrame
	GeneralSpline
	CurveMarkers</body>

<body package="xGeo" selector="RefCurves">RefCurves =
	word=#RefCurves
	RefCurve * [
		| refCurves anyPart |
		refCurves := stack removeLast.
		anyPart := stack removeLast.
		anyPart addRefCurves: refCurves.
		anyPart]</body>

<body package="xGeo" selector="RefFrame">RefFrame =
	[stack last refFrame]
	null
	Position3D
	RotationMatrix
	(Velocity3D Omega3D | )
	[stack removeLast].</body>

<body package="xGeo" selector="RefFrame2D">RefFrame2D =
	[stack last refFrame]
	null
	Position2D
	Angle
	[stack removeLast].</body>

<body package="xGeo" selector="RefPoint">RefPoint =
	word=#RefPoint [
		StCAD.StGeo.RefPoint new]
	RefFrame
	Markers</body>

<body package="xGeo" selector="RefPoints">RefPoints =
	word=#RefPoints
	RefPoint * [
		| refPoints anyPart |
		refPoints := stack removeLast.
		anyPart := stack removeLast.
		anyPart addRefPoints: refPoints.
		anyPart]</body>

<body package="xGeo" selector="RefSurface">RefSurface =
	word=#RefSurface [
		StCAD.StGeo.RefSurface new]
	RefFrame
	SurfaceMarkers</body>

<body package="xGeo" selector="RefSurfaces">RefSurfaces =
	word=#RefSurfaces
	RefSurface * [
		| refSurfaces anyPart |
		refSurfaces := stack removeLast.
		anyPart := stack removeLast.
		anyPart addRefSurfaces: refSurfaces.
		anyPart]</body>

<body package="xGeo" selector="RotationMatrix">RotationMatrix =
	word=#RotationMatrix 
		signedNumber signedNumber signedNumber 
		signedNumber signedNumber signedNumber 
		signedNumber signedNumber signedNumber [
			| a11 a12 a13 a21 a22 a23 a31 a32 a33 refFrame aAFf |
			a33 := stack removeLast.
			a32 := stack removeLast.
			a31 := stack removeLast.
			a23 := stack removeLast.
			a22 := stack removeLast.
			a21 := stack removeLast.
			a13 := stack removeLast.
			a12 := stack removeLast.
			a11 := stack removeLast.
			refFrame := stack removeLast.
			aAFf := refFrame aAFf.
			(aAFf at: 1) at: 1 put: a11; at: 2 put: a12; at: 3 put: a13.
			(aAFf at: 2) at: 1 put: a21; at: 2 put: a22; at: 3 put: a23.
			(aAFf at: 3) at: 1 put: a31; at: 2 put: a32; at: 3 put: a33.
			refFrame]</body>

<body package="xGeo" selector="RotationMotion">RotationMotion =
	word=#RotationalMotion [
		StCAD.StGeo.GEORotationalMotion new]
	Name
	(MarkerI MarkerJ |)
	MotionJoint
	RotationZ</body>

<body package="xGeo" selector="RotationZ">RotationZ
	^(tokenType == #word and: [token = 'RotationZ'])
		ifTrue: 
			[| motion function |
			motion := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			motion phiIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="ScrewJoint">ScrewJoint =
	word=#ScrewJoint [
		StCAD.StGeo.GEOScrewJoint new]
	Name
	MarkerI
	MarkerJ
	word=#pitch signedNumber [
		| pitch joint |
		pitch := stack removeLast.
		joint := stack removeLast.
		joint pitch: pitch.
		joint]</body>

<body package="xGeo" selector="SimulationParameters">SimulationParameters =
	word=#SimulationParameters [
		StCAD.StGeo.GEOSimulationData new]
	word=#tstart number 
	word=#tend number 
	word=#hmin number 
	word=#hmax number 
	word=#hout number 
	word=#errorTol number [
		| errorTol hout hmax hmin tend tstart simData assembly |
		errorTol := stack removeLast.
		hout := stack removeLast.
		hmax := stack removeLast.
		hmin := stack removeLast.
		tend := stack removeLast.
		tstart := stack removeLast.
		simData := stack removeLast.
		assembly := stack removeLast.
		simData tstart: tstart; tend: tend; hmin: hmin; hmax: hmax; hout: hout; errorTol: errorTol.
		assembly aSimulationData: simData.
		assembly]</body>

<body package="xGeo" selector="Sketch">Sketch =
	word=#Sketch [
		GEOSketch new]
	Name
	RefFrame
	Graphics</body>

<body package="xGeo" selector="TimeSeries">TimeSeries =
	word=#TimeSeries
	word=#Number word=#Input number *
	word=#Time word=#Input signedNumber * [
		| times numbers assembly |
		times := stack removeLast.
		numbers := stack removeLast.
		assembly := stack removeLast.
		assembly timeSeries: times.
		assembly]
	PartSeries * .
	JointSeries * .
	MotionSeries * .
	GeneralConstraintSetSeries * .
	ForceTorqueSeries * .</body>

<body package="xGeo" selector="TranslationMotion">TranslationMotion =
	word=#TranslationalMotion [
		StCAD.StGeo.GEOTranslationalMotion new]
	Name
	MotionJoint
	TranslationZ</body>

<body package="xGeo" selector="TranslationZ">TranslationZ
	^(tokenType == #word and: [token = 'TranslationZ'])
		ifTrue: 
			[| motion function |
			motion := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			motion zIJ: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="TxOnI">TxOnI
	^(tokenType == #word and: [token = 'TxOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aTIeKe at: 1 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="TyOnI">TyOnI
	^(tokenType == #word and: [token = 'TyOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aTIeKe at: 2 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="TzOnI">TzOnI
	^(tokenType == #word and: [token = 'TzOnI'])
		ifTrue: 
			[| forceTorque function |
			forceTorque := stack last.
			function := StCAD.StMath.BasicUserFunction
						with: self nextString expandMacros
						myUnit: 1.0d
						units: StCAD.StMath.StMUnits new.
			forceTorque aTIeKe at: 3 put: function.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="Velocity3D">Velocity3D =
	word=#Velocity3D signedNumber signedNumber signedNumber [
		| vOfO1 vOfO2 vOfO3 refFrame vOfO |
		vOfO3 := stack removeLast.
		vOfO2 := stack removeLast.
		vOfO1 := stack removeLast.
		refFrame := stack removeLast.
		vOfO := StMFullColumn new: 3.
		vOfO at: 1 put: vOfO1.
		vOfO at: 2 put: vOfO2.
		vOfO at: 3 put: vOfO3.
		refFrame vOfO: vOfO.
		refFrame]</body>

<body package="xGeo" selector="Vertices">Vertices =
	word=#Vertices
	word=#Number number *
	word=#x signedNumber *
	word=#y signedNumber * [
		| ys xs ns polyline n rfpointsf |
		ys := stack removeLast.
		xs := stack removeLast.
		ns := stack removeLast.
		polyline := stack removeLast.
		n := ns size.
		(xs size = n and: [ys size = n]) 
			ifFalse: [self notify: 'Some vertices are not valid.'.].
		rfpointsf := ns class new: n.
		1 to: n do: [:i | rfpointsf at: i put: (StMFullColumn with: (xs at: i) with: (ys at: i) with: 0.0d)].
		polyline rfpointsf: rfpointsf.
		polyline]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id> <category>error handling</category>

<body package="xGeo" selector="expected:">expected: aString 
	"Notify a problem at token 'here'"

	^self notify: aString , ' expected -&gt;' at: mark</body>

<body package="xGeo" selector="notify:">notify: aString 
	"Notify problem at token starting 'here'"

	^self notify: aString at: mark</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOContainedItem class</class-id> <category>instance creation</category>

<body package="xGeo" selector="new">new
	^super new initialize</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getMbDObject;
		add: #getInputData;
		add: #getDataSeries;
		add: #getDiscontinuities;
		add: #getChartTypes;
		add: #getNotes;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing is default."</body>

<body package="xGeo" selector="release">release
	container := nil.
	super release</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>memento</category>

<body package="xGeo" selector="storeMemento:for:">storeMemento: aMemento for: anObject 
	container notNil ifTrue: [container storeMemento: aMemento for: anObject]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>testing</category>

<body package="xGeo" selector="isAssembly">isAssembly
	^false</body>

<body package="xGeo" selector="isCutable">isCutable
	^true</body>

<body package="xGeo" selector="isFace">isFace
	^false</body>

<body package="xGeo" selector="isGeneralConstraintSet">isGeneralConstraintSet
	^false</body>

<body package="xGeo" selector="isInterface">isInterface
	^false</body>

<body package="xGeo" selector="isJoint">isJoint
	^false</body>

<body package="xGeo" selector="isKineIJ">isKineIJ
	^false</body>

<body package="xGeo" selector="isMotion">isMotion
	^false</body>

<body package="xGeo" selector="isPart">isPart
	^false</body>

<body package="xGeo" selector="isPlanar">isPlanar
	^false</body>

<body package="xGeo" selector="isRobotAxis">isRobotAxis
	^false</body>

<body package="xGeo" selector="isSketch">isSketch
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>accessing</category>

<body package="xGeo" selector="addCurrentStateToDataSeries">addCurrentStateToDataSeries
	| data |
	data := self dataFromCurrentState.
	self dataSeries add: data</body>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	"Do nothing."</body>

<body package="xGeo" selector="aInputData">aInputData
	| answer |
	answer := self triggerEvent: #getInputData.
	^answer notNil 
		ifTrue: [answer]
		ifFalse: 
			[self storeInputState.
			self triggerEvent: #getInputData]</body>

<body package="xGeo" selector="anyPart">anyPart
	^container anyPart</body>

<body package="xGeo" selector="assembly">assembly
	^container assembly</body>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := StCAD.StGeo.GEOTreeNode new.
	answer geoItem: self.
	answer children: Core.List new.
	answer displayString: self name.
	^answer</body>

<body package="xGeo" selector="aSup">aSup
	^container</body>

<body package="xGeo" selector="aSup:">aSup: aaSup 
	container := aaSup.
	^aaSup</body>

<body package="xGeo" selector="boundingBox">boundingBox
	self subclassResponsibility</body>

<body package="xGeo" selector="chartTypes">chartTypes
	^self triggerEvent: #getChartTypes</body>

<body package="xGeo" selector="chartTypes:">chartTypes: chartTypes 
	self removeActionsForEvent: #getChartTypes.
	chartTypes notNil ifTrue: [self
			when: #getChartTypes
			ask: chartTypes
			perform: #yourself]</body>

<body package="xGeo" selector="connectorList:">connectorList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="container">container
	^container</body>

<body package="xGeo" selector="container:">container: geoItem 
	container := geoItem</body>

<body package="xGeo" selector="dataSeries">dataSeries
	| answer |
	answer := self triggerEvent: #getDataSeries.
	answer isNil 
		ifTrue: 
			[answer := OrderedCollection new.
			self dataSeries: answer].
	^answer</body>

<body package="xGeo" selector="dataSeries:">dataSeries: dataSeries 
	self removeActionsForEvent: #getDataSeries.
	dataSeries notNil ifTrue: [self
			when: #getDataSeries
			ask: dataSeries
			perform: #yourself]</body>

<body package="xGeo" selector="discontinuities">discontinuities
	^self triggerEvent: #getDiscontinuities</body>

<body package="xGeo" selector="discontinuities:">discontinuities: discontinuities 
	self removeActionsForEvent: #getDiscontinuities.
	discontinuities notNil ifTrue: [self
			when: #getDiscontinuities
			ask: discontinuities
			perform: #yourself]</body>

<body package="xGeo" selector="fullName">fullName
	| stream |
	stream := WriteStream on: (String new: 256).
	self fullpath do: [:node | (node respondsTo: #name)
			ifTrue: [node name isString
					ifTrue: 
						[stream nextPut: $/.
						stream nextPutAll: node name]]].
	^stream contents asSymbol</body>

<body package="xGeo" selector="fullNamePOV">fullNamePOV
	| stream |
	stream := WriteStream on: (String new: 256).
	self fullpath do: 
			[:node | 
			(node respondsTo: #name) 
				ifTrue: 
					[node name isString 
						ifTrue: 
							[stream nextPut: $_.
							stream nextPutAll: node name]]].
	^stream contents asSymbol</body>

<body package="xGeo" selector="fullpath">fullpath
	| fullpath |
	fullpath := container isNil
				ifTrue: [OrderedCollection new]
				ifFalse: [container fullpath].
	fullpath add: self.
	^fullpath</body>

<body package="xGeo" selector="functionParser">functionParser
	| parser |
	parser := FunctionParser new.
	parser container: self.
	parser initVariables.
	parser initgeoIJs.
	^parser</body>

<body package="xGeo" selector="geoTime">geoTime
	^container == nil
		ifTrue: [nil]
		ifFalse: [container geoTime]</body>

<body package="xGeo" selector="inputData">inputData
	| answer |
	answer := self triggerEvent: #getInputData.
	^answer notNil 
		ifTrue: [answer]
		ifFalse: 
			[self storeInputState.
			self triggerEvent: #getInputData]</body>

<body package="xGeo" selector="inputData:">inputData: inputData 
	self removeActionsForEvent: #getInputData.
	inputData notNil ifTrue: [self
			when: #getInputData
			ask: inputData
			perform: #yourself]</body>

<body package="xGeo" selector="interface">interface
	container == nil ifTrue: [^nil].
	^container interface</body>

<body package="xGeo" selector="logString:">logString: string 
	container logString: string</body>

<body package="xGeo" selector="mbdClass">mbdClass
	^self class mbdClass</body>

<body package="xGeo" selector="mbdObject">mbdObject
	| answer |
	^(answer := self triggerEvent: #getMbDObject) notNil
		ifTrue: [answer]
		ifFalse: 
			[self createMbD.
			self mbdObject]</body>

<body package="xGeo" selector="mbdObject:">mbdObject: mbdObject 
	self removeActionsForEvent: #getMbDObject.
	mbdObject notNil ifTrue: [self
			when: #getMbDObject
			ask: mbdObject
			perform: #yourself]</body>

<body package="xGeo" selector="mbdUnits">mbdUnits
	^container == nil
		ifTrue: [nil]
		ifFalse: [container mbdUnits]</body>

<body package="xGeo" selector="nameString">nameString
	^self class nameString</body>

<body package="xGeo" selector="newDataSeries">newDataSeries
	self dataSeries: OrderedCollection new</body>

<body package="xGeo" selector="notes">notes
	^self triggerEvent: #getNotes</body>

<body package="xGeo" selector="notes:">notes: notes 
	self removeActionsForEvent: #getNotes.
	notes notNil ifTrue: [self
			when: #getNotes
			ask: notes
			perform: #yourself]</body>

<body package="xGeo" selector="part">part
	^container part</body>

<body package="xGeo" selector="plotTypes">plotTypes
	^self triggerEvent: #getChartTypes</body>

<body package="xGeo" selector="textCollector">textCollector
	^container textCollector</body>

<body package="xGeo" selector="timeSeries">timeSeries
	container == nil ifTrue: [^nil].
	^container timeSeries</body>

<body package="xGeo" selector="treeNodesBlock">treeNodesBlock
	^
	[:items :displayString | 
	| child list |
	child := StCAD.StGeo.GEOTreeNode new.
	child geoItem: items.
	list := Core.List new: items size.
	items do: [:item | list add: item asTreeNode].
	list sortWith: 
			[:node1 :node2 | 
			node1 geoItem name ifNil: [true] ifNotNil: [:a | a &lt;= node2 geoItem name]].
	child children: list.
	child displayString: displayString.
	child]</body>

<body package="xGeo" selector="withUnits:">withUnits: argUnits 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>copying</category>

<body package="xGeo" selector="frozenCopy">frozenCopy
	"Used in handle tracking."

	^self copy</body>

<body package="xGeo" selector="preSave">preSave
	| go mbd |
	go := self triggerEvent: #getCADObject.
	self removeActionsForEvent: #getCADObject.
	go notNil ifTrue: [self removeAllActionsWithReceiver: go].
	mbd := self triggerEvent: #getMbDObject.
	self removeActionsForEvent: #getMbDObject.
	mbd notNil ifTrue: [self removeAllActionsWithReceiver: mbd]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>modeling</category>

<body package="xGeo" selector="postBuildSolidModelFrom:">postBuildSolidModelFrom: geoPart 
	container postBuildSolidModelFrom: geoPart</body>

<body package="xGeo" selector="preBuildSolidModelFrom:">preBuildSolidModelFrom: geoPart 
	container notNil ifTrue: [container preBuildSolidModelFrom: geoPart]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>ops on self</category>

<body package="xGeo" selector="refFrameChanged">refFrameChanged
	self triggerEvent: #refFrameChanged</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>printing</category>

<body package="xGeo" selector="printOn:">printOn: aStream 
	super printOn: aStream.
	aStream
		nextPut: $(;
		nextPutAll: self name;
		nextPut: $)</body>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	self subclassResponsibility</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOContainedItem</class-id> <category>calc</category>

<body package="xGeo" selector="calcBoundingBox">calcBoundingBox
	self notYetImplemented</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGeneralForce class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOSpringDamperTorque 
	(eventTable container markerI markerJ markerK aFIeKe) 
	to 
	StCAD.StGeo.ForceTorqueGeneral 
	(eventTable container markerI markerJ markerK aFIeKe aTIeKe)"

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.ForceTorqueGeneral basicNew.
			^
			[:oldObj | 
			| new markerk aFIeKe |
			new := Array new: 7.
			new
				replaceFrom: 1
				to: 4
				with: oldObj
				startingAt: 1.
			StCAD.StMath.StMUnits new.
			markerk := oldObj at: oldObj size - 1.
			aFIeKe := oldObj at: oldObj size.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj markerK: markerk.
			oldObj aFIeKe: aFIeKe.
			oldObj aTIeKe: (StCAD.StMath.StMFullColumn new: 3).
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSolidModelingItem</class-id> <category>accessing</category>

<body package="xGeo" selector="rDfD">rDfD
	^container rDfD</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOWingedEdge</class-id> <category>accessing</category>

<body package="xGeo" selector="edge11">edge11
	^edge11</body>

<body package="xGeo" selector="edge11:">edge11: edge 
	edge11 := edge</body>

<body package="xGeo" selector="edge12">edge12
	^edge12</body>

<body package="xGeo" selector="edge12:">edge12: edge 
	edge12 := edge</body>

<body package="xGeo" selector="edge21">edge21
	^edge21</body>

<body package="xGeo" selector="edge21:">edge21: edge 
	edge21 := edge</body>

<body package="xGeo" selector="edge22">edge22
	^edge22</body>

<body package="xGeo" selector="edge22:">edge22: edge 
	edge22 := edge</body>

<body package="xGeo" selector="face12">face12
	^face12</body>

<body package="xGeo" selector="face12:">face12: face 
	face12 := face</body>

<body package="xGeo" selector="face21">face21
	^face21</body>

<body package="xGeo" selector="face21:">face21: face 
	face21 := face</body>

<body package="xGeo" selector="facePlaneFor:">facePlaneFor: face</body>

<body package="xGeo" selector="faceVertexsFor:">faceVertexsFor: face 
	| vertexs |
	vertexs := OrderedCollection new.
	self faceVertexsFor: face in: vertexs.
	^vertexs</body>

<body package="xGeo" selector="faceVertexsFor:in:">faceVertexsFor: face in: vertexs 
	| firstVertex nextVertex nextEdges |
	face == face12
		ifTrue: 
			[firstVertex := vertex1.
			nextVertex := vertex2.
			nextEdges := Array with: edge21 with: edge22]
		ifFalse: [face == face21
				ifTrue: 
					[firstVertex := vertex2.
					nextVertex := vertex1.
					nextEdges := Array with: edge11 with: edge12]
				ifFalse: [^self]].
	vertexs add: firstVertex.
	nextVertex == (vertexs at: 1) ifFalse: ["Continue till end of loop is found."
		nextEdges do: [:edge | edge faceVertexsFor: face in: vertexs]]</body>

<body package="xGeo" selector="vertex1">vertex1
	^vertex1</body>

<body package="xGeo" selector="vertex1:">vertex1: vertex 
	vertex1 := vertex</body>

<body package="xGeo" selector="vertex2">vertex2
	^vertex2</body>

<body package="xGeo" selector="vertex2:">vertex2: vertex 
	vertex2 := vertex</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWingedEdge</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	"Do nothing. Work done by vertexs and faces."

	</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOItem class</class-id> <category>instance creation</category>

<body package="xGeo" selector="new">new
	^super new initialize</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOItem</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	self subclassResponsibility</body>

<body package="xGeo" selector="initializeGlobally">initializeGlobally
	self subclassResponsibility</body>

<body package="xGeo" selector="initializeLocally">initializeLocally
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMomentsOfVolume class</class-id> <category>instance creation</category>

<body package="xGeo" selector="newWithMoments:">newWithMoments: col 
	^super basicNew moments: col</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMomentsOfVolume</class-id> <category>accessing</category>

<body package="xGeo" selector="aAPp">aAPp
	^aAPp</body>

<body package="xGeo" selector="aJPP">aJPP
	^aJPP</body>

<body package="xGeo" selector="aJpp">aJpp
	^aJpp</body>

<body package="xGeo" selector="moments:">moments: col 
	m1 := col at: 1.
	mX := col at: 2.
	mY := col at: 3.
	mZ := col at: 4.
	mXX := col at: 5.
	mYY := col at: 6.
	mZZ := col at: 7.
	mXY := col at: 8.
	mXZ := col at: 9.
	mYZ := col at: 10.
	self calc</body>

<body package="xGeo" selector="rPcP">rPcP
	^rPcP</body>

<body package="xGeo" selector="vJpp">vJpp
	^aJpp</body>

<body package="xGeo" selector="volume">volume
	^m1</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMomentsOfVolume</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	| solver |
	self calcrPcP.
	self calcaJPP.
	solver := GEOInertiaMatrixSolver new.
	solver m: m1.
	solver aJPP: aJPP.
	solver rPcmP: rPcP.
	solver calc.
	aJpp := solver aJpp.
	aAPp := solver aAPp</body>

<body package="xGeo" selector="calcaJPP">calcaJPP
	aJPP := StMFullMatrix new: 3 by: 3.
	aJPP at: 1 and: 1 put: mYY + mZZ.
	aJPP at: 2 and: 2 put: mXX + mZZ.
	aJPP at: 3 and: 3 put: mXX + mYY.
	aJPP at: 1 and: 2 put: mXY negated.
	aJPP at: 1 and: 3 put: mXZ negated.
	aJPP at: 2 and: 3 put: mYZ negated.
	aJPP symLowerWithUpper</body>

<body package="xGeo" selector="calcrPcP">calcrPcP
	"P to centroid in P components."

	rPcP := m1 &gt; StMMachineAccuracy OfDoubleTimesFour 
				ifTrue: 
					[StMFullColumn 
						with: mX / m1
						with: mY / m1
						with: mZ / m1]
				ifFalse: [StMFullColumn zero: 3]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMomentsOfVolume</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	| sq |
	mX := mX * aDouble.
	mY := mY * aDouble.
	mZ := mZ * aDouble.
	sq := aDouble squared.
	mXX := mXX * sq.
	mYY := mYY * sq.
	mZZ := mZZ * sq.
	mXY := mXY * sq.
	mXZ := mXZ * sq.
	mYZ := mYZ * sq.
	rPcP magnifySelf: aDouble.
	aJPP := aJPP * sq.
	aJpp := aJpp * sq</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOInertiaMatrixSolver class</class-id> <category>examples</category>

<body package="xGeo" selector="example1">example1
	"GEOInertiaMatrixSolver example1."

	| aJpp rpPp axis aApP solver aJPP |
	self halt.
	aJpp := StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 2.0d 0.0d) #(0.0d 0.0d 3.0d)).
	rpPp := StMFullColumn newWithElements: #(0.0d 0.0d 1.0d).
	axis := StMFullColumn newWithElements: #(0.0d 0.0d 1.0d).
	aApP := (GEOEulerParameters withAxis: axis normalizeSelf theta: 10.0d degreesToRadians) aA.
	solver := self new.
	solver m: 4.0d.
	solver aJPP: aJpp.
	solver rPoP: rpPp.
	solver aAPo: aApP.
	solver rPcmP: (StMFullColumn newWithElements: #(0.0d 0.0d 0.0d)).
	solver calc.
	aJPP := solver aJoo.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString.
	Transcript cr; cr.
	solver m: 4.0d.
	solver aJPP: aJPP.
	solver rPoP: (aApP transpose timesFullColumn: rpPp negated).
	solver aAPo: aApP transpose.
	solver rPcmP: (aApP transpose timesFullColumn: rpPp negated).
	solver calc.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString.
	Transcript cr; cr</body>

<body package="xGeo" selector="example2">example2
	"GEOInertiaMatrixSolver example2."

	| aJpp axis aAPp aJPP solver |
	self halt.
	aJpp := StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 1.0d 0.0d) #(0.0d 0.0d 3.0d)).
	axis := StMFullColumn newWithElements: #(0.0d 1.0d 1.0d).
	aAPp := (GEOEulerParameters withAxis: axis normalizeSelf theta: 10.0d degreesToRadians) aA.
	aJPP := aAPp timesFullMatrix: (aJpp timesTransposeFullMatrix: aAPp).
	Transcript cr; show: aJpp printString.
	Transcript cr; show: aAPp printString.
	Transcript cr; show: aJPP printString.
	Transcript cr; cr.
	solver := self new.
	solver m: 4.0d.
	solver aJPP: aJPP.
	solver rPcmP: (StMFullColumn newWithElements: #(0.0d 0.0d 0.0d)).
	solver calc.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString.
	Transcript cr; cr</body>

<body package="xGeo" selector="example3">example3
	"GEOInertiaMatrixSolver example3."

	| aJpp axis aAPp aJPP solver |
	self halt.
	aJpp := StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 2.0d 0.0d) #(0.0d 0.0d 3.0d)).
	axis := StMFullColumn newWithElements: #(1.0d 1.0d 1.0d).
	aAPp := (GEOEulerParameters withAxis: axis normalizeSelf theta: 10.0d degreesToRadians) aA.
	aJPP := aAPp timesFullMatrix: (aJpp timesTransposeFullMatrix: aAPp).
	Transcript cr; show: aJpp printString.
	Transcript cr; show: aAPp printString.
	Transcript cr; show: aJPP printString.
	Transcript cr; cr.
	solver := self new.
	solver m: 4.0d.
	solver aJPP: aJPP.
	solver rPcmP: (StMFullColumn newWithElements: #(0.0d 0.0d 0.0d)).
	solver calc.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString.
	Transcript cr; cr</body>

<body package="xGeo" selector="example4">example4
	"GEOInertiaMatrixSolver example4."

	| m rPcmP aJPP11 aJPP22 aJPP33 aJPP12 aJPP13 aJPP23 aJPP solver |
	m := 2713.531d.
	rPcmP := StMFullColumn newWithElements: #(0.0d 0.0d 0.0d).
	aJPP11 := 1389797.0d.
	aJPP22 := 1490705.0d.
	aJPP33 := 619300.5d.
	aJPP12 := -4.260535d negated.
	aJPP13 := 13373.71d negated.
	aJPP23 := -1702.788d negated.
	aJPP := StMFullMatrix new: 3 by: 3.
	aJPP at: 1 and: 1 put: aJPP11.
	aJPP at: 2 and: 2 put: aJPP22.
	aJPP at: 3 and: 3 put: aJPP33.
	aJPP at: 1 and: 2 put: aJPP12.
	aJPP at: 1 and: 3 put: aJPP13.
	aJPP at: 2 and: 3 put: aJPP23.
	aJPP symLowerWithUpper.
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript cr.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString</body>

<body package="xGeo" selector="example5">example5
	"GEOInertiaMatrixSolver example5."

	| m rPcmP aJPP solver |
	m := 457.05379d.
	rPcmP := StMFullColumn newWithElements: #(0.0d 0.0d 0.0d).
	aJPP := StMFullMatrix 
				newWithElements: #(#(1128329.43969d 16882.44555d -158980.98945d) #(16882.44555d 734228.30079d 29890.07784d) #(-158980.98945d 29890.07784d 1077924.0558d)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript cr; show: solver aJoo printString.
	Transcript cr; show: solver aJpp printString.
	Transcript cr; show: solver aAPp printString.</body>

<body package="xGeo" selector="example6">example6
	"GEOInertiaMatrixSolver example6."

	"
	Point mass1:
		mass := 1 kg.
		rPpP := (2,1,0).
	Point mass2:
		mass := 1 kg.
		rPpP := (-2,-1,0).
	"

	| m rPcmP aJPP solver |
	m := 2.0d.
	rPcmP := StMFullColumn newWithElements: #(0.0d 0.0d 0.0d).
	aJPP := StMFullMatrix 
				newWithElements: #(#(2.0d -4.0d 0.0d) #(-4.0d 8.0d 0.0d) #(0.0d 0.0d 10.0d)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript
		cr;
		show: solver aJoo printString.
	Transcript
		cr;
		show: solver aJpp printString.
	Transcript
		cr;
		show: solver aAPp printString</body>

<body package="xGeo" selector="example7">example7
	"GEOInertiaMatrixSolver example7."

	"
	Point mass1:
		mass := 1 kg.
		rPpP := (2,1,0).
	Point mass2:
		mass := 1 kg.
		rPpP := (-2,-1,0).
	"

	| m rPcmP aJPP solver solver2 |
	m := 2.0d.
	rPcmP := StMFullColumn newWithElements: #(0.0d 0.0d 0.0d).
	aJPP := StMFullMatrix 
				newWithElements: #(#(2.0d -4.0d 0.0d) #(-4.0d 8.0d 0.0d) #(0.0d 0.0d 10.0d)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript
		cr;
		show: solver aJoo printString.
	Transcript
		cr;
		show: solver aJpp printString.
	Transcript
		cr;
		show: solver aAPp printString.
	solver2 := self new.
	solver2 m: m.
	solver2 aJPP: solver aJpp.
	solver2 rPcmP: (StMFullColumn zero: 3).
	solver2 rPoP: (solver aAPp transpose timesFullColumn: rPcmP negated).
	solver2 aAPo: solver aAPp transpose.
	solver2 calc.
	Transcript
		cr;
		show: solver2 aJoo printString.
	Transcript
		cr;
		show: solver2 aJpp printString.
	Transcript
		cr;
		show: solver2 aAPp printString</body>

<body package="xGeo" selector="example7a">example7a
	"GEOInertiaMatrixSolver example7a."

	"
	Point mass1:
		mass := 1 kg.
		rPpP := (3,1,0).
	Point mass2:
		mass := 1 kg.
		rPpP := (-1,-1,0).
	"

	| m rPcmP aJPP solver solver2 |
	m := 2.0d.
	rPcmP := StMFullColumn newWithElements: #(1.0d 0.0d 0.0d).
	aJPP := StMFullMatrix 
				newWithElements: #(#(2.0d -4.0d 0.0d) #(-4.0d 10.0d 0.0d) #(0.0d 0.0d 12.0d)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript
		cr;
		show: solver aJoo printString.
	Transcript
		cr;
		show: solver aJpp printString.
	Transcript
		cr;
		show: solver aAPp printString.
	solver2 := self new.
	solver2 m: m.
	solver2 aJPP: solver aJpp.
	solver2 rPcmP: (StMFullColumn zero: 3).
	solver2 rPoP: (solver aAPp transpose timesFullColumn: rPcmP negated).
	solver2 aAPo: solver aAPp transpose.
	solver2 calc.
	Transcript
		cr;
		show: solver2 aJoo printString.
	Transcript
		cr;
		show: solver2 aJpp printString.
	Transcript
		cr;
		show: solver2 aAPp printString</body>

<body package="xGeo" selector="example8">example8
	"GEOInertiaMatrixSolver example8."

	"
	engine_assy2.asm crank
	"

	| m rPcmP aJPP solver solver2 |
	m := 0.501d.
	rPcmP := StMFullColumn newWithElements: #(0.0d -0.034855d 0.00607d).
	aJPP := StMFullMatrix 
				newWithElements: #(#(2333.677d-6 0.0d 0.0d) #(0.0d 1639.335d-6 106.367d-6) #(0.0d 106.367d-6 1034.046d-6)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript
		cr;
		show: solver aJoo printString.
	Transcript
		cr;
		show: solver aJpp printString.
	Transcript
		cr;
		show: solver aAPp printString.
	solver2 := self new.
	solver2 m: m.
	solver2 aJPP: solver aJpp.
	solver2 rPcmP: (StMFullColumn zero: 3).
	solver2 rPoP: (solver aAPp transpose timesFullColumn: rPcmP negated).
	solver2 aAPo: solver aAPp transpose.
	solver2 calc.
	Transcript
		cr;
		show: solver2 aJoo printString.
	Transcript
		cr;
		show: solver2 aJpp printString.
	Transcript
		cr;
		show: solver2 aAPp printString</body>

<body package="xGeo" selector="example8a">example8a
	"GEOInertiaMatrixSolver example8a."

	"
	engine_assy2.asm crank
	"

	| m rPcmP aJPP solver solver2 |
	m := 1.4486361883511716d.
	rPcmP := StMFullColumn newWithElements: #(-0.032601467157309480d 0.0d -0.028286762255221056d).
	aJPP := StMFullMatrix 
				newWithElements: #(
#(0.0012769356301204219d 4.6699999999999998d-20 -0.00094956258719452308d) 
#(4.6699999999999998d-20 0.0028717510150978666d 4.4900000000000004d-20) 
#(-0.00094956258719452308d 4.4900000000000004d-20 0.0022964716697354772)).
	solver := self new.
	solver m: m.
	solver aJPP: aJPP.
	solver rPcmP: rPcmP.
	solver calc.
	Transcript
		cr;
		show: solver aJoo printString.
	Transcript
		cr;
		show: solver aJpp printString.
	Transcript
		cr;
		show: solver aAPp printString.
	solver2 := self new.
	solver2 m: m.
	solver2 aJPP: solver aJpp.
	solver2 rPcmP: (StMFullColumn zero: 3).
	solver2 rPoP: (solver aAPp transpose timesFullColumn: rPcmP negated).
	solver2 aAPo: solver aAPp transpose.
	solver2 calc.
	Transcript
		cr;
		show: solver2 aJoo printString.
	Transcript
		cr;
		show: solver2 aJpp printString.
	Transcript
		cr;
		show: solver2 aAPp printString</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOInertiaMatrixSolver</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInertiaMatrixSolver</class-id> <category>accessing</category>

<body package="xGeo" selector="aAPo:">aAPo: mat 
	aAPo := mat</body>

<body package="xGeo" selector="aAPp">aAPp
	^aAPp</body>

<body package="xGeo" selector="aJoo">aJoo
	^aJoo</body>

<body package="xGeo" selector="aJpp">aJpp
	^aJpp</body>

<body package="xGeo" selector="aJPP:">aJPP: mat 
	aJPP := mat asFullMatrix</body>

<body package="xGeo" selector="m:">m: double 
	m := double</body>

<body package="xGeo" selector="rPcmP:">rPcmP: col 
	rPcmP := col</body>

<body package="xGeo" selector="rPoP:">rPoP: col 
	rPoP := col</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInertiaMatrixSolver</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	self calcJoo.
	self calcJpp.
	self calcAPp</body>

<body package="xGeo" selector="calcAPp">calcAPp
	| lam1 lam2 lam3 eigenvector2 eigenvector3 eigenvector1 |
	lam1 := aJpp at: 1.
	lam2 := aJpp at: 2.
	lam3 := aJpp at: 3.
	lam1 = lam2
		ifTrue: [lam2 = lam3
				ifTrue: [^aAPp := (StMFullMatrix identity: 3)]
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
	aAPp := StMFullMatrix new: 3 by: 3.
	aAPp
		at: 1
		and: 1
		putFullColumn: eigenvector1.
	aAPp
		at: 1
		and: 2
		putFullColumn: eigenvector2.
	aAPp
		at: 1
		and: 3
		putFullColumn: eigenvector3</body>

<body package="xGeo" selector="calcJoo">calcJoo
	"aJoo := aAPoT*[aJPP + mass*(rPoPTilde*rPoPTilde + rPoPTilde*rocmPTilde + 
	rocmPTilde*rPoPTilde)]*aAPo"

	| rocmPtilde rPoPtilde term1 term21 term22 term23 term2 |
	rPoP isNil
		ifTrue: 
			[rPoP := rPcmP.
			aAPo := (StMFullMatrix identity: 3)].
	rocmPtilde := (rPcmP - rPoP) tildeMatrix.
	rPoPtilde := rPoP tildeMatrix.
	term1 := aJPP.
	term21 := rPoPtilde timesFullMatrix: rPoPtilde.
	term22 := rPoPtilde timesFullMatrix: rocmPtilde.
	term23 := term22 transpose.
	term2 := term21 + term22 + term23 times: m.
	aJoo := (aAPo transpose timesFullMatrix: (term1 plusFullMatrix: term2))
				timesFullMatrix: aAPo.
	aJoo symLowerWithUpper.
	aJoo conditionSelfWithTol: aJoo maxElement * 1.0d-6</body>

<body package="xGeo" selector="calcJpp">calcJpp
	"aJcmP := aJPP + mass*(rPcmPTilde*rPcmPTilde)"

	| rPcmPtilde |
	rPcmPtilde := rPcmP tildeMatrix.
	aJcmP := aJPP + ((rPcmPtilde timesFullMatrix: rPcmPtilde)
					times: m).
	aJcmP symLowerWithUpper.
	aJcmP conditionSelfWithTol: aJcmP maxElement * 1.0d-6.
	aJcmP isDiagonal
		ifTrue: [self calcJppFromDiagJcmP]
		ifFalse: [self calcJppFromFullJcmP]</body>

<body package="xGeo" selector="calcJppFromDiagJcmP">calcJppFromDiagJcmP
	"Eigenvalues are orders from smallest to largest."

	| sortedJ lam1 lam2 lam3 average |
	sortedJ := SortedCollection new.
	sortedJ add: (aJcmP at: 1 and: 1).
	sortedJ add: (aJcmP at: 2 and: 2).
	sortedJ add: (aJcmP at: 3 and: 3).
	lam1 := sortedJ at: 1.
	lam2 := sortedJ at: 2.
	lam3 := sortedJ at: 3.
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
	aJpp := StMDiagonalMatrix
				with: lam1
				with: lam2
				with: lam3</body>

<body package="xGeo" selector="calcJppFromFullJcmP">calcJppFromFullJcmP
	"Eigenvalues are orders from smallest to largest."
	"Rounding error can be significant."
	"e.g. (diag 100.0d 100.0d 1.0d) gives only 8 digit accuracy."

	| a11 a12 a13 a22 a23 a33 a b c aDiv3 p q phiDiv3 twoSqrtMinusp piDiv3 sortedJ lam1 lam2 lam3 average |
	a11 := aJcmP at: 1 and: 1.
	a12 := aJcmP at: 1 and: 2.
	a13 := aJcmP at: 1 and: 3.
	a22 := aJcmP at: 2 and: 2.
	a23 := aJcmP at: 2 and: 3.
	a33 := aJcmP at: 3 and: 3.
	a := (a11 + a22 + a33) negated.
	b := a11 * a22 + (a11 * a33) + (a22 * a33) - (a12 * a12) - (a13 * a13) - (a23 * a23).
	c := a11 * a23 * a23 + (a22 * a13 * a13) + (a33 * a12 * a12) - (a11 * a22 * a33) - (2.0d * a12 * a13 * a23).
	aDiv3 := a / 3.0d.
	p := b / 3.0d - (aDiv3 * aDiv3).
	q := c + (2.0d * aDiv3 * aDiv3 * aDiv3) - (aDiv3 * b) / 2.0d.
	phiDiv3 := (q negated / (p * p * p) negated sqrt) modifiedArcCos / 3.0d.
	twoSqrtMinusp := 2.0d * p negated sqrt.
	piDiv3 := Double pi / 3.0d.
	sortedJ := SortedCollection new.
	sortedJ add: twoSqrtMinusp * phiDiv3 cos.
	sortedJ add: twoSqrtMinusp * (phiDiv3 + piDiv3) cos negated.
	sortedJ add: twoSqrtMinusp * (phiDiv3 - piDiv3) cos negated.
	lam1 := (sortedJ at: 1)
				- aDiv3.
	lam2 := (sortedJ at: 2)
				- aDiv3.
	lam3 := (sortedJ at: 3)
				- aDiv3.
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
	aJpp := StMDiagonalMatrix
				with: lam1
				with: lam2
				with: lam3</body>

<body package="xGeo" selector="doFullPivoting:">doFullPivoting: p 
	| max pivotRow pivotCol rowi aij mag |
	max := 0.
	pivotRow := p.
	pivotCol := p.
	p to: 3
		do: 
			[:i | 
			rowi := aJcmPcopy at: i.
			p to: 3
				do: 
					[:j | 
					aij := rowi at: j.
					aij = 0
						ifFalse: 
							[mag := aij.
							mag &lt; 0 ifTrue: [mag := mag negated].
							mag &gt; max
								ifTrue: 
									[max := mag.
									pivotRow := i.
									pivotCol := j]]]].
	p == pivotRow ifFalse: [aJcmPcopy swap: p with: pivotRow].
	p == pivotCol
		ifFalse: 
			[aJcmPcopy do: [:row | row swap: p with: pivotCol].
			colOrder swap: p with: pivotCol]</body>

<body package="xGeo" selector="eigenvectorFor:">eigenvectorFor: lam 
	"[aJcmP] - lam[I]."

	| eigenvector row1 row2 row3 norm1 e3 e2 e1 dum |
	aJcmPcopy := aJcmP copy.
	colOrder := StMFullColumn new: 3.
	eigenvector := StMFullColumn new: 3.
	1 to: 3
		do: 
			[:i | 
			colOrder at: i put: i.
			aJcmPcopy
				at: i
				and: i
				minusNumber: lam].
	1 to: 3
		do: 
			[:p | 
			self doFullPivoting: p.
			self forwardEliminateWithPivot: p].
	row1 := aJcmPcopy at: 1.
	row2 := aJcmPcopy at: 2.
	row3 := aJcmPcopy at: 3.
	norm1 := row1 length.
	row3 length / norm1 &gt; 1.0d-5 ifTrue: [self error: '3rd row should be very small.'].
	row2 length / norm1 &gt; 1.0d-5
		ifTrue: 
			[e3 := 1.0d.
			e2 := e3 * (row2 at: 3) negated / (row2 at: 2).
			e1 := (e2 * (row1 at: 2) + (e3 * (row1 at: 3))) negated / (row1 at: 1)]
		ifFalse: 
			["Repeated roots."
			e3 := 1.0d.
			e2 := 0.0d.
			e1 := (e2 * (row1 at: 2) + (e3 * (row1 at: 3))) negated / (row1 at: 1)].
	dum := StMFullColumn
				with: e1
				with: e2
				with: e3.
	1 to: 3 do: [:i | eigenvector at: (colOrder at: i)
			put: (dum at: i)].
	^eigenvector</body>

<body package="xGeo" selector="forwardEliminateWithPivot:">forwardEliminateWithPivot: p 
	| rowp app rowi aip factor |
	rowp := aJcmPcopy at: p.
	app := rowp at: p.
	p + 1 to: 3
		do: 
			[:i | 
			rowi := aJcmPcopy at: i.
			aip := rowi at: p.
			aip = 0
				ifFalse: 
					[rowi at: p put: 0.0d.
					factor := aip / app.
					p + 1 to: 3 do: [:j | rowi at: j minusNumber: factor * (rowp at: j)]]]</body>

<body package="xGeo" selector="momentsFrom:">momentsFrom: array 
	| I1 x1mx2 d a2x1expy2 b y12expy22 c Ix x1expy2 a n2dexpy2 x1expy22 Iy y13expy23 Iz d2 b2 a2 c2 Ixx x13expy2 x12expy22 Iyy y14expy24 x1expy23 Izz d3 b3 a3 c3 Ixy Ixz Iyz y1py2 answer |
	a := array at: 1.
	b := array at: 2.
	c := array at: 3.
	d := array at: 4.
	x1mx2 := array at: 5.
	y1py2 := array at: 6.
	a2 := array at: 7.
	b2 := array at: 8.
	c2 := array at: 9.
	d2 := array at: 10.
	x1expy22 := array at: 11.
	a2x1expy2 := array at: 12.
	y12expy22 := array at: 13.
	x1expy2 := array at: 14.
	a3 := array at: 15.
	b3 := array at: 16.
	c3 := array at: 17.
	d3 := array at: 18.
	y13expy23 := array at: 19.
	n2dexpy2 := array at: 20.
	x12expy22 := array at: 21.
	x1expy23 := array at: 22.
	y14expy24 := array at: 23.
	x13expy2 := array at: 24.
	I1 := x1mx2 * (3.0d * d * y1py2 + a2x1expy2 + (b * y12expy22)) / (6.0d * c).
	Ix := x1mx2 * (4.0d * d * x1expy2 + (2.0d * a * n2dexpy2) + (b * x1expy22)) / (24.0d * c).
	Iy := x1mx2 * (4.0d * d * y12expy22 + (2.0d * b * y13expy23) + (a * x1expy22)) / (24.0d * c).
	Iz := 0.0d - (x1mx2 * (6.0d * d2 * y1py2 + (b2 * y13expy23) + (a2 * n2dexpy2) + (4.0d * d * (a2x1expy2 + (b * y12expy22))) + (a * b * x1expy22))) / (24.0d * c2).
	Ixx := x1mx2 * (5.0d * d * n2dexpy2 + (3.0d * a * x13expy2) + (b * x12expy22)) / (60.0d * c).
	Iyy := x1mx2 * (5.0d * d * y13expy23 + (3.0d * b * y14expy24) + (a * x1expy23)) / (60.0d * c).
	Izz := x1mx2 * (10.0d * d3 * y1py2 + (b3 * y14expy24) + (a3 * x13expy2) + (10.0d * d2 * (a2x1expy2 + (b * y12expy22))) + (a2 * b * x12expy22) + (a * b2 * x1expy23) + (5.0d * d * (b2 * y13expy23 + (a2 * n2dexpy2) + (a * b * x1expy22)))) / (60.0d * c3).
	Ixy := x1mx2 * (5.0d * d * x1expy22 + (2.0d * (a * x12expy22 + (b * x1expy23)))) / (120.0d * c).
	Ixz := 0.0d - (x1mx2 * (10.0d * d2 * x1expy2 + (3.0d * a2 * x13expy2) + (2.0d * a * b * x12expy22) + (b2 * x1expy23) + (5.0d * d * (2.0d * a * n2dexpy2 + (b * x1expy22))))) / (120.0d * c2).
	Iyz := 0.0d - (x1mx2 * (10.0d * d2 * y12expy22 + (3.0d * b2 * y14expy24) + (a2 * x12expy22) + (2.0d * a * b * x1expy23) + (5.0d * d * (2.0d * b * y13expy23 + (a * x1expy22))))) / (120.0d * c2).
	answer := StMFullColumn new: 10.
	answer at: 1 put: I1.
	answer at: 2 put: Ix.
	answer at: 3 put: Iy.
	answer at: 4 put: Iz.
	answer at: 5 put: Ixx.
	answer at: 6 put: Iyy.
	answer at: 7 put: Izz.
	answer at: 8 put: Ixy.
	answer at: 9 put: Ixz.
	answer at: 10 put: Iyz.
	^answer</body>

<body package="xGeo" selector="momentsOfVolume:">momentsOfVolume: solid 
	| momentsOfVolume answer |
	momentsOfVolume := (StMFullColumn zero: 10).
	solid faces do: [:face | momentsOfVolume equalSelfPlus: (self momentsOfVolumeUnderFace: face)].
	answer := GEOMomentsOfVolume newWithMoments: momentsOfVolume.
	^answer</body>

<body package="xGeo" selector="momentsOfVolumeUnderFace:">momentsOfVolumeUnderFace: face 
	"
	Face Plane is ax + by +cz + d = 0. 
	For an edge of the face defined by (x1,y1,z1) and (x2,y2,z2) on the plane: 
	.					x2		y1 + ((y2 -y1)*(x - x1)/(x2 -x1))	-(ax + by +d)/c 
	.					f		f									f 
	iedge(bullet) := 	|		|									|	(bullet)		dz	dy	dx						 
	.					j		j									j 
	.					x1		0									0 
	bullet := 1,x,y,z,x^2,y^2,z^2,xy,xz,yz.	 
	iface := sum of iedges according to right hand rule for outward normal of face. 
	ivolume := sum of ifaces. 
	"
	"Calculations of I's are done in momentsFrom: because the compiler cannot handle all the operations 
	in one big method."
	"The right hand rule gives negative volumes for the integrals, hence the negation."

	| answer startPoint nvertex rPpointsP a b c d endPoint x1 y1 x2 y2 a2 a3 b2 b3 c2 c3 d2 d3 x12 x13 x22 x23 y12 y13 y14 y22 y23 y24 x1mx2 y1y2 x1expy22 y13expy23 n2dexpy2 a2x1expy2 y12expy22 x12expy22 x13expy2 x1expy23 y14expy24 x1expy2 dataArray y1py2 abcd |
	answer := (StMFullColumn zero: 10).
	nvertex := face nvertex.
	rPpointsP := face rPpointsP.
	abcd := face eqnOfPlaneInPart.
	a := abcd at: 1.
	b := abcd at: 2.
	c := abcd at: 3.
	d := abcd at: 4.
	c abs &lt; 1.0d-6
		ifTrue: 
			[answer atAllPut: 0.0d.
			^answer].
	a2 := a * a.
	b2 := b * b.
	c2 := c * c.
	d2 := d * d.
	a3 := a2 * a.
	b3 := b2 * b.
	c3 := c2 * c.
	d3 := d2 * d.
	1 to: nvertex
		do: 
			[:i | 
			startPoint := rPpointsP at: i.
			endPoint := rPpointsP at: i + 1.
			x1 := startPoint at: 1.
			y1 := startPoint at: 2.
			x2 := endPoint at: 1.
			y2 := endPoint at: 2.
			x1mx2 := x1 - x2.
			y1py2 := y1 + y2.
			x1mx2 abs &gt; 1.0d-6
				ifTrue: 
					[x12 := x1 * x1.
					y12 := y1 * y1.
					x22 := x2 * x2.
					y22 := y2 * y2.
					y1y2 := y1 * y2.
					x1expy22 := x1 * (3.0d * y12 + (2.0d * y1y2) + y22) + (x2 * (y12 + (2.0d * y1y2) + (3.0d * y22))).
					a2x1expy2 := a * (2.0d * x1 * y1 + (x2 * y1) + (x1 * y2) + (2.0d * x2 * y2)).
					y12expy22 := y12 + y1y2 + y22.
					x1expy2 := x1 * (2.0d * y1 + y2) + (x2 * (y1 + (2.0d * y2))).
					x13 := x12 * x1.
					y13 := y12 * y1.
					x23 := x22 * x2.
					y23 := y22 * y2.
					y13expy23 := y13 + (y12 * y2) + (y1 * y22) + y23.
					n2dexpy2 := 2.0d * x1 * x2 * (y1 + y2) + (x12 * (3.0d * y1 + y2)) + (x22 * (y1 + (3.0d * y2))).
					x12expy22 := x12 * (6.0d * y12 + (3.0d * y1y2) + y22) + (x1 * x2 * (3.0d * y12 + (4.0d * y1y2) + (3.0d * y22))) + (x22 * (y12 + (3.0d * y1y2) + (6.0d * y22))).
					x1expy23 := x1 * (4.0d * y13 + (3.0d * y12 * y2) + (2.0d * y1 * y22) + y23) + (x2 * (y13 + (2.0d * y12 * y2) + (3.0d * y1 * y22) + (4.0d * y23))).
					y14 := y13 * y1.
					y24 := y23 * y2.
					y14expy24 := y14 + (y13 * y2) + (y12 * y22) + (y1 * y23) + y24.
					x13expy2 := x13 * (4.0d * y1 + y2) + (x12 * x2 * (3.0d * y1 + (2.0d * y2))) + (x1 * x22 * (2.0d * y1 + (3.0d * y2))) + (x23 * (y1 + (4.0d * y2))).
					dataArray := Array new: 24.
					dataArray at: 1 put: a.
					dataArray at: 2 put: b.
					dataArray at: 3 put: c.
					dataArray at: 4 put: d.
					dataArray at: 5 put: x1mx2.
					dataArray at: 6 put: y1py2.
					dataArray at: 7 put: a2.
					dataArray at: 8 put: b2.
					dataArray at: 9 put: c2.
					dataArray at: 10 put: d2.
					dataArray at: 11 put: x1expy22.
					dataArray at: 12 put: a2x1expy2.
					dataArray at: 13 put: y12expy22.
					dataArray at: 14 put: x1expy2.
					dataArray at: 15 put: a3.
					dataArray at: 16 put: b3.
					dataArray at: 17 put: c3.
					dataArray at: 18 put: d3.
					dataArray at: 19 put: y13expy23.
					dataArray at: 20 put: n2dexpy2.
					dataArray at: 21 put: x12expy22.
					dataArray at: 22 put: x1expy23.
					dataArray at: 23 put: y14expy24.
					dataArray at: 24 put: x13expy2.
					answer equalSelfPlus: (self momentsFrom: dataArray)]].
	^answer negated</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOConstraint</class-id> <category>DYN</category>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^true</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| answer |
	answer := GEOForceTorqueData new.
	answer aFIO: (StMFullColumn zero: 3).
	answer aTIO: (StMFullColumn zero: 3).
	^answer</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	"
	MbD returns aFIeO and aTIeO.
	GEO needs aFImO and aTImO.
	For Motion rImIeO is not zero and is changing.
	aFImO := aFIeO.
	aTImO := aTIeO + (rImIeO cross: aFIeO).
	"

	| mbdUnits mbdItem answer aFIeO aTIeO rImIeO |
	mbdUnits := self mbdUnits.
	mbdItem := self mbdObject.
	answer := GEOForceTorqueData new.
	aFIeO := mbdItem aFX * mbdUnits force.
	aTIeO := mbdItem aTX * mbdUnits torque.
	rImIeO := mbdItem frmI rmeO * mbdUnits length.
	answer aFIO: aFIeO.
	answer aTIO: aTIeO + (rImIeO cross: aFIeO).
	^answer</body>

<body package="xGeo" selector="storeInputFromMbD">storeInputFromMbD
	"Do nothing."</body>

<body package="xGeo" selector="storeInputState">storeInputState
	"Do nothing."</body>

<body package="xGeo" selector="updateForFrame1:">updateForFrame1: integer 
	"Do nothing."</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	"Do nothing."</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	"Do nothing."</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	"Do nothing."</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	| data |
	data := self dataFromMbD.
	self dataSeries add: data</body>

<body package="xGeo" selector="validateFormulas">validateFormulas
	"Do nothing."</body>
</methods>


<methods>
<class-id>Core.SequenceableCollection</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream tabToLevel: level.
	self size &gt; 0
		ifTrue: 
			[aStream nextPutAll: (self at: 1) printForExport.
			2 to: self size do: [:i | aStream tab; nextPutAll: (self at: i) printForExport]].
	aStream cr</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	| block |
	aStream tabToLevel: level.
	self size &gt; 0 
		ifTrue: 
			[block := 
					[:each | 
					aStream 
						nextPutAll: (each isDouble ifTrue: [each asFloat] ifFalse: [each]) 
								printForExport].
			block value: (self at: 1).
			2 to: self size
				do: 
					[:i | 
					aStream
						nextPut: $,;
						space.
					block value: (self at: i)]].
	aStream cr</body>

<body package="xGeo" selector="storePOVOn:level:title:">storePOVOn: aStream level: level title: title 
	self isEmpty 
		ifFalse: 
			[aStream storePOVLevel: level title: title.
			self do: [:i | i storePOVOn: aStream level: level + 1]].
	^self</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSelections</class-id> <category>accessing</category>

<body package="xGeo" selector="emptySelf">emptySelf
	self setIndices</body>

<body package="xGeo" selector="sketch">sketch
	^self detect: [:selection | selection sketch notNil]
		ifNone: nil</body>

<body package="xGeo" selector="soleSelection">soleSelection
	self size == 1
		ifTrue: [^self first]
		ifFalse: [^nil]</body>

<body package="xGeo" selector="soleSelection:">soleSelection: aGEO 
	self setIndices.
	self add: aGEO</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMRowTypeMatrix</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	self size &gt; 0 ifTrue: [self do: [:row | row storeOn: aStream level: level]]</body>
</methods>


<methods>
<class-id>Core.String</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self replaceCRandTabWithMacros</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunction</class-id> <category>accessing</category>

<body package="xGeo" selector="container">container
	^container</body>

<body package="xGeo" selector="container:">container: geoItem 
	container := geoItem</body>

<body package="xGeo" selector="geoTime">geoTime
	^container == nil
		ifTrue: [nil]
		ifFalse: [container geoTime]</body>

<body package="xGeo" selector="interface">interface
	container == nil ifTrue: [^nil].
	^container interface</body>

<body package="xGeo" selector="mbdUnits">mbdUnits
	^container == nil
		ifTrue: [nil]
		ifFalse: [container mbdUnits]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFunction</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>Core.Boolean</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self printString</body>
</methods>


<methods>
<class-id>Core.Stream</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeLevel:title:">storeLevel: level title: title 
	self tabToLevel: level; nextPutAll: title; cr</body>

<body package="xGeo" selector="storeLevel:title:object:">storeLevel: level title: title object: object 
	self tabToLevel: level; nextPutAll: title; cr.
	object notNil
		ifTrue: [object storeOn: self level: level + 1]
		ifFalse: [self tabToLevel: level + 1; nextPutAll: '0'; cr]</body>

<body package="xGeo" selector="storePOVLevel:title:">storePOVLevel: level title: title 
	self tabToLevel: level; nextPutAll: title; cr</body>

<body package="xGeo" selector="storePOVLevel:title:object:">storePOVLevel: level title: title object: object 
	self tabToLevel: level; nextPutAll: title; cr.
	object notNil
		ifTrue: [object storePOVOn: self level: level + 1]
		ifFalse: [self tabToLevel: level + 1; nextPutAll: '0'; cr]</body>

<body package="xGeo" selector="storePOVTitle:series:">storePOVTitle: title series: series 
	| string |
	string := '#declare &lt;1s&gt; = array[&lt;2s&gt;]{' expandMacrosWith: title
				with: series size printForExport.
	self
		nextPutAll: string;
		cr.
	series storePOVOn: self level: 1.
	self
		nextPut: $};
		cr</body>

<body package="xGeo" selector="storeTitle:input:series:">storeTitle: title input: input series: series 
	| inputData |
	inputData := input isReal
				ifTrue: [input printForExport]
				ifFalse: [input isString
						ifTrue: [input]
						ifFalse: [input printString]].
	self nextPutAll: title; tab; nextPutAll: inputData; tab.
	series storeOn: self level: 1</body>

<body package="xGeo" selector="tabToLevel:">tabToLevel: level 
	level - 1 timesRepeat: [self tab]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.NotesEditor class</class-id> <category>resources</category>

<body package="xGeo" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#value: #menuExplain ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File    ' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#value: #menuFileNew ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#value: #menuFileOpen ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#value: #menuFileSaveAs ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save Notes' 
							#value: #menuFileSaveNotes ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Normal    ' 
				#value: #menuNormal ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Heading' 
				#value: #menuHeading ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Large' 
				#value: #menuLarge ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Small    ' 
				#value: #menuSmall ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Bold' 
				#value: #menuBold ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Italic' 
				#value: #menuItalic ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Underline    ' 
				#value: #menuUnderline 
				#labelImage: #(#{UI.ResourceRetriever} #{Tools.ToolbarIconLibrary} #exploreOff ) 
				#helpText: 'testing' ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Courier' 
				#value: #menuCourier ) ) #(2 1 3 3 1 ) nil ) decodeAsLiteralArray</body>

<body package="xGeo" selector="textMenu">textMenu
	"MenuEditor new openOnClass: self andSelector: #textMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Find_with_dots 
					#defaultString: 'Find...' ) 
				#value: #find ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Replace_with_dots 
					#defaultString: 'Replace...' ) 
				#value: #replace ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Undo 
					#defaultString: 'Undo' ) 
				#value: #undo ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Copy 
					#defaultString: 'Copy' ) 
				#value: #copySelection ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Cut 
					#defaultString: 'Cut' ) 
				#value: #cut ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Paste 
					#defaultString: 'Paste' ) 
				#value: #paste ) 
			#(#{UI.MenuItem} 
				#rawLabel: 
				#(#{Kernel.UserMessage} 
					#key: #Paste 
					#defaultString: 'Save As' ) 
				#value: #menuSaveAs ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Save Notes' 
				#value: #menuSaveNotes ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Cancel' 
				#value: #cancel ) ) #(2 1 3 3 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.StGeo.NotesEditor class</class-id> <category>interface opening</category>

<body package="xGeo" selector="openOn:">openOn: geoItem 
	^(self new geoItem: geoItem) open</body>
</methods>


<methods>
<class-id>StCAD.StGeo.NotesEditor</class-id> <category>accessing</category>

<body package="xGeo" selector="geoItem:">geoItem: object 
	| notes |
	geoItem := object.
	notes := geoItem notes.
	notes notNil ifTrue: [self textHolder value: notes]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.NotesEditor</class-id> <category>menu items</category>

<body package="xGeo" selector="menuFileSaveNotes">menuFileSaveNotes
	geoItem interface notNil
		ifTrue: [(textEditorController textHasChanged and: [Dialog confirm: 'Override previous Notes?' expandMacros])
				ifTrue: 
					[textEditorController accept.
					geoItem notes: self textHolder value.
					builder window label: ('&lt;1s&gt; Notes        &lt;2s&gt;' expandMacrosWith: geoItem name with: StCAD.StDoc.AdData adTitle title).
					geoItem interface cadApp isDirty: true]]
		ifFalse: [Dialog warn: 'The original owner of these notes no longer exists in the system. &lt;n&gt;You can still copy the contents and paste elsewhere.' expandMacros]</body>

<body package="xGeo" selector="menuSaveNotes">menuSaveNotes
	self menuFileSaveNotes</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getbounds;
		add: #refFrameChanged;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic</class-id> <category>initialize-release</category>

<body package="xGeo" selector="cut">cut
	refFrame cut.
	super cut</body>

<body package="xGeo" selector="initialize">initialize
	self refFrame: GEOCartesianFrame2 new.
	refFrame fixedAtRef</body>

<body package="xGeo" selector="release">release
	refFrame release.
	super release</body>

<body package="xGeo" selector="releaseRefFrame">releaseRefFrame
	refFrame := nil</body>

<body package="xGeo" selector="uncut">uncut
	refFrame uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic</class-id> <category>accessing</category>

<body package="xGeo" selector="aAFf">aAFf
	^refFrame aAFf</body>

<body package="xGeo" selector="aBoundingBox">aBoundingBox
	^self triggerEvent: #getBoundingBox</body>

<body package="xGeo" selector="aBoundingBox:">aBoundingBox: aBoundingBox 
	self removeActionsForEvent: #getBoundingBox.
	aBoundingBox ifNotNil: 
			[self 
				when: #getBoundingBox
				ask: aBoundingBox
				perform: #yourself]</body>

<body package="xGeo" selector="aBoundingBoxF">aBoundingBoxF
	"In refFrame components."

	^self aBoundingBox inRefFrame: refFrame</body>

<body package="xGeo" selector="addRefFrame:">addRefFrame: argRefFrame 
	"Example usage:

	addSurface: aSurface 
		aSurface removeSup.
		super addRefFrame: aSurface aRefFrame.
		cSurface add: aSurface.
		aSurface aSup: self.
		^aSurface
	"

	self aRefFrame addSub: argRefFrame</body>

<body package="xGeo" selector="aEulerParametersFf">aEulerParametersFf
	^refFrame aEulerParametersFf</body>

<body package="xGeo" selector="aEulerxyzFf">aEulerxyzFf
	^refFrame aEulerxyzFf</body>

<body package="xGeo" selector="aEulerzyxFf">aEulerzyxFf
	^refFrame aEulerzyxFf</body>

<body package="xGeo" selector="aRefFrame">aRefFrame
	^refFrame</body>

<body package="xGeo" selector="boundingBoxF">boundingBoxF
	"In refFrame components."

	^self boundingBox inRefFrame: refFrame</body>

<body package="xGeo" selector="bounds:">bounds: bounds 
	self removeActionsForEvent: #getbounds.
	bounds notNil 
		ifTrue: 
			[self 
				when: #getbounds
				ask: bounds
				perform: #yourself]</body>

<body package="xGeo" selector="flushBounds">flushBounds
	self removeActionsForEvent: #getbounds</body>

<body package="xGeo" selector="guideFrame">guideFrame
	^refFrame refFrame</body>

<body package="xGeo" selector="inPlaneFrame">inPlaneFrame
	^refFrame refFrame</body>

<body package="xGeo" selector="movingFrame">movingFrame
	^refFrame</body>

<body package="xGeo" selector="omeOfO">omeOfO
	^refFrame omeOfO</body>

<body package="xGeo" selector="plane">plane
	^refFrame</body>

<body package="xGeo" selector="positionMemento">positionMemento
	^refFrame positionMemento</body>

<body package="xGeo" selector="rDfD">rDfD
	^self interface projectionFrame rDpPxfromrOpO: refFrame rOfO</body>

<body package="xGeo" selector="refFrame">refFrame
	^refFrame</body>

<body package="xGeo" selector="refFrame:">refFrame: aFrame 
	refFrame := aFrame.
	refFrame body: self</body>

<body package="xGeo" selector="rFfF">rFfF
	^refFrame rFfF</body>

<body package="xGeo" selector="setRefFrame:">setRefFrame: aFrame 
	refFrame := aFrame</body>

<body package="xGeo" selector="setrefFrame:">setrefFrame: aFrame 
	refFrame := aFrame</body>

<body package="xGeo" selector="vOfO">vOfO
	^refFrame vOfO</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic</class-id> <category>ops on self</category>

<body package="xGeo" selector="translateSelfBy:">translateSelfBy: delta 
	refFrame translateSelfBy: delta.
	self changed</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	super postCopy.
	self refFrame: refFrame copy</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	refFrame preSave</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyGraphic</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	self refFrame storeOn: aStream level: level + 1</body>
</methods>


<methods>
<class-id>StCAD.StMath.BasicUserFunction</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	funcText string storeOn: aStream level: level</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOWEVertex</class-id> <category>accessing</category>

<body package="xGeo" selector="aPoint">aPoint
	^point</body>

<body package="xGeo" selector="edge">edge
	^edge</body>

<body package="xGeo" selector="edge:">edge: wingedEdge 
	edge := wingedEdge</body>

<body package="xGeo" selector="point">point
	^point</body>

<body package="xGeo" selector="point:">point: col 
	point := col</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWEVertex</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	"edge is updated in GEOSolidModel&gt;postCopy."

	super postCopy.
	point := point copy</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWEVertex</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aPoint magnifySelf: aDouble</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOWorldFrame2 class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getaxisLength;
		add: #getlineWidth;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOWorldFrame2</class-id> <category>accessing</category>

<body package="xGeo" selector="axisLength">axisLength
	| answer |
	answer := self triggerEvent: #getaxisLength.
	answer == nil 
		ifTrue: 
			[answer := 1.0d.
			self axisLength: answer].
	^answer</body>

<body package="xGeo" selector="axisLength:">axisLength: axisLength 
	self removeActionsForEvent: #getaxisLength.
	axisLength notNil 
		ifTrue: 
			[self 
				when: #getaxisLength
				ask: axisLength
				perform: #yourself]</body>

<body package="xGeo" selector="boundingBox">boundingBox
	| axisLength |
	axisLength := self axisLength.
	^Jun3dBoundingBox origin: 0 , 0 , 0
		corner: axisLength , axisLength , axisLength</body>

<body package="xGeo" selector="container">container
	^refFrame</body>

<body package="xGeo" selector="fixedAtRef">fixedAtRef
	super fixedAtRef.
	rOfO := (StMFullColumn zero: 3).
	aAOf := (StMFullMatrix identity: 3)</body>

<body package="xGeo" selector="lineWidth">lineWidth
	| answer |
	answer := self triggerEvent: #getlineWidth.
	answer == nil 
		ifTrue: 
			[answer := 1.
			self lineWidth: answer].
	^answer</body>

<body package="xGeo" selector="lineWidth:">lineWidth: lineWidth 
	self removeActionsForEvent: #getlineWidth.
	lineWidth notNil 
		ifTrue: 
			[self 
				when: #getlineWidth
				ask: lineWidth
				perform: #yourself]</body>

<body package="xGeo" selector="refFrame:">refFrame: aFrame 
	"WorldFrame refFrame should be aCADInterface."

	refFrame := aFrame</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWorldFrame2</class-id> <category>testing</category>

<body package="xGeo" selector="isInterface">isInterface
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWorldFrame2</class-id> <category>initialize-release</category>

<body package="xGeo" selector="cut">cut
	"Do nothing."</body>

<body package="xGeo" selector="release">release
	body releaseRefFrame.
	body := nil</body>

<body package="xGeo" selector="uncut">uncut
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWorldFrame2</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	| pt000 pt100 pt010 pt001 |
	pt000 := 0 , 0 , 0.
	pt100 := 1 , 0 , 0.
	pt010 := 0 , 1 , 0.
	pt001 := 0 , 0 , 1.
	aRenderingContext lineWidth: self lineWidth.
	aRenderingContext paint: Color red.
	aRenderingContext displayLine: (Array with: pt000 with: pt100).
	aRenderingContext paint: Color green.
	aRenderingContext displayLine: (Array with: pt000 with: pt010).
	aRenderingContext paint: Color blue.
	aRenderingContext displayLine: (Array with: pt000 with: pt001)</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	| length pt000 pt100 pt010 pt001 |
	self cadObject notNil 
		ifTrue: 
			[length := self cadObject axisLength.
			pt000 := 0.0d yd: 0.0d zd: 0.0d.
			pt100 := length yd: 0.0d zd: 0.0d.
			pt010 := 0.0d yd: length zd: 0.0d.
			pt001 := 0.0d yd: 0.0d zd: length.
			aRenderingContext lineWidth: self lineWidth.
			aRenderingContext paint: Color red.
			aRenderingContext displayLine: (Array with: pt000 with: pt100).
			aRenderingContext paint: Color green.
			aRenderingContext displayLine: (Array with: pt000 with: pt010).
			aRenderingContext paint: Color blue.
			aRenderingContext displayLine: (Array with: pt000 with: pt001)]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSpringDamperTorque class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOSpringDamperTorque 
	(eventTable container markerI markerJ setAngle setTorque stiffness damping) 
	to 
	StCAD.StGeo.ForceTorqueGeneral 
	(eventTable container markerI markerJ markerK aFIeKe aTIeKe)"

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.ForceTorqueGeneral basicNew.
			^
			[:oldObj | 
			| new units angleIJz0 tor0 k c angleIJz omeIJz tor cadString geoName stop start |
			new := Array new: 7.
			new
				replaceFrom: 1
				to: 4
				with: oldObj
				startingAt: 1.
			units := StCAD.StMath.StMUnits new.
			angleIJz0 := oldObj at: oldObj size - 3.
			tor0 := oldObj at: oldObj size - 2.
			k := oldObj at: oldObj size - 1.
			c := oldObj at: oldObj size.
			angleIJz0 := angleIJz0 isNil
						ifTrue: [0.0d]
						ifFalse: [angleIJz0 / units angle].
			tor0 := tor0 isNil
						ifTrue: [0.0d]
						ifFalse: [tor0 / units torque].
			k := k isNil
						ifTrue: [0.0d]
						ifFalse: [k / units torque * units angle].
			c := c isNil
						ifTrue: [0.0d]
						ifFalse: [c / units torque * units omega].
			angleIJz0 := StMConstant with: angleIJz0.
			tor0 := StMConstant with: tor0.
			k := StMConstant with: k.
			c := StMConstant with: c.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			angleIJz := StCAD.StGeo.GEOAngleIJz with: oldObj.
			omeIJz := StCAD.StGeo.GEOomeIJKi
						with: oldObj
						with: #I
						with: 3.
			tor := StMSum
						with: tor0
						plus: k * (angleIJz - angleIJz0)
						plus: c * omeIJz.
			cadString := tor cadString.
			geoName := oldObj name.
			stop := 1.
			
			[start := cadString findString: geoName startingAt: stop.
			start ~= 0]
				whileTrue: 
					[stop := start + geoName size - 1.
					cadString := cadString
								changeFrom: start
								to: stop
								with: 'self'.
					stop := start + 3].
			oldObj markerK: #I.
			oldObj aFIeKe: (StCAD.StMath.StMFullColumn new: 3).
			oldObj aTIeKe: (StCAD.StMath.StMFullColumn
					with: nil
					with: nil
					with: (StCAD.StMath.BasicUserFunction
							with: cadString
							myUnit: units torque
							units: units)).
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.FunctionParser</class-id> <category>initialize-release</category>

<body package="xGeo" selector="geoIJsSet">geoIJsSet
	| set |
	set := Set new.
	set addAll: container assembly connectorList.
	^set</body>

<body package="xGeo" selector="initgeoIJs">initgeoIJs
	geoIJs := IdentityDictionary new.
	self geoIJsSet do: [:item | geoIJs at: item name asSymbol put: item].
	geoIJs at: #self put: container</body>

<body package="xGeo" selector="variablesSet">variablesSet
	| set |
	set := Set new.
	set add: container geoTime.
	^set</body>
</methods>

<methods>
<class-id>StCAD.StGeo.FunctionParser</class-id> <category>accessing</category>

<body package="xGeo" selector="container">container
	^container</body>

<body package="xGeo" selector="container:">container: geoItem 
	container := geoItem</body>

<body package="xGeo" selector="displacementFunctions">displacementFunctions
	"The methods 'displacement' and 'displacementFunctions' must have the same functions."

	| displacementFunctions |
	displacementFunctions := OrderedCollection new.
	displacementFunctions add: GEOrIJ.
	displacementFunctions add: GEOrIJKi.
	displacementFunctions add: GEOAngleIJz.
	displacementFunctions add: GEOdAngleIJx.
	displacementFunctions add: GEOdAngleIJy.
	^displacementFunctions</body>

<body package="xGeo" selector="functions">functions
	| functions |
	functions := super functions.
	functions addAll: self displacementFunctions.
	functions addAll: self velocityFunctions.
	^functions</body>

<body package="xGeo" selector="geoIJs">geoIJs
	^geoIJs</body>

<body package="xGeo" selector="parse:as:notifying:ifFail:">parse: textOrStream as: construct notifying: aRequestor ifFail: aBlock 
	self initScanner.
	self
		init: textOrStream
		notifying: aRequestor
		failBlock: aBlock.
	self perform: construct.
	tokenType == #doIt ifFalse: [self expected: 'Nothing more'].
	stack size = 1 ifFalse: [self notify: 'Stack size error, compiler bug!'].
	^stack</body>

<body package="xGeo" selector="parsePOVRay:as:notifying:ifFail:">parsePOVRay: textOrStream as: construct notifying: aRequestor ifFail: aBlock 
	units := StCAD.StMath.StMUnits new.
	self initScanner.
	self
		init: textOrStream
		notifying: aRequestor
		failBlock: aBlock.
	self perform: construct.
	stack size = 1 ifFalse: [self notify: 'Stack size error, compiler bug!'].
	source position: prevEnd.
	^stack</body>

<body package="xGeo" selector="parseUserFunction:notifying:ifFail:">parseUserFunction: userFunction notifying: aRequestor ifFail: aBlock 
	| func |
	units := userFunction units.
	self
		parse: userFunction funcText
		as: #expression
		notifying: aRequestor
		ifFail: aBlock.
	func := stack removeLast.
	stack addLast: func * userFunction myUnit.
	^stack</body>

<body package="xGeo" selector="units">units
	^units</body>

<body package="xGeo" selector="units:">units: argUnits 
	units := argUnits</body>

<body package="xGeo" selector="velocityFunctions">velocityFunctions
	"The methods 'velocity' and 'velocityFunctions' must have the same functions."

	| velocityFunctions |
	velocityFunctions := OrderedCollection new.
	velocityFunctions add: GEOvIJ.
	velocityFunctions add: GEOvrIJ.
	velocityFunctions add: GEOvIJKi.
	velocityFunctions add: GEOomeIJ.
	velocityFunctions add: GEOomeIJKi.
	^velocityFunctions</body>
</methods>

<methods>
<class-id>StCAD.StGeo.FunctionParser</class-id> <category>function</category>

<body package="xGeo" selector="displacement">displacement =
	(
		(
			word=#rIJ [GEOrIJ new * units length]
			| word=#angleIJz [GEOAngleIJz new * units angle]
			| word=#dAngleIJx [GEOdAngleIJx new * units angle]
			| word=#dAngleIJy [GEOdAngleIJy new * units angle]
		)
		$( geoIJ $) [self geoFunctionIJ]
	)
	|
	(
		word=#rIJKi [GEOrIJKi new * units length]
		$( geoIJ $, (word=#I [#I] | word=#J [#J] | word=#O [#O]) $, number $) [self geoFunctionIJKi]
	)</body>

<body package="xGeo" selector="doNotRemove">doNotRemove =
	"This dummy method contains characters used in the super classes."
	"Otherwise the typeTable is not correct."

	$, $- $+ $* $/ $^</body>

<body package="xGeo" selector="force">force =
	((word=#forceIJ [GEOForceIJ new]
	| word=#torqueIJ [GEOTorqueIJ new]
	) $( variable $, variable $) [
		| markerj markeri vel |
		markerj := stack removeLast.
		markeri := stack removeLast.
		vel := stack removeLast.
		vel markerI: markeri markerJ: markerj .
		vel]
	)
	|
	((word=#forceIJKi [GEOForceIJKi new]
	| word=#torqueIJKi [GEOTorqueIJKi new]
	) $( variable $, variable $, variable $, number $) [
		| axis markerk markerj markeri vel |
		axis := stack removeLast.
		markerk := stack removeLast.
		markerj := stack removeLast.
		markeri := stack removeLast.
		vel := stack removeLast.
		vel markerI: markeri markerJ: markerj markerK: markerk axisK: axis .
		vel]
	)</body>

<body package="xGeo" selector="geoFunctionIJ">geoFunctionIJ
	| geoIJ geoFunctionIJ |
	geoIJ := stack removeLast.
	geoFunctionIJ := stack removeLast.
	geoFunctionIJ geoIJ: geoIJ.
	geoFunctionIJ container: container.
	^geoFunctionIJ</body>

<body package="xGeo" selector="geoFunctionIJKi">geoFunctionIJKi
	| axis markerk geoIJ geoFunctionIJKi |
	axis := stack removeLast.
	markerk := stack removeLast.
	geoIJ := stack removeLast.
	geoFunctionIJKi := stack removeLast.
	geoFunctionIJKi
		geoIJ: geoIJ
		markerK: markerk
		axisK: axis.
	geoFunctionIJKi container: container.
	^geoFunctionIJKi</body>

<body package="xGeo" selector="geoIJ">geoIJ
	| var |
	^tokenType == #word
		ifTrue: 
			[var := geoIJs at: token asSymbol ifAbsent: [^false].
			stack addLast: var.
			self scanToken.
			true]
		ifFalse: [false]</body>

<body package="xGeo" selector="namedFunction">namedFunction =
	intrinsic
	| displacement
	| velocity
	| force</body>

<body package="xGeo" selector="velocity">velocity =
	(
		(
			word=#vIJ [GEOvIJ new * units velocity]
			| word=#vrIJ [GEOvrIJ new * units velocity]
			| word=#omeIJ [GEOomeIJ new * units omega]
		)
		$( geoIJ $) [self geoFunctionIJ]
	)
	|
	(
		(
			word=#vIJKi [GEOvIJKi new * units velocity]
			| word=#omeIJKi [GEOomeIJKi new * units omega]
		)
		$( geoIJ $, (word=#I [#I] | word=#J [#J] | word=#O [#O]) $, number $) [self geoFunctionIJKi]
	)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceFunctionParser</class-id> <category>function</category>

<body package="xGeo" selector="doNotRemove">doNotRemove =
	"This dummy method contains characters used in the super classes."
	"Otherwise the typeTable is not correct."

	$, $- $+ $* $/ $^</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJ class</class-id> <category>instance creation</category>

<body package="xGeo" selector="with:">with: geoIJ 
	^super new geoIJ: geoIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFunctionIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionTemplate">functionTemplate
	^self functionSymbol , '(geoIJ)'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="geoIJ:">geoIJ: geoij 
	geoIJ := geoij</body>

<body package="xGeo" selector="timeSeries">timeSeries
	^geoIJ timeSeries</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFunctionIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| eFrmI eFrmJ distIeJe |
	eFrmI := geoIJ aMarkerI mbdObject.
	eFrmJ := geoIJ aMarkerJ mbdObject.
	distIeJe := MbDSymbolicFunction new.
	distIeJe x: (self mbdClass withFrmI: eFrmI frmJ: eFrmJ).
	self x: distIeJe expression: (distIeJe times: self mbdUnit)</body>

<body package="xGeo" selector="createPOVRay">createPOVRay
	| times dataSeries geoTime spline |
	times := self timeSeries.
	dataSeries := self dataSeries.
	geoTime := self geoTime.
	spline := StMGeneralSpline
				with: geoTime
				order: 0
				xs: times
				ys: dataSeries.
	self x: spline expression: spline</body>

<body package="xGeo" selector="mbdClass">mbdClass
	self subclassResponsibility</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	self subclassResponsibility</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvrIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'vrIJ'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvrIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ vIJRadial]</body>

<body package="xGeo" selector="dimension">dimension
	^'velocity'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOvrIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDVelRadIeqcJeqc</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits velocity</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'vIJ'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ vIJ]</body>

<body package="xGeo" selector="dimension">dimension
	^'velocity'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOvIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDVelMagIecJec</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits velocity</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOForceIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'force'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOForceIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits force</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAngleIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'angle'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits angle</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOWEFace</class-id> <category>accessing</category>

<body package="xGeo" selector="addCurveMarker:">addCurveMarker: geoMarker 
	geoMarker refFrame refFrame: polyline refFrame.
	container addCurveMarker: geoMarker</body>

<body package="xGeo" selector="addMarker1:">addMarker1: geoMarker 
	| markers |
	geoMarker container: self.
	geoMarker refFrame refFrame: polyline refFrame.
	markers := self markers.
	markers isNil
		ifTrue: 
			[markers := IdentitySet new.
			self markers: markers].
	markers add: geoMarker</body>

<body package="xGeo" selector="addMarker:">addMarker: geoMarker 
	geoMarker refFrame refFrame: polyline refFrame.
	geoMarker guideFrame: polyline refFrame.
	container addMarker: geoMarker</body>

<body package="xGeo" selector="aPolyline">aPolyline
	^polyline</body>

<body package="xGeo" selector="container:edge:">container: cont edge: edg 
	container := cont.
	edge := edg</body>

<body package="xGeo" selector="edge">edge
	^edge</body>

<body package="xGeo" selector="edge:">edge: wingedEdge 
	edge := wingedEdge</body>

<body package="xGeo" selector="eqnOfPlaneInPart">eqnOfPlaneInPart
	| partRefFrame planeRefFrame abc rPtPlPt d answer partRefFrameAOfT |
	partRefFrame := self part refFrame.
	planeRefFrame := polyline refFrame.
	partRefFrameAOfT := partRefFrame aAOf transpose.
	abc := partRefFrameAOfT timesFullColumn: (planeRefFrame aAOf column: 3).
	rPtPlPt := partRefFrameAOfT timesFullColumn: planeRefFrame rOfO - partRefFrame rOfO.
	d := (abc dot: rPtPlPt) negated.
	answer := StMFullColumn new: 4.
	answer at: 1 putFullColumn: abc.
	answer at: 4 put: d.
	^answer</body>

<body package="xGeo" selector="inPlaneFrame">inPlaneFrame
	^self interface projectionFrame</body>

<body package="xGeo" selector="isFace">isFace
	^true</body>

<body package="xGeo" selector="isPlanar">isPlanar
	^true</body>

<body package="xGeo" selector="markers">markers
	^container markers</body>

<body package="xGeo" selector="movingFrame">movingFrame
	^self part refFrame</body>

<body package="xGeo" selector="nvertex">nvertex
	^polyline rfpointsf size - 1</body>

<body package="xGeo" selector="plane">plane
	^polyline refFrame</body>

<body package="xGeo" selector="polyline">polyline
	^polyline</body>

<body package="xGeo" selector="polyline:">polyline: poly 
	polyline := poly.
	polyline container: self</body>

<body package="xGeo" selector="refFrame">refFrame
	^polyline refFrame</body>

<body package="xGeo" selector="rOpointsO">rOpointsO
	| rPvertexsP nvertex rOpointsO partRefFrame rOPO aAOP rPpP rOpO |
	rPvertexsP := edge faceVertexsFor: self.
	nvertex := rPvertexsP size.
	rOpointsO := Array new: nvertex + 1.
	partRefFrame := self part refFrame.
	rOPO := partRefFrame rOfO.
	aAOP := partRefFrame aAOf.
	1 to: nvertex
		do: 
			[:i | 
			rPpP := (rPvertexsP at: i) point.
			rOpO := rOPO + (aAOP timesFullColumn: rPpP).
			rOpointsO at: i put: rOpO].
	rOpointsO at: nvertex + 1 put: (rOpointsO at: 1).
	^rOpointsO</body>

<body package="xGeo" selector="rPpointsP">rPpointsP
	| partRefFrame |
	partRefFrame := self part refFrame.
	^polyline rOpointsO collect: [:rOpO | partRefFrame rfpffromrOpO: rOpO]</body>

<body package="xGeo" selector="solidModel">solidModel
	^container ifNotNil: [:aSup | aSup solidModel]</body>

<body package="xGeo" selector="translateSelfBy:">translateSelfBy: delta 
	^self part translateSelfBy: delta</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWEFace</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	"edge is updated in GEOSolidModel&gt;postCopy."

	super postCopy.
	self polyline: polyline copy</body>

<body package="xGeo" selector="postCopy1">postCopy1
	"Do self&gt;markers first because marker set is stored in eventTable."
	"edge is updated in GEOSolidModel&gt;postCopy."

	| originalMarkers |
	originalMarkers := self markers.
	super postCopy.
	self polyline: polyline copy.
	originalMarkers notNil ifTrue: [originalMarkers do: [:marker | self addMarker: marker copy]]</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	polyline preSave</body>

<body package="xGeo" selector="release">release
	polyline release.
	super release</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWEFace</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	polyline renderPolygonOn: aRenderingContext</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	polyline renderPolyfaceOn: aRenderingContext</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOWEFace</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aPolyline magnifySelf: aDouble</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnimationData class</class-id> <category>instance creation</category>

<body package="xGeo" selector="new:">new: integer 
	^super new initialize: integer</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnimationData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	nframe := 1000000.
	icurrent := 1.
	istart := 1.
	iend := 1000000.
	isForward := true.
	framesPerSecond := 30</body>

<body package="xGeo" selector="initialize:">initialize: integer 
	nframe := integer.
	iend := integer</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnimationData</class-id> <category>accessing</category>

<body package="xGeo" selector="framesPerSecond">framesPerSecond
	^framesPerSecond</body>

<body package="xGeo" selector="framesPerSecond:">framesPerSecond: integer 
	framesPerSecond := integer</body>

<body package="xGeo" selector="icurrent">icurrent
	^icurrent</body>

<body package="xGeo" selector="icurrent:">icurrent: integer 
	icurrent := integer</body>

<body package="xGeo" selector="iend">iend
	^iend</body>

<body package="xGeo" selector="iend:">iend: integer 
	iend := integer abs min: nframe</body>

<body package="xGeo" selector="isForward">isForward
	^isForward</body>

<body package="xGeo" selector="isForward:">isForward: bool 
	isForward := bool</body>

<body package="xGeo" selector="istart">istart
	^istart</body>

<body package="xGeo" selector="istart:">istart: integer 
	istart := integer.
	istart := integer abs min: nframe</body>

<body package="xGeo" selector="nframe">nframe
	^nframe</body>

<body package="xGeo" selector="nframe:">nframe: integer 
	nframe := 0 max: integer abs.
	istart notNil ifTrue: [istart := istart min: nframe].
	iend notNil ifTrue: [iend := iend min: nframe]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnimationData</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'AnimationParameters'.
	aStream
		storeLevel: level + 1
		title: 'nframe'
		object: nframe.
	aStream
		storeLevel: level + 1
		title: 'icurrent'
		object: icurrent.
	aStream
		storeLevel: level + 1
		title: 'istart'
		object: istart.
	aStream
		storeLevel: level + 1
		title: 'iend'
		object: iend.
	aStream
		storeLevel: level + 1
		title: 'isForward'
		object: isForward.
	aStream
		storeLevel: level + 1
		title: 'framesPerSecond'
		object: framesPerSecond</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnimationData</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aDataAnimation |
	aDataAnimation := CADSM.Misc.CADSMDataAnimation new.
	aCADSMTest at: self put: aDataAnimation.
	aDataAnimation
		nframe: nframe;
		icurrent: icurrent;
		istart: istart;
		iend: iend;
		isForward: isForward;
		framesPerSecond: framesPerSecond.
	^aDataAnimation</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSSdotSddotData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSSdotSddotData</class-id> <category>accessing</category>

<body package="xGeo" selector="s">s
	^s</body>

<body package="xGeo" selector="s:">s: col 
	s := col</body>

<body package="xGeo" selector="sddot">sddot
	^sddot</body>

<body package="xGeo" selector="sddot:">sddot: col 
	sddot := col</body>

<body package="xGeo" selector="sdot">sdot
	^sdot</body>

<body package="xGeo" selector="sdot:">sdot: col 
	sdot := col</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOKineIKineJ</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOKineIKineJ</class-id> <category>accessing</category>

<body package="xGeo" selector="aAIJ">aAIJ
	^self aAOI transpose timesFullMatrix: self aAOJ</body>

<body package="xGeo" selector="aAOI">aAOI
	^kineI aAOf</body>

<body package="xGeo" selector="aAOIT">aAOIT
	^kineI aAOf transpose</body>

<body package="xGeo" selector="aAOJ">aAOJ
	^kineJ aAOf</body>

<body package="xGeo" selector="aIJ">aIJ
	^self aIJI length</body>

<body package="xGeo" selector="aIJI">aIJI
	| rIJI omeOII |
	rIJI := self rIJI.
	omeOII := self omeOII.
	^(self aAOIT timesFullColumn: self aOJO - self aOIO)
		- ((self alpOII cross: rIJI)
				+ (omeOII cross: (omeOII cross: rIJI)) + (2.0d * (omeOII cross: self vIJI)))</body>

<body package="xGeo" selector="aIJI1">aIJI1
	^self aIJI at: 1</body>

<body package="xGeo" selector="aIJI2">aIJI2
	^self aIJI at: 2</body>

<body package="xGeo" selector="aIJI3">aIJI3
	^self aIJI at: 3</body>

<body package="xGeo" selector="alpIJ">alpIJ
	^self alpIJI length</body>

<body package="xGeo" selector="alpIJI">alpIJI
	^(self aAOIT timesFullColumn: self alpOJO - self alpOIO)
		- (self omeOII cross: self omeIJI)</body>

<body package="xGeo" selector="alpIJI1">alpIJI1
	^self alpIJI at: 1</body>

<body package="xGeo" selector="alpIJI2">alpIJI2
	^self alpIJI at: 2</body>

<body package="xGeo" selector="alpIJI3">alpIJI3
	^self alpIJI at: 3</body>

<body package="xGeo" selector="alpOII">alpOII
	^self aAOIT timesFullColumn: self alpOIO</body>

<body package="xGeo" selector="alpOIO">alpOIO
	^kineI alpOfO</body>

<body package="xGeo" selector="alpOJO">alpOJO
	^kineJ alpOfO</body>

<body package="xGeo" selector="aOIO">aOIO
	^kineI aOfO</body>

<body package="xGeo" selector="aOJO">aOJO
	^kineJ aOfO</body>

<body package="xGeo" selector="bryantIJ">bryantIJ
	^self aAIJ bryantAngles</body>

<body package="xGeo" selector="bryantIJ1">bryantIJ1
	^self bryantIJ at: 1</body>

<body package="xGeo" selector="bryantIJ2">bryantIJ2
	^self bryantIJ at: 2</body>

<body package="xGeo" selector="bryantIJ3">bryantIJ3
	^self bryantIJ at: 3</body>

<body package="xGeo" selector="centripetalAccIJ">centripetalAccIJ
	^self centripetalAccIJI length</body>

<body package="xGeo" selector="centripetalAccIJI">centripetalAccIJI
	| omeOII |
	omeOII := self omeOII.
	^omeOII cross: (omeOII cross: self rIJI)</body>

<body package="xGeo" selector="centripetalAccIJI1">centripetalAccIJI1
	^self centripetalAccIJI at: 1</body>

<body package="xGeo" selector="centripetalAccIJI2">centripetalAccIJI2
	^self centripetalAccIJI at: 2</body>

<body package="xGeo" selector="centripetalAccIJI3">centripetalAccIJI3
	^self centripetalAccIJI at: 3</body>

<body package="xGeo" selector="coriollisAccIJ">coriollisAccIJ
	^self coriollisAccIJI length</body>

<body package="xGeo" selector="coriollisAccIJI">coriollisAccIJI
	^2.0d * (self omeOII cross: self vIJI)</body>

<body package="xGeo" selector="coriollisAccIJI1">coriollisAccIJI1
	^self coriollisAccIJI at: 1</body>

<body package="xGeo" selector="coriollisAccIJI2">coriollisAccIJI2
	^self coriollisAccIJI at: 2</body>

<body package="xGeo" selector="coriollisAccIJI3">coriollisAccIJI3
	^self coriollisAccIJI at: 3</body>

<body package="xGeo" selector="dataTypes">dataTypes
	"
	rOJO := rOIO + aAOI*rIJI. 
	vOJO := vOIO + aAOI*vIJI + aAOIdot*rIJI. 
	_	:= vOIO + aAOI*vIJI + aAOI*(omeOII cross: rIJI). 
	aOJO := aOIO + aAOI*aIJI + aAOIdot*vIJI + aAOIdot*vIJI + aAOIddot*rIJI. 
	_	:= aOIO + aAOI*aIJI 
	_		+ aAOI*((alpOII cross: rIJI) + (omeOII cross: (omeOII cross: rIJI)) + 2*(omeOII cross: vIJI)). 
	
	rIJI := aAOIT*(rOJO - rOIO). 
	vIJI := aAOIT*(vOJO - vOIO) - (omeOII cross: rIJI). 
	aIJI := aAOIT*(aOJO - aOIO) 
	_		- ((alpOII cross: rIJI) + (omeOII cross: (omeOII cross: rIJI)) + 2*(omeOII cross: vIJI)). 
	
	omeOJO := omeOIO + aAOI*omeIJI. 
	alpOJO := alpOIO + aAOI*alpIJI + aAOIdot*omeIJI. 
	_	:= alpOIO + aAOI*alpIJI + aAOI*(omeOII cross: omeIJI). 
	
	omeIJI := aAOIT*(omeOJO - omeOIO). 
	alpIJI := aAOIT*(alpOJO - alpOIO) - (omeOII cross: omeIJI). 
	"

	| answer |
	answer := OrderedCollection new.
	answer add: #time.
	answer add: #rIJI1.
	answer add: #rIJI2.
	answer add: #rIJI3.
	answer add: #rIJ.
	answer add: #vIJI1.
	answer add: #vIJI2.
	answer add: #vIJI3.
	answer add: #vIJ.
	answer add: #vIJRadial.
	answer add: #aIJI1.
	answer add: #aIJI2.
	answer add: #aIJI3.
	answer add: #aIJ.
	answer add: #bryantIJ1.
	answer add: #bryantIJ2.
	answer add: #bryantIJ3.
	answer add: #omeIJI1.
	answer add: #omeIJI2.
	answer add: #omeIJI3.
	answer add: #omeIJ.
	answer add: #alpIJI1.
	answer add: #alpIJI2.
	answer add: #alpIJI3.
	answer add: #alpIJ.
	answer add: #transverseVelIJI1.
	answer add: #transverseVelIJI2.
	answer add: #transverseVelIJI3.
	answer add: #transverseVelIJ.
	answer add: #transverseAccIJI1.
	answer add: #transverseAccIJI2.
	answer add: #transverseAccIJI3.
	answer add: #transverseAccIJ.
	answer add: #centripetalAccIJI1.
	answer add: #centripetalAccIJI2.
	answer add: #centripetalAccIJI3.
	answer add: #centripetalAccIJ.
	answer add: #coriollisAccIJI1.
	answer add: #coriollisAccIJI2.
	answer add: #coriollisAccIJI3.
	answer add: #coriollisAccIJ.
	^answer</body>

<body package="xGeo" selector="eulerAngleszyxIJ">eulerAngleszyxIJ
	^GEOEulerAngleszyx fromA: self aAIJ</body>

<body package="xGeo" selector="kineI:">kineI: geoKine 
	kineI := geoKine</body>

<body package="xGeo" selector="kineJ:">kineJ: geoKine 
	kineJ := geoKine</body>

<body package="xGeo" selector="omeIJ">omeIJ
	^self omeIJI length</body>

<body package="xGeo" selector="omeIJI">omeIJI
	^self aAOIT timesFullColumn: self omeOJO - self omeOIO</body>

<body package="xGeo" selector="omeIJI1">omeIJI1
	^self omeIJI at: 1</body>

<body package="xGeo" selector="omeIJI2">omeIJI2
	^self omeIJI at: 2</body>

<body package="xGeo" selector="omeIJI3">omeIJI3
	^self omeIJI at: 3</body>

<body package="xGeo" selector="omeOII">omeOII
	^self aAOIT timesFullColumn: self omeOIO</body>

<body package="xGeo" selector="omeOIO">omeOIO
	^kineI omeOfO</body>

<body package="xGeo" selector="omeOJO">omeOJO
	^kineJ omeOfO</body>

<body package="xGeo" selector="rIJ">rIJ
	^self rIJI length</body>

<body package="xGeo" selector="rIJI">rIJI
	^self aAOIT timesFullColumn: self rOJO - self rOIO</body>

<body package="xGeo" selector="rIJI1">rIJI1
	^self rIJI at: 1</body>

<body package="xGeo" selector="rIJI2">rIJI2
	^self rIJI at: 2</body>

<body package="xGeo" selector="rIJI3">rIJI3
	^self rIJI at: 3</body>

<body package="xGeo" selector="rOIO">rOIO
	^kineI rOfO</body>

<body package="xGeo" selector="rOJO">rOJO
	^kineJ rOfO</body>

<body package="xGeo" selector="time">time
	^kineI time</body>

<body package="xGeo" selector="timetime">timetime
	^kineI timetime</body>

<body package="xGeo" selector="transverseAccIJ">transverseAccIJ
	^self transverseAccIJI length</body>

<body package="xGeo" selector="transverseAccIJI">transverseAccIJI
	^self alpOII cross: self rIJI</body>

<body package="xGeo" selector="transverseAccIJI1">transverseAccIJI1
	^self transverseAccIJI at: 1</body>

<body package="xGeo" selector="transverseAccIJI2">transverseAccIJI2
	^self transverseAccIJI at: 2</body>

<body package="xGeo" selector="transverseAccIJI3">transverseAccIJI3
	^self transverseAccIJI at: 3</body>

<body package="xGeo" selector="transverseVelIJ">transverseVelIJ
	^self transverseVelIJI length</body>

<body package="xGeo" selector="transverseVelIJI">transverseVelIJI
	^self omeOII cross: self rIJI</body>

<body package="xGeo" selector="transverseVelIJI1">transverseVelIJI1
	^self transverseVelIJI at: 1</body>

<body package="xGeo" selector="transverseVelIJI2">transverseVelIJI2
	^self transverseVelIJI at: 2</body>

<body package="xGeo" selector="transverseVelIJI3">transverseVelIJI3
	^self transverseVelIJI at: 3</body>

<body package="xGeo" selector="vIJ">vIJ
	^self vIJI length</body>

<body package="xGeo" selector="vIJI">vIJI
	^(self aAOIT timesFullColumn: self vOJO - self vOIO)
		- (self omeOII cross: self rIJI)</body>

<body package="xGeo" selector="vIJI1">vIJI1
	^self vIJI at: 1</body>

<body package="xGeo" selector="vIJI2">vIJI2
	^self vIJI at: 2</body>

<body package="xGeo" selector="vIJI3">vIJI3
	^self vIJI at: 3</body>

<body package="xGeo" selector="vIJRadial">vIJRadial
	| ur |
	^self rIJI length &gt; 0
		ifTrue: 
			[ur := self rIJI copy normalizeSelf.
			self vIJI dot: ur]
		ifFalse: [self vIJI length]</body>

<body package="xGeo" selector="vOIO">vOIO
	^kineI vOfO</body>

<body package="xGeo" selector="vOJO">vOJO
	^kineJ vOfO</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORelPosVelAccData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelPosVelAccData</class-id> <category>accessing</category>

<body package="xGeo" selector="aAFf">aAFf
	aAFf == nil ifTrue: [self aAFf: (StMFullMatrix identity: 3)].
	^aAFf</body>

<body package="xGeo" selector="aAFf:">aAFf: mat 
	aAFf := mat</body>

<body package="xGeo" selector="aAOf">aAOf
	aAOf == nil ifTrue: [self aAOf: (StMFullMatrix identity: 3)].
	^aAOf</body>

<body package="xGeo" selector="aAOf:">aAOf: mat 
	aAOf := mat</body>

<body package="xGeo" selector="aFf">aFf
	^aFfF length</body>

<body package="xGeo" selector="aFfF">aFfF
	aFfF == nil ifTrue: [self aFfF: (StMFullColumn zero: 3)].
	^aFfF</body>

<body package="xGeo" selector="aFfF1">aFfF1
	^aFfF at: 1</body>

<body package="xGeo" selector="aFfF2">aFfF2
	^aFfF at: 2</body>

<body package="xGeo" selector="aFfF3">aFfF3
	^aFfF at: 3</body>

<body package="xGeo" selector="aFfF:">aFfF: col 
	aFfF := col</body>

<body package="xGeo" selector="alpFf">alpFf
	^self alpFfF length</body>

<body package="xGeo" selector="alpFfF">alpFfF
	alpFfF == nil ifTrue: [self alpFfF: (StMFullColumn zero: 3)].
	^alpFfF</body>

<body package="xGeo" selector="alpFfF1">alpFfF1
	^alpFfF at: 1</body>

<body package="xGeo" selector="alpFfF2">alpFfF2
	^alpFfF at: 2</body>

<body package="xGeo" selector="alpFfF3">alpFfF3
	^alpFfF at: 3</body>

<body package="xGeo" selector="alpFfF:">alpFfF: col 
	alpFfF := col</body>

<body package="xGeo" selector="alpOf">alpOf
	^self alpOfO length</body>

<body package="xGeo" selector="alpOfO">alpOfO
	alpOfO == nil ifTrue: [self alpOfO: (StMFullColumn zero: 3)].
	^alpOfO</body>

<body package="xGeo" selector="alpOfO1">alpOfO1
	^alpOfO at: 1</body>

<body package="xGeo" selector="alpOfO2">alpOfO2
	^alpOfO at: 2</body>

<body package="xGeo" selector="alpOfO3">alpOfO3
	^alpOfO at: 3</body>

<body package="xGeo" selector="alpOfO:">alpOfO: col 
	alpOfO := col</body>

<body package="xGeo" selector="aOf">aOf
	^aOfO length</body>

<body package="xGeo" selector="aOfO">aOfO
	aOfO == nil ifTrue: [self aOfO: (StMFullColumn zero: 3)].
	^aOfO</body>

<body package="xGeo" selector="aOfO1">aOfO1
	^aOfO at: 1</body>

<body package="xGeo" selector="aOfO2">aOfO2
	^aOfO at: 2</body>

<body package="xGeo" selector="aOfO3">aOfO3
	^aOfO at: 3</body>

<body package="xGeo" selector="aOfO:">aOfO: col 
	aOfO := col</body>

<body package="xGeo" selector="bryantFf1">bryantFf1
	^aAFf bryantAngles at: 1</body>

<body package="xGeo" selector="bryantFf2">bryantFf2
	^aAFf bryantAngles at: 2</body>

<body package="xGeo" selector="bryantFf3">bryantFf3
	^aAFf bryantAngles at: 3</body>

<body package="xGeo" selector="bryantOf1">bryantOf1
	^aAOf bryantAngles at: 1</body>

<body package="xGeo" selector="bryantOf2">bryantOf2
	^aAOf bryantAngles at: 2</body>

<body package="xGeo" selector="bryantOf3">bryantOf3
	^aAOf bryantAngles at: 3</body>

<body package="xGeo" selector="dataTypes">dataTypes
	| answer |
	answer := OrderedCollection new.
	answer add: #time.
	answer add: #rFfF1.
	answer add: #rFfF2.
	answer add: #rFfF3.
	answer add: #rFf.
	answer add: #rOfO1.
	answer add: #rOfO2.
	answer add: #rOfO3.
	answer add: #rOf.
	answer add: #vFfF1.
	answer add: #vFfF2.
	answer add: #vFfF3.
	answer add: #vFf.
	answer add: #vFfRadial.
	answer add: #vOfO1.
	answer add: #vOfO2.
	answer add: #vOfO3.
	answer add: #vOf.
	answer add: #vOfRadial.
	answer add: #aFfF1.
	answer add: #aFfF2.
	answer add: #aFfF3.
	answer add: #aFf.
	answer add: #aOfO1.
	answer add: #aOfO2.
	answer add: #aOfO3.
	answer add: #aOf.
	answer add: #bryantFf1.
	answer add: #bryantFf2.
	answer add: #bryantFf3.
	answer add: #bryantOf1.
	answer add: #bryantOf2.
	answer add: #bryantOf3.
	answer add: #omeFfF1.
	answer add: #omeFfF2.
	answer add: #omeFfF3.
	answer add: #omeFf.
	answer add: #omeOfO1.
	answer add: #omeOfO2.
	answer add: #omeOfO3.
	answer add: #omeOf.
	answer add: #alpFfF1.
	answer add: #alpFfF2.
	answer add: #alpFfF3.
	answer add: #alpFf.
	answer add: #alpOfO1.
	answer add: #alpOfO2.
	answer add: #alpOfO3.
	answer add: #alpOf.
	^answer</body>

<body package="xGeo" selector="omeFf">omeFf
	^omeFfF length</body>

<body package="xGeo" selector="omeFfF">omeFfF
	omeFfF == nil ifTrue: [self omeFfF: (StMFullColumn zero: 3)].
	^omeFfF</body>

<body package="xGeo" selector="omeFfF1">omeFfF1
	^omeFfF at: 1</body>

<body package="xGeo" selector="omeFfF2">omeFfF2
	^omeFfF at: 2</body>

<body package="xGeo" selector="omeFfF3">omeFfF3
	^omeFfF at: 3</body>

<body package="xGeo" selector="omeFfF:">omeFfF: col 
	omeFfF := col</body>

<body package="xGeo" selector="omeOf">omeOf
	^omeOfO length</body>

<body package="xGeo" selector="omeOfO">omeOfO
	omeOfO == nil ifTrue: [self omeOfO: (StMFullColumn zero: 3)].
	^omeOfO</body>

<body package="xGeo" selector="omeOfO1">omeOfO1
	^omeOfO at: 1</body>

<body package="xGeo" selector="omeOfO2">omeOfO2
	^omeOfO at: 2</body>

<body package="xGeo" selector="omeOfO3">omeOfO3
	^omeOfO at: 3</body>

<body package="xGeo" selector="omeOfO:">omeOfO: col 
	omeOfO := col</body>

<body package="xGeo" selector="rFf">rFf
	^rFfF length</body>

<body package="xGeo" selector="rFfF">rFfF
	rFfF == nil ifTrue: [self rFfF: (StMFullColumn zero: 3)].
	^rFfF</body>

<body package="xGeo" selector="rFfF1">rFfF1
	^rFfF at: 1</body>

<body package="xGeo" selector="rFfF2">rFfF2
	^rFfF at: 2</body>

<body package="xGeo" selector="rFfF3">rFfF3
	^rFfF at: 3</body>

<body package="xGeo" selector="rFfF:">rFfF: col 
	rFfF := col</body>

<body package="xGeo" selector="rOf">rOf
	^rOfO length</body>

<body package="xGeo" selector="rOfO">rOfO
	rOfO == nil ifTrue: [self rOfO: (StMFullColumn zero: 3)].
	^rOfO</body>

<body package="xGeo" selector="rOfO1">rOfO1
	^rOfO at: 1</body>

<body package="xGeo" selector="rOfO2">rOfO2
	^rOfO at: 2</body>

<body package="xGeo" selector="rOfO3">rOfO3
	^rOfO at: 3</body>

<body package="xGeo" selector="rOfO:">rOfO: col 
	rOfO := col</body>

<body package="xGeo" selector="time">time
	^time</body>

<body package="xGeo" selector="time:">time: double 
	time := double</body>

<body package="xGeo" selector="timetime">timetime
	^time @ time</body>

<body package="xGeo" selector="vFf">vFf
	^vFfF length</body>

<body package="xGeo" selector="vFfF">vFfF
	vFfF == nil ifTrue: [self vFfF: (StMFullColumn zero: 3)].
	^vFfF</body>

<body package="xGeo" selector="vFfF1">vFfF1
	^vFfF at: 1</body>

<body package="xGeo" selector="vFfF2">vFfF2
	^vFfF at: 2</body>

<body package="xGeo" selector="vFfF3">vFfF3
	^vFfF at: 3</body>

<body package="xGeo" selector="vFfF:">vFfF: col 
	vFfF := col</body>

<body package="xGeo" selector="vFfRadial">vFfRadial
	| ur |
	^rFfF length &gt; 0 
		ifTrue: 
			[ur := rFfF copy normalizeSelf.
			vFfF dot: ur]
		ifFalse: [vFfF length]</body>

<body package="xGeo" selector="vOf">vOf
	^vOfO length</body>

<body package="xGeo" selector="vOfO">vOfO
	vOfO == nil ifTrue: [self vOfO: (StMFullColumn zero: 3)].
	^vOfO</body>

<body package="xGeo" selector="vOfO1">vOfO1
	^vOfO at: 1</body>

<body package="xGeo" selector="vOfO2">vOfO2
	^vOfO at: 2</body>

<body package="xGeo" selector="vOfO3">vOfO3
	^vOfO at: 3</body>

<body package="xGeo" selector="vOfO:">vOfO: col 
	vOfO := col</body>

<body package="xGeo" selector="vOfRadial">vOfRadial
	| ur |
	^rOfO length &gt; 0
		ifTrue: 
			[ur := rOfO copy normalizeSelf.
			vOfO dot: ur]
		ifFalse: [vOfO length]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelPosVelAccData</class-id> <category>ops on self</category>

<body package="xGeo" selector="zeroSelf">zeroSelf
	rFfF := (StMFullColumn zero: 3).
	aAFf := (StMFullMatrix identity: 3).
	vFfF := (StMFullColumn zero: 3).
	omeFfF := (StMFullColumn zero: 3).
	aFfF := (StMFullColumn zero: 3).
	alpFfF := (StMFullColumn zero: 3).
	rOfO := (StMFullColumn zero: 3).
	aAOf := (StMFullMatrix identity: 3).
	vOfO := (StMFullColumn zero: 3).
	omeOfO := (StMFullColumn zero: 3).
	aOfO := (StMFullColumn zero: 3).
	alpOfO := (StMFullColumn zero: 3).
	time := 0.0d</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOForceTorqueData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOForceTorqueData</class-id> <category>accessing</category>

<body package="xGeo" selector="aFIO">aFIO
	aFIO == nil ifTrue: [self aFIO: (StMFullColumn zero: 3)].
	^aFIO</body>

<body package="xGeo" selector="aFIO:">aFIO: col 
	aFIO := col</body>

<body package="xGeo" selector="asArray">asArray
	| aStream |
	aStream := (Array new: 6) writeStream.
	aStream nextPutAll: self aFIO.
	aStream nextPutAll: self aTIO.
	^aStream contents</body>

<body package="xGeo" selector="aTIO">aTIO
	aTIO == nil ifTrue: [self aTIO: (StMFullColumn zero: 3)].
	^aTIO</body>

<body package="xGeo" selector="aTIO:">aTIO: col 
	aTIO := col</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFourierTransformData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFourierTransformData</class-id> <category>accessing</category>

<body package="xGeo" selector="aFx">aFx
	^aFx</body>

<body package="xGeo" selector="aFx:">aFx: realPart 
	aFx := realPart</body>

<body package="xGeo" selector="aFy">aFy
	^aFy</body>

<body package="xGeo" selector="aFy:">aFy: imPart 
	aFy := imPart</body>

<body package="xGeo" selector="f">f
	^f</body>

<body package="xGeo" selector="f:">f: frequency 
	f := frequency</body>

<body package="xGeo" selector="magnitude">magnitude
	^(aFx * aFx + (aFy * aFy)) sqrt</body>

<body package="xGeo" selector="oneSidedSpectralDensity">oneSidedSpectralDensity
	"One sided spectral density of real functions."

	^2 * (aFx * aFx + (aFy * aFy))</body>

<body package="xGeo" selector="phase">phase
	^Double arcTan0to2piY: aFy overX: aFx</body>

<body package="xGeo" selector="phase1">phase1
	^Double arcTanMpiTOpiY: aFy overX: aFx</body>

<body package="xGeo" selector="phaseDegrees">phaseDegrees
	^[(Double arcTan0to2piY: aFy overX: aFx) radiansToDegrees] on: Error
		do: [:ex | 0.0d]</body>

<body package="xGeo" selector="spectralDensity">spectralDensity
	"One sided spectral density of real functions."

	^2 * (aFx * aFx + (aFy * aFy))</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPosVelAccData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPosVelAccData</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	rOfO ifNotNil: [rOfO magnifySelf: aDouble].
	vOfO ifNotNil: [vOfO magnifySelf: aDouble].
	aOfO ifNotNil: [aOfO magnifySelf: aDouble]</body>

<body package="xGeo" selector="translateBy:">translateBy: shiftXYZ 
	self rOfO: rOfO + shiftXYZ</body>

<body package="xGeo" selector="zeroSelf">zeroSelf
	rOfO := (StMFullColumn zero: 3).
	aAOf := (StMFullMatrix identity: 3).
	vOfO := (StMFullColumn zero: 3).
	omeOfO := (StMFullColumn zero: 3).
	aOfO := (StMFullColumn zero: 3).
	alpOfO := (StMFullColumn zero: 3)</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPosVelAccData</class-id> <category>accessing</category>

<body package="xGeo" selector="a4by4Matrix">a4by4Matrix
	^StMFullMatrix a4by4MatrixFromA: self aAOf r: self rOfO</body>

<body package="xGeo" selector="a4by4TMatrix">a4by4TMatrix
	^self a4by4Matrix transpose</body>

<body package="xGeo" selector="aAOf">aAOf
	aAOf == nil ifTrue: [self aAOf: (StMFullMatrix identity: 3)].
	^aAOf</body>

<body package="xGeo" selector="aAOf:">aAOf: mat 
	aAOf := mat</body>

<body package="xGeo" selector="alpOfO">alpOfO
	alpOfO == nil ifTrue: [self alpOfO: (StMFullColumn zero: 3)].
	^alpOfO</body>

<body package="xGeo" selector="alpOfO:">alpOfO: col 
	alpOfO := col</body>

<body package="xGeo" selector="aOfO">aOfO
	aOfO == nil ifTrue: [self aOfO: (StMFullColumn zero: 3)].
	^aOfO</body>

<body package="xGeo" selector="aOfO:">aOfO: col 
	aOfO := col</body>

<body package="xGeo" selector="asArray">asArray
	| aStream |
	aStream := (Array new: 19) writeStream.
	aStream nextPutAll: self rOfO.
	aStream nextPutAll: self aAOf eulerParameters.
	aStream nextPutAll: self vOfO.
	aStream nextPutAll: self omeOfO.
	aStream nextPutAll: self aOfO.
	aStream nextPutAll: self alpOfO.
	^aStream contents</body>

<body package="xGeo" selector="eulerParameters">eulerParameters
	^self aAOf eulerParameters</body>

<body package="xGeo" selector="normalAndRotation">normalAndRotation
	^self aAOf normalAndRotation</body>

<body package="xGeo" selector="omeOfO">omeOfO
	omeOfO == nil ifTrue: [self omeOfO: (StMFullColumn zero: 3)].
	^omeOfO</body>

<body package="xGeo" selector="omeOfO:">omeOfO: col 
	omeOfO := col</body>

<body package="xGeo" selector="rOfO">rOfO
	rOfO == nil ifTrue: [self rOfO: (StMFullColumn zero: 3)].
	^rOfO</body>

<body package="xGeo" selector="rOfO:">rOfO: col 
	rOfO := col</body>

<body package="xGeo" selector="vOfO">vOfO
	vOfO == nil ifTrue: [self vOfO: (StMFullColumn zero: 3)].
	^vOfO</body>

<body package="xGeo" selector="vOfO:">vOfO: col 
	vOfO := col</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPosVelAccData</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aDataPosVelAcc |
	aDataPosVelAcc := CADSM.Misc.CADSMDataPosVelAcc new.
	aCADSMTest at: self put: aDataPosVelAcc.
	aDataPosVelAcc
		rFfF: rOfO;
		aAFf: aAOf;
		vFfF: vOfO;
		omeFfF: omeOfO;
		aFfF: aOfO;
		alpFfF: alpOfO.
	^aDataPosVelAcc</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTimePosVelAccData</class-id> <category>accessing</category>

<body package="xGeo" selector="alpOf">alpOf
	^self alpOfO length</body>

<body package="xGeo" selector="alpOfO1">alpOfO1
	^alpOfO at: 1</body>

<body package="xGeo" selector="alpOfO2">alpOfO2
	^alpOfO at: 2</body>

<body package="xGeo" selector="alpOfO3">alpOfO3
	^alpOfO at: 3</body>

<body package="xGeo" selector="aOf">aOf
	^aOfO length</body>

<body package="xGeo" selector="aOfO1">aOfO1
	^aOfO at: 1</body>

<body package="xGeo" selector="aOfO2">aOfO2
	^aOfO at: 2</body>

<body package="xGeo" selector="aOfO3">aOfO3
	^aOfO at: 3</body>

<body package="xGeo" selector="bryantOf1">bryantOf1
	^aAOf bryantAngles at: 1</body>

<body package="xGeo" selector="bryantOf2">bryantOf2
	^aAOf bryantAngles at: 2</body>

<body package="xGeo" selector="bryantOf3">bryantOf3
	^aAOf bryantAngles at: 3</body>

<body package="xGeo" selector="dataTypes">dataTypes
	| answer |
	answer := OrderedCollection new.
	answer add: #time.
	answer add: #rOfO1.
	answer add: #rOfO2.
	answer add: #rOfO3.
	answer add: #rOf.
	answer add: #vOfO1.
	answer add: #vOfO2.
	answer add: #vOfO3.
	answer add: #vOf.
	answer add: #vOfRadial.
	answer add: #aOfO1.
	answer add: #aOfO2.
	answer add: #aOfO3.
	answer add: #aOf.
	answer add: #bryantOf1.
	answer add: #bryantOf2.
	answer add: #bryantOf3.
	answer add: #omeOfO1.
	answer add: #omeOfO2.
	answer add: #omeOfO3.
	answer add: #omeOf.
	answer add: #alpOfO1.
	answer add: #alpOfO2.
	answer add: #alpOfO3.
	answer add: #alpOf.
	^answer</body>

<body package="xGeo" selector="omeOf">omeOf
	^omeOfO length</body>

<body package="xGeo" selector="omeOfO1">omeOfO1
	^omeOfO at: 1</body>

<body package="xGeo" selector="omeOfO2">omeOfO2
	^omeOfO at: 2</body>

<body package="xGeo" selector="omeOfO3">omeOfO3
	^omeOfO at: 3</body>

<body package="xGeo" selector="rOf">rOf
	^rOfO length</body>

<body package="xGeo" selector="rOfO1">rOfO1
	^rOfO at: 1</body>

<body package="xGeo" selector="rOfO2">rOfO2
	^rOfO at: 2</body>

<body package="xGeo" selector="rOfO3">rOfO3
	^rOfO at: 3</body>

<body package="xGeo" selector="time">time
	^time</body>

<body package="xGeo" selector="time:">time: double 
	time := double</body>

<body package="xGeo" selector="timetime">timetime
	^time @ time</body>

<body package="xGeo" selector="vOf">vOf
	^vOfO length</body>

<body package="xGeo" selector="vOfO1">vOfO1
	^vOfO at: 1</body>

<body package="xGeo" selector="vOfO2">vOfO2
	^vOfO at: 2</body>

<body package="xGeo" selector="vOfO3">vOfO3
	^vOfO at: 3</body>

<body package="xGeo" selector="vOfRadial">vOfRadial
	| ur |
	^rOfO length &gt; 0
		ifTrue: 
			[ur := rOfO copy normalizeSelf.
			vOfO dot: ur]
		ifFalse: [vOfO length]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTimePosVelAccData</class-id> <category>ops on self</category>

<body package="xGeo" selector="zeroSelf">zeroSelf
	super zeroSelf.
	time := 0.0d</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTimePosVelAccDynData</class-id> <category>accessing</category>

<body package="xGeo" selector="aAfp:">aAfp: mat 
	aAfp := mat</body>

<body package="xGeo" selector="aJpp:">aJpp: mat 
	aJpp := mat</body>

<body package="xGeo" selector="angularKineticEnergy">angularKineticEnergy
	| omeOpp |
	omeOpp := aAOf transpose timesFullColumn: omeOfO.
	^(omeOpp dot: (aJpp timesFullColumn: omeOpp))
		/ 2.0d</body>

<body package="xGeo" selector="angularMomentum">angularMomentum
	^self angularMomentump length</body>

<body package="xGeo" selector="angularMomentumO1">angularMomentumO1
	^(aAOf row: 1)
		dot: self angularMomentump</body>

<body package="xGeo" selector="angularMomentumO2">angularMomentumO2
	^(aAOf row: 2)
		dot: self angularMomentump</body>

<body package="xGeo" selector="angularMomentumO3">angularMomentumO3
	^(aAOf row: 3)
		dot: self angularMomentump</body>

<body package="xGeo" selector="angularMomentump">angularMomentump
	| omeOpp |
	omeOpp := aAOf transpose timesFullColumn: omeOfO.
	^aJpp timesFullColumn: omeOpp</body>

<body package="xGeo" selector="dataTypes">dataTypes
	| answer |
	answer := super dataTypes.
	answer add: #linearMomentumO1.
	answer add: #linearMomentumO2.
	answer add: #linearMomentumO3.
	answer add: #linearMomentum.
	answer add: #angularMomentumO1.
	answer add: #angularMomentumO2.
	answer add: #angularMomentumO3.
	answer add: #angularMomentum.
	answer add: #inertialForceO1.
	answer add: #inertialForceO2.
	answer add: #inertialForceO3.
	answer add: #inertialForce.
	answer add: #inertialTorqueO1.
	answer add: #inertialTorqueO2.
	answer add: #inertialTorqueO3.
	answer add: #inertialTorque.
	answer add: #linearKineticEnergy.
	answer add: #angularKineticEnergy.
	answer add: #totalKineticEnergy.
	^answer</body>

<body package="xGeo" selector="inertialForce">inertialForce
	^aOfO length * mass</body>

<body package="xGeo" selector="inertialForceO1">inertialForceO1
	^(aOfO at: 1)
		* mass negated</body>

<body package="xGeo" selector="inertialForceO2">inertialForceO2
	^(aOfO at: 2)
		* mass negated</body>

<body package="xGeo" selector="inertialForceO3">inertialForceO3
	^(aOfO at: 3)
		* mass negated</body>

<body package="xGeo" selector="inertialTorque">inertialTorque
	^self inertialTorquep length</body>

<body package="xGeo" selector="inertialTorqueO1">inertialTorqueO1
	^(aAOf row: 1)
		dot: self inertialTorquep</body>

<body package="xGeo" selector="inertialTorqueO2">inertialTorqueO2
	^(aAOf row: 2)
		dot: self inertialTorquep</body>

<body package="xGeo" selector="inertialTorqueO3">inertialTorqueO3
	^(aAOf row: 3)
		dot: self inertialTorquep</body>

<body package="xGeo" selector="inertialTorquep">inertialTorquep
	| omeOpp alpOpp |
	omeOpp := aAOf transpose timesFullColumn: omeOfO.
	alpOpp := aAOf transpose timesFullColumn: alpOfO.
	^((aJpp timesFullColumn: alpOpp)
		+ (omeOpp cross: (aJpp timesFullColumn: omeOpp))) negated</body>

<body package="xGeo" selector="linearKineticEnergy">linearKineticEnergy
	^vOfO sumOfSquares * mass / 2.0d</body>

<body package="xGeo" selector="linearMomentum">linearMomentum
	^vOfO length * mass</body>

<body package="xGeo" selector="linearMomentumO1">linearMomentumO1
	^(vOfO at: 1)
		* mass</body>

<body package="xGeo" selector="linearMomentumO2">linearMomentumO2
	^(vOfO at: 2)
		* mass</body>

<body package="xGeo" selector="linearMomentumO3">linearMomentumO3
	^(vOfO at: 3)
		* mass</body>

<body package="xGeo" selector="mass:">mass: double 
	mass := double</body>

<body package="xGeo" selector="rfpf:">rfpf: col 
	rfpf := col</body>

<body package="xGeo" selector="totalKineticEnergy">totalKineticEnergy
	^self linearKineticEnergy + self angularKineticEnergy</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueItem class</class-id> <category>instance creation</category>

<body package="xGeo" selector="markerI:markerJ:">markerI: markeri markerJ: markerj 
	^super new markerI: markeri markerJ: markerj</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>accessing</category>

<body package="xGeo" selector="aMarkerI">aMarkerI
	^markerI</body>

<body package="xGeo" selector="aMarkerI:">aMarkerI: markeri 
	markerI := markeri</body>

<body package="xGeo" selector="aMarkerJ">aMarkerJ
	^markerJ</body>

<body package="xGeo" selector="aMarkerJ:">aMarkerJ: markerj 
	markerJ := markerj</body>

<body package="xGeo" selector="connectorList:">connectorList: collection 
	collection add: self</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEOKineIForceIKineJ</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	| kineIs kineJs forceIs index kineIforceIkineJ |
	kineIs := markerI dataSeriesForChart.
	kineJs := markerJ dataSeriesForChart.
	forceIs := self dataSeries.
	^(kineIs isSequenceable and: [kineJs isSequenceable and: [forceIs isSequenceable]])
		ifTrue: 
			[index := 0.
			kineIs
				collect: 
					[:kineI | 
					index := index + 1.
					kineIforceIkineJ := self dataClass new.
					kineIforceIkineJ kineI: (kineIs at: index).
					kineIforceIkineJ forceI: (forceIs at: index).
					kineIforceIkineJ kineJ: (kineJs at: index).
					kineIforceIkineJ]]
		ifFalse: 
			[Dialog warn: 'Simulation data is incomplete. Rerun a simulation.'.
			Array new]</body>

<body package="xGeo" selector="dataTypes">dataTypes
	^self dataClass new dataTypes</body>

<body package="xGeo" selector="functionParser">functionParser
	| parser |
	parser := ForceFunctionParser new.
	parser container: self.
	parser initVariables.
	parser initgeoIJs.
	^parser</body>

<body package="xGeo" selector="markerI:markerJ:">markerI: markeri markerJ: markerj 
	markerI := markeri.
	markerJ := markerj</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>DYN</category>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^true</body>

<body package="xGeo" selector="createMbD">createMbD
	self dataSeries: OrderedCollection new.
	self discontinuities: OrderedCollection new</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| answer |
	answer := GEOForceTorqueData new.
	answer aFIO: (StMFullColumn zero: 3).
	answer aTIO: (StMFullColumn zero: 3).
	^answer</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	| mbdUnits mbdItem answer |
	mbdUnits := self mbdUnits.
	mbdItem := self mbdObject.
	answer := GEOForceTorqueData new.
	answer aFIO: mbdItem aFX * mbdUnits force.
	answer aTIO: mbdItem aTX * mbdUnits torque.
	^answer</body>

<body package="xGeo" selector="dataIntersectLine:tolerance:">dataIntersectLine: geoLine tolerance: tol 
	| forceLine answer |
	forceLine := GEOLine start: markerI refFrame rOfO end: markerJ refFrame rOfO.
	forceLine refFrame: self interface worldFrame.
	answer := forceLine dataIntersectLine: geoLine tolerance: tol.
	forceLine release.
	^answer</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	self mbdObject: nil.
	markerI deleteMbD.
	markerJ deleteMbD</body>

<body package="xGeo" selector="storeInputFromMbD">storeInputFromMbD
	"Do nothing."</body>

<body package="xGeo" selector="storeInputState">storeInputState
	"Do nothing."</body>

<body package="xGeo" selector="updateForFrame1:">updateForFrame1: integer 
	"Do nothing."</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	"Do nothing."</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	"Do nothing."</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	"Do nothing."</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	| data |
	data := self dataFromMbD.
	self dataSeries add: data</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aForceTorque aAssembly |
	aForceTorque := self aCADSMClass new.
	aForceTorque
		name: self name asString;
		aMarkerI: (aCADSMTest at: markerI);
		aMarkerJ: (aCADSMTest at: markerJ).
	aAssembly := aCADSMTest at: container.
	aAssembly addForceTorque: aForceTorque.
	^aForceTorque</body>

<body package="xGeo" selector="isConnectedTo:">isConnectedTo: markerList 
	^(markerList includes: markerI)
		or: [markerList includes: markerJ]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 1
		title: 'MarkerI'
		object: markerI fullName.
	aStream
		storeLevel: level + 1
		title: 'MarkerJ'
		object: markerJ fullName</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentState.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data aFIO].
	aStream storePOVTitle: fullNamePOV , '_FXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_FYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_FZonI'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aTIO].
	aStream storePOVTitle: fullNamePOV , '_TXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_TYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_TZonI'
		series: (series collect: [:data | data at: 3])</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: self fullNamePOV)</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := self dataSeries.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data aFIO].
	aStream storePOVTitle: fullNamePOV , '_FXonI'
		series: (series collect: [:data | (data at: 1) ]).
	aStream storePOVTitle: fullNamePOV , '_FYonI'
		series: (series collect: [:data | (data at: 2) ]).
	aStream storePOVTitle: fullNamePOV , '_FZonI'
		series: (series collect: [:data | (data at: 3) ]).
	series := dataSeries collect: [:data | data aTIO].
	aStream storePOVTitle: fullNamePOV , '_TXonI'
		series: (series collect: [:data | (data at: 1) ]).
	aStream storePOVTitle: fullNamePOV , '_TYonI'
		series: (series collect: [:data | (data at: 2) ]).
	aStream storePOVTitle: fullNamePOV , '_TZonI'
		series: (series collect: [:data | (data at: 3) ])</body>

<body package="xGeo" selector="storeTimeSeriesOn:">storeTimeSeriesOn: aStream 
	| dataSeries series |
	aStream nextPutAll: self nameString; nextPutAll: 'Series'; space; nextPutAll: self fullName; cr.
	dataSeries := self dataSeries.
	series := dataSeries collect: [:data | data aFIO].
	aStream
		storeTitle: 'FXonI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'FYonI'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'FZonI'
		input: 0
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aTIO].
	aStream
		storeTitle: 'TXonI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'TYonI'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'TZonI'
		input: 0
		series: (series collect: [:data | data at: 3])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	aRenderingContext lineWidth: 2.
	aRenderingContext paint: Color black.
	aRenderingContext 
		displayLine: (Array with: markerI rOfO with: markerJ rOfO)</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueItem</class-id> <category>ops</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	"Do nothing."

	</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral class</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^CADSM.Geo.CADSMGeoForceTorqueGeneral</body>

<body package="xGeo" selector="nameString">nameString
	^'GeneralForceTorque'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	markerK := #I.
	aFIeKe := StMFullColumn new: 3.
	aTIeKe := StMFullColumn new: 3</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>accessing</category>

<body package="xGeo" selector="aFIeKe">aFIeKe
	^aFIeKe</body>

<body package="xGeo" selector="aFIeKe:">aFIeKe: col 
	aFIeKe := col</body>

<body package="xGeo" selector="aMarkerK">aMarkerK
	^markerK</body>

<body package="xGeo" selector="aMarkerK:">aMarkerK: markerk 
	markerK := markerk</body>

<body package="xGeo" selector="aTIeKe">aTIeKe
	^aTIeKe</body>

<body package="xGeo" selector="aTIeKe:">aTIeKe: col 
	aTIeKe := col</body>

<body package="xGeo" selector="cut">cut
	container cutForceTorque: self.
	super cut</body>

<body package="xGeo" selector="markerK">markerK
	^markerK</body>

<body package="xGeo" selector="markerK:">markerK: markerk 
	markerK := markerk</body>

<body package="xGeo" selector="uncut">uncut
	container addForceTorque: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aForceTorque block |
	aForceTorque := super driveCADSMTest: aCADSMTest.
	aForceTorque aMarkerK: (aCADSMTest at: markerK).
	block := [:item | item driveCADSMTest: aCADSMTest].
	aFIeKe ifNotNil: [aForceTorque aFIeKe: (aFIeKe collect: block)].
	aTIeKe ifNotNil: [aForceTorque aTIeKe: (aTIeKe collect: block)]</body>

<body package="xGeo" selector="isForce">isForce
	^true</body>

<body package="xGeo" selector="isTorque">isTorque
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>DYN</category>

<body package="xGeo" selector="aFIeKeFunc">aFIeKeFunc
	| aFIeKeFunc aFIeKei aFIeKeiFunc parser stack func |
	aFIeKeFunc := StCAD.StMath.StMFullColumn new: 3.
	1 to: 3
		do: 
			[:i | 
			aFIeKei := aFIeKe at: i.
			aFIeKei notNil
				ifTrue: 
					[aFIeKeiFunc := aFIeKei isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: aFIeKei
												notifying: nil
												ifFail: nil.
									func := stack last.
									func]
								ifFalse: [aFIeKei].
					aFIeKeFunc at: i put: aFIeKeiFunc]].
	^aFIeKeFunc</body>

<body package="xGeo" selector="aTIeKeFunc">aTIeKeFunc
	| aTIeKeFunc aTIeKei aTIeKeiFunc parser stack func |
	aTIeKeFunc := StCAD.StMath.StMFullColumn new: 3.
	1 to: 3
		do: 
			[:i | 
			aTIeKei := aTIeKe at: i.
			aTIeKei notNil
				ifTrue: 
					[aTIeKeiFunc := aTIeKei isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: aTIeKei
												notifying: nil
												ifFail: nil.
									func := stack last.
									func]
								ifFalse: [aTIeKei].
					aTIeKeFunc at: i put: aTIeKeiFunc]].
	^aTIeKeFunc</body>

<body package="xGeo" selector="createMbD">createMbD
	| eFrmI eFrmJ mbdForce efrmK aFIeKeFunc aFIeKei aFIeKeiFunc parser stack func aTIeKeFunc aTIeKei aTIeKeiFunc |
	super createMbD.
	eFrmI := markerI mbdObject.
	eFrmJ := markerJ mbdObject.
	mbdForce := markerK == #O
				ifTrue: [StCAD.StMbD.ForceTorqueGeneral onFrmI: eFrmI andFrmJ: eFrmJ]
				ifFalse: 
					[efrmK := markerK == #J
								ifTrue: [eFrmJ]
								ifFalse: [eFrmI].
					StCAD.StMbD.ForceTorqueGeneral
						onFrmI: eFrmI
						andFrmJ: eFrmJ
						wrtFrmK: efrmK].
	mbdForce name: self fullName.
	aFIeKeFunc := StCAD.StMath.StMFullColumn new: 3.
	1 to: 3
		do: 
			[:i | 
			aFIeKei := aFIeKe at: i.
			aFIeKei notNil
				ifTrue: 
					[aFIeKeiFunc := aFIeKei isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: aFIeKei
												notifying: nil
												ifFail: nil.
									func := stack last.
									func]
								ifFalse: [aFIeKei].
					aFIeKeiFunc := (aFIeKeiFunc / self mbdUnits force) createMbD simplified.
					aFIeKeFunc at: i put: aFIeKeiFunc]].
	mbdForce forceFunctions: aFIeKeFunc.
	aTIeKeFunc := StCAD.StMath.StMFullColumn new: 3.
	1 to: 3
		do: 
			[:i | 
			aTIeKei := aTIeKe at: i.
			aTIeKei notNil
				ifTrue: 
					[aTIeKeiFunc := aTIeKei isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: aTIeKei
												notifying: nil
												ifFail: nil.
									func := stack last.
									func]
								ifFalse: [aTIeKei].
					aTIeKeiFunc := (aTIeKeiFunc / self mbdUnits torque) createMbD simplified.
					aTIeKeFunc at: i put: aTIeKeiFunc]].
	mbdForce torqueFunctions: aTIeKeFunc.
	mbdForce submitToSystem.
	self mbdObject: mbdForce.
	[mbdForce initializeLocally]
		on: self messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == #isKineIJ
				ifTrue: 
					[Dialog warn: 'ForceTorque function cannot use a ''geoIJ'' that also uses marker I of a motion constraint.&lt;n&gt;Just create extra markers and geoIJs.' expandMacros.
					StCAD.StMbD.SimulationStoppingError raiseSignal]
				ifFalse: [ex pass]]</body>

<body package="xGeo" selector="validateFormulas">validateFormulas
	self aFIeKeFunc.
	self aTIeKeFunc</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'FxOnI'
		object: (aFIeKe at: 1).
	aStream
		storeLevel: level + 1
		title: 'FyOnI'
		object: (aFIeKe at: 2).
	aStream
		storeLevel: level + 1
		title: 'FzOnI'
		object: (aFIeKe at: 3).
	aStream
		storeLevel: level + 1
		title: 'TxOnI'
		object: (aTIeKe at: 1).
	aStream
		storeLevel: level + 1
		title: 'TyOnI'
		object: (aTIeKe at: 2).
	aStream
		storeLevel: level + 1
		title: 'TzOnI'
		object: (aTIeKe at: 3).
	aStream
		storeLevel: level + 1
		title: 'MarkerK'
		object: (markerK notNil
				ifTrue: [markerK]
				ifFalse: [#I])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueGeneral</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aForceTorqueCtrl |
	aForceTorqueCtrl := (aCOMCADSM at: container) addForceTorqueGeneral.
	aForceTorqueCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString.
	(aFIeKe at: 1) 
		ifNotNil: [:aFIeKe1 | aForceTorqueCtrl aFIeKe1: aFIeKe1 funcText asString].
	(aFIeKe at: 2) 
		ifNotNil: [:aFIeKe2 | aForceTorqueCtrl aFIeKe2: aFIeKe2 funcText asString].
	(aFIeKe at: 3) 
		ifNotNil: [:aFIeKe3 | aForceTorqueCtrl aFIeKe3: aFIeKe3 funcText asString].
	(aTIeKe at: 1) 
		ifNotNil: [:aTIeKe1 | aForceTorqueCtrl aTIeKe1: aTIeKe1 funcText asString].
	(aTIeKe at: 2) 
		ifNotNil: [:aTIeKe2 | aForceTorqueCtrl aTIeKe2: aTIeKe2 funcText asString].
	(aTIeKe at: 3) 
		ifNotNil: [:aTIeKe3 | aForceTorqueCtrl aTIeKe3: aTIeKe3 funcText asString]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyFeature</class-id> <category>ops</category>

<body package="xGeo" selector="becomeDormantFeature">becomeDormantFeature
	| newSelf |
	newSelf := GEODormantFeature new.
	self become: newSelf.
	self feature: newSelf</body>

<body package="xGeo" selector="buildIn:">buildIn: solidModel 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyFeature</class-id> <category>testing</category>

<body package="xGeo" selector="hasSketch">hasSketch
	^false</body>

<body package="xGeo" selector="isDone">isDone
	^container isDone</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFeatureDecorator</class-id> <category>accessing</category>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer children add: feature asTreeNode.
	^answer</body>

<body package="xGeo" selector="feature">feature
	^feature</body>

<body package="xGeo" selector="feature:">feature: aFeature 
	aFeature container: self.
	feature := aFeature</body>

<body package="xGeo" selector="refFrame">refFrame
	^feature refFrame</body>

<body package="xGeo" selector="sketchList:">sketchList: collection 
	feature sketchList: collection</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureDecorator</class-id> <category>testing</category>

<body package="xGeo" selector="hasSketch">hasSketch
	^feature hasSketch</body>

<body package="xGeo" selector="sketch">sketch
	^feature sketch</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureDecorator</class-id> <category>become</category>

<body package="xGeo" selector="becomeFeature">becomeFeature
	| newSelf |
	newSelf := self feature.
	newSelf container: container.
	self become: newSelf</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureDecorator</class-id> <category>copying</category>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	feature preSave</body>

<body package="xGeo" selector="release">release
	feature release.
	super release</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEODormantFeature</class-id> <category>accessing</category>

<body package="xGeo" selector="becomeActive">becomeActive
	| newSelf |
	newSelf := self feature.
	self become: newSelf</body>

<body package="xGeo" selector="feature">feature
	^feature</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFeature</class-id> <category>become</category>

<body package="xGeo" selector="becomeFeature">becomeFeature
	^self</body>

<body package="xGeo" selector="becomeNotDoneFeature">becomeNotDoneFeature
	| newSelf |
	newSelf := GEONotDoneFeature new.
	self become: newSelf.
	self feature: newSelf</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeature</class-id> <category>accessing</category>

<body package="xGeo" selector="isCut:">isCut: boolean 
	isCut := boolean</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSketchedFeature</class-id> <category>initialize-release</category>

<body package="xGeo" selector="release">release
	sketch release.
	super release</body>

<body package="xGeo" selector="removeGEO:">removeGEO: aGEO 
	sketch removeGEO: aGEO</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketchedFeature</class-id> <category>accessing</category>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer children add: sketch asTreeNode.
	^answer</body>

<body package="xGeo" selector="refFrame">refFrame
	^sketch refFrame</body>

<body package="xGeo" selector="refFrame:">refFrame: aFrame 
	sketch refFrame: aFrame</body>

<body package="xGeo" selector="sketch">sketch
	^sketch</body>

<body package="xGeo" selector="sketch:">sketch: aSketch 
	sketch := aSketch.
	sketch container: self</body>

<body package="xGeo" selector="sketchList:">sketchList: collection 
	collection add: sketch</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketchedFeature</class-id> <category>testing</category>

<body package="xGeo" selector="hasSketch">hasSketch
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketchedFeature</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	super postCopy.
	self sketch: sketch copy</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	sketch preSave</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketchedFeature</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	sketch renderOn: aRenderingContext</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAngleIJz class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'angleIJz'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAngleIJz</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDAnglezIecJec</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleIJz</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ bryantIJ3]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTime</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'time'</body>

<body package="xGeo" selector="name">name
	^'time'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTime</class-id> <category>printing</category>

<body package="xGeo" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPutAll: self name</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTime</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdTime geoTime |
	mbdTime := self interface mbdSystem mbdTime.
	x == mbdTime 
		ifFalse: 
			[geoTime := mbdTime * self mbdUnits time.
			self x: mbdTime expression: geoTime simplified]</body>

<body package="xGeo" selector="createPOVRay">createPOVRay
	"Do nothing."</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	x := nil.
	expression := nil</body>
</methods>


<methods>
<class-id>StCAD.StGeo.CouplerFunctionParser</class-id> <category>function</category>

<body package="xGeo" selector="doNotRemove">doNotRemove =
	"This dummy method contains characters used in the super classes."
	"Otherwise the typeTable is not correct."

	$, $- $+ $* $/ $^</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOrIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'rIJ'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOrIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ rIJ]</body>

<body package="xGeo" selector="dimension">dimension
	^'length'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOrIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDDistIeqcJeqc</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits length</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSketch class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'Sketch'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>accessing</category>

<body package="xGeo" selector="addGraphic:">addGraphic: aGEOGraphic 
	aGEOGraphic container: self.
	aGEOGraphic refFrame refFrame: refFrame.
	graphics add: aGEOGraphic</body>

<body package="xGeo" selector="addGraphics:">addGraphics: array 
	array do: [:graphic | self addGraphic: graphic]</body>

<body package="xGeo" selector="asPolylines">asPolylines
	^graphics collect: [:graphic | graphic asPolyline]</body>

<body package="xGeo" selector="cutCurve:">cutCurve: aGEOCurve 
	graphics remove: aGEOCurve</body>

<body package="xGeo" selector="cutGraphic:">cutGraphic: aGEOGraphic 
	graphics remove: aGEOGraphic</body>

<body package="xGeo" selector="graphics">graphics
	^graphics</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	| originalGraphics |
	super postCopy.
	originalGraphics := graphics.
	graphics := originalGraphics class new.
	originalGraphics do: [:graphic | self addGraphic: graphic copy]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>testing</category>

<body package="xGeo" selector="isCutable">isCutable
	^false</body>

<body package="xGeo" selector="isSketch">isSketch
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream storeLevel: level + 1 title: 'Graphics'.
	self graphics do: [:item | item storeOn: aStream level: level + 2]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	self interface activeSketch == self 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: [graphics do: [:graphic | graphic renderOn: aRenderingContext]]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	graphics := IdentitySet new</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	graphics do: [:graphic | graphic preSave]</body>

<body package="xGeo" selector="release">release
	graphics do: [:graphic | graphic release].
	super release</body>

<body package="xGeo" selector="removeGEO:">removeGEO: aGEO 
	graphics remove: aGEO</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSketch</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="cGraphic">cGraphic
	^graphics</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aRefFrame magnifySelf: aDouble.
	self cGraphic do: [:aGraphic | aGraphic magnifySelf: aDouble]</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMGeneralSpline</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	| block |
	aStream storeLevel: level title: 'GeneralSpline'.
	aStream
		storeLevel: level + 1
		title: 'Order'
		object: degree.
	aStream storeLevel: level + 1 title: 'DataPoints'.
	block := 
			[:title :array | 
			| collection |
			collection := OrderedCollection new: array size + 1.
			collection add: title.
			collection addAll: array.
			collection storeOn: aStream level: level + 1].
	block value: 'Number' value: (1 to: xs size by: 1).
	block value: 's' value: xs.
	block value: 'x' value: (ys collect: [:yi | yi at: 1]).
	block value: 'y' value: (ys collect: [:yi | yi at: 2]).
	block value: 'z' value: (ys collect: [:yi | yi at: 3])</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJKi class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionTemplate">functionTemplate
	^self functionSymbol , '(geoIJ, I, 1)'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFunctionIJKi class</class-id> <category>instance creation</category>

<body package="xGeo" selector="with:with:with:">with: geoIJ with: markerk with: axis 
	^super new
		geoIJ: geoIJ
		markerK: markerk
		axisK: axis</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="geoIJ:markerK:axisK:">geoIJ: aGeoIJ markerK: markerk axisK: axis 
	geoIJ := aGeoIJ.
	markerK := markerk.
	axisK := axis</body>

<body package="xGeo" selector="markerK:axisK:">markerK: markerk axisK: integer 
	markerK := markerk.
	axisK := integer</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFunctionIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| eFrmI eFrmJ dispIeJe mbdDisp efrmK |
	eFrmI := geoIJ aMarkerI mbdObject.
	eFrmJ := geoIJ aMarkerJ mbdObject.
	dispIeJe := MbDSymbolicFunction new.
	mbdDisp := markerK == #O
				ifTrue: [self mbdClassOComp
						withFrmI: eFrmI
						frmJ: eFrmJ
						axis: axisK]
				ifFalse: 
					[efrmK := markerK == #I
								ifTrue: [eFrmI]
								ifFalse: [eFrmJ].
					self mbdClassKComp
						withFrmI: eFrmI
						frmJ: eFrmJ
						frmK: efrmK
						axisK: axisK].
	dispIeJe x: mbdDisp.
	self x: dispIeJe expression: (dispIeJe times: self mbdUnit)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTorqueIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'torque'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTorqueIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits torque</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOForceIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'force'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOForceIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits force</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvIJKi class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'vIJKi'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOvIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ perform: 'vIJ' , markerK , axisK printString]</body>

<body package="xGeo" selector="dimension">dimension
	^'velocity'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOvIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClassKComp">mbdClassKComp
	^StCAD.StMbD.MbDVelCompIeqcJeqcKeqc</body>

<body package="xGeo" selector="mbdClassOComp">mbdClassOComp
	^StCAD.StMbD.MbDVelCompIeqcJeqcO</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits velocity</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOrIJKi class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'rIJKi'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOrIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ perform: 'rIJ' , markerK , axisK printString]</body>

<body package="xGeo" selector="dimension">dimension
	^'length'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOrIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClassKComp">mbdClassKComp
	^StCAD.StMbD.MbDDispCompIecJecKec</body>

<body package="xGeo" selector="mbdClassOComp">mbdClassOComp
	^StCAD.StMbD.MbDDispCompIecJecO</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits length</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPlane</class-id> <category>accessing</category>

<body package="xGeo" selector="addMarker:">addMarker: geoMarker 
	geoMarker refFrame refFrame: refFrame.
	geoMarker guideFrame: refFrame.
	container addMarker: geoMarker</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPlane</class-id> <category>testing</category>

<body package="xGeo" selector="isPlanar">isPlanar
	^true</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCurve class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getpaint;
		add: #getalpha;
		add: #getlineWidth;
		add: #getstippleFactor;
		add: #getstipplePattern;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCurve</class-id> <category>testing</category>

<body package="xGeo" selector="hasAlpha">hasAlpha
	^self alpha notNil</body>

<body package="xGeo" selector="hasPaint">hasPaint
	^self paint notNil</body>

<body package="xGeo" selector="hasStipple">hasStipple
	^self stipplePattern notNil</body>

<body package="xGeo" selector="isClosed">isClosed
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurve</class-id> <category>accessing</category>

<body package="xGeo" selector="aColor">aColor
	^(self triggerEvent: #getColor) ifNil: 
			[| answer |
			answer := ColorValue black copy.
			self aColor: answer.
			answer]</body>

<body package="xGeo" selector="aColor:">aColor: aColor 
	self removeActionsForEvent: #getColor.
	aColor notNil 
		ifTrue: 
			[self 
				when: #getColor
				ask: aColor
				perform: #yourself]</body>

<body package="xGeo" selector="alpha">alpha
	| answer |
	answer := self triggerEvent: #getalpha.
	answer == nil 
		ifTrue: 
			[answer := 1.0d.
			self alpha: answer].
	^answer</body>

<body package="xGeo" selector="alpha:">alpha: alpha 
	self removeActionsForEvent: #getalpha.
	alpha notNil 
		ifTrue: 
			[self 
				when: #getalpha
				ask: alpha
				perform: #yourself]</body>

<body package="xGeo" selector="asPolyline">asPolyline
	| polyline |
	polyline := GEOPolyline new.
	polyline container: container.
	polyline refFrame: refFrame copy.
	polyline rfpointsf: self rfpointsf.
	^polyline</body>

<body package="xGeo" selector="cut">cut
	container cutCurve: self.
	super cut</body>

<body package="xGeo" selector="lineWidth">lineWidth
	| answer |
	answer := self triggerEvent: #getlineWidth.
	answer == nil 
		ifTrue: 
			[answer := 1.0d.
			self lineWidth: answer].
	^answer</body>

<body package="xGeo" selector="lineWidth:">lineWidth: lineWidth 
	self removeActionsForEvent: #getlineWidth.
	lineWidth notNil 
		ifTrue: 
			[self 
				when: #getlineWidth
				ask: lineWidth
				perform: #yourself]</body>

<body package="xGeo" selector="paint">paint
	| answer |
	answer := self cadObject color.
	answer = Color black ifTrue: [answer := Color cyan copy].
	^answer</body>

<body package="xGeo" selector="paint1">paint1
	| answer |
	answer := self triggerEvent: #getpaint.
	answer == nil 
		ifTrue: 
			[answer := self cadObject color.
			answer = Color black ifTrue: [answer := Color green].
			self paint: answer].
	^answer</body>

<body package="xGeo" selector="paint:">paint: paint 
	self removeActionsForEvent: #getpaint.
	paint notNil 
		ifTrue: 
			[self 
				when: #getpaint
				ask: paint
				perform: #yourself]</body>

<body package="xGeo" selector="rOpointsO">rOpointsO
	^self rfpointsf collect: [:rfpointf | refFrame rOpOfromrfpf: rfpointf]</body>

<body package="xGeo" selector="rPpointsP">rPpointsP
	| partRefFrame |
	partRefFrame := self part refFrame.
	^self rOpointsO collect: [:rOpO | partRefFrame rfpffromrOpO: rOpO]</body>

<body package="xGeo" selector="rSkpointsSk">rSkpointsSk
	^self rfpointsf collect: [:rfpointf | refFrame rFpFfromrfpf: rfpointf]</body>

<body package="xGeo" selector="stipplePattern">stipplePattern
	| answer |
	answer := self triggerEvent: #getstipplePattern.
	^answer</body>

<body package="xGeo" selector="stipplePattern:">stipplePattern: stipplePattern 
	self removeActionsForEvent: #getstipplePattern.
	stipplePattern notNil 
		ifTrue: 
			[self 
				when: #getstipplePattern
				ask: stipplePattern
				perform: #yourself]</body>

<body package="xGeo" selector="theta:">theta: angle 
	| aA cosAngle sinAngle |
	aA := (StMFullMatrix zero: 3 by: 3).
	cosAngle := angle cos.
	sinAngle := angle sin.
	aA at: 1 and: 1 put: cosAngle.
	aA at: 1 and: 2 put: sinAngle negated.
	aA at: 2 and: 1 put: sinAngle.
	aA at: 2 and: 2 put: cosAngle.
	aA at: 3 and: 3 put: 1.0d.
	refFrame aAFf: aA.
	self changed</body>

<body package="xGeo" selector="uncut">uncut
	container addGraphic: self.
	super uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurve</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	self cadObject notNil 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: 
					[self hasPaint ifTrue: [aRenderingContext paint: self paint].
					self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
					aRenderingContext lineWidth: self lineWidth.
					self hasStipple 
						ifTrue: 
							[aRenderingContext lineStippleFactor: self stippleFactor
								pattern: self stipplePattern.
							aRenderingContext enableLineStipple].
					aRenderingContext displayLines: self rfpointsf.
					self hasStipple ifTrue: [aRenderingContext disableLineStipple]]]</body>

<body package="xGeo" selector="renderPolygonOn:">renderPolygonOn: aRenderingContext 
	self cadObject notNil 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: 
					[self hasPaint ifTrue: [aRenderingContext paint: self paint].
					self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
					aRenderingContext lineWidth: self lineWidth.
					self hasStipple 
						ifTrue: 
							[aRenderingContext lineStippleFactor: self stippleFactor
								pattern: self stipplePattern.
							aRenderingContext enableLineStipple].
					aRenderingContext displayPolygon: self rfpointsf.
					self hasStipple ifTrue: [aRenderingContext disableLineStipple]]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurve</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	| aColor |
	aColor := self aColor.
	super postCopy.
	self aColor: aColor copy</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEquationCurve</class-id> <category>accessing</category>

<body package="xGeo" selector="rfpfEqn">rfpfEqn
	^rfpfEqn</body>

<body package="xGeo" selector="rfpfEqn:">rfpfEqn: eqn 
	rfpfEqn := eqn</body>

<body package="xGeo" selector="rfpointsf">rfpointsf
	| nseg ds rfpointsf s |
	nseg := 256.
	ds := 2.0d / nseg.
	rfpointsf := StMArray new: nseg + 1.
	1 to: nseg
		do: 
			[:i | 
			s := -1.0d + (i - 1 * ds).
			rfpointsf at: i put: (rfpfEqn y: s)].
	rfpointsf at: nseg + 1 put: (rfpointsf at: 1).
	^rfpointsf</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOEquationCurve</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="renderOn:withCurveMarker:">renderOn: aRenderingContext withCurveMarker: aCurveMarker 
	aRenderingContext pushTransformation: refFrame aMFf
		while: 
			["aRenderingContext paint: self paint"

			aRenderingContext displayLines: rfpfEqn ys.
			aCurveMarker basicRenderOn: aRenderingContext]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEllipse class</class-id> <category>instance creation</category>

<body package="xGeo" selector="origin:xRadius:yRadius:">origin: origin xRadius: xr yRadius: yr 
	^super new
		origin: origin
		xRadius: xr
		yRadius: yr</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEllipse</class-id> <category>testing</category>

<body package="xGeo" selector="isClosed">isClosed
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOEllipse</class-id> <category>accessing</category>

<body package="xGeo" selector="maxCorner:">maxCorner: rSmaxS 
	| rSoriginS rOriginMaxF rOriginMaxf |
	rSoriginS := refFrame rFfF.
	rOriginMaxF := rSmaxS - rSoriginS.
	rOriginMaxf := refFrame aAFf transposeTimesFullColumn: rOriginMaxF.
	xRadius := rOriginMaxf at: 1.
	yRadius := rOriginMaxf at: 2.
	self changed</body>

<body package="xGeo" selector="origin:">origin: col 
	refFrame rFfF: col.
	self changed</body>

<body package="xGeo" selector="origin:xRadius:yRadius:">origin: col xRadius: xr yRadius: yr 
	refFrame rFfF: col.
	xRadius := xr.
	yRadius := yr.
	self changed</body>

<body package="xGeo" selector="rfpointsf">rfpointsf
	| nseg rfpointsf angle xi yi dangle |
	nseg := 16.
	dangle := 2 * Double pi / nseg.
	rfpointsf := StMArray new: nseg + 1.
	1 to: nseg
		do: 
			[:i | 
			angle := i - 1 * dangle.
			xi := xRadius * angle cos.
			yi := yRadius * angle sin.
			rfpointsf at: i put: (StMFullColumn
					with: xi
					with: yi
					with: 0.0d)].
	rfpointsf at: nseg + 1 put: (rfpointsf at: 1).
	^rfpointsf</body>

<body package="xGeo" selector="xRadius">xRadius
	^xRadius</body>

<body package="xGeo" selector="xRadius:yRadius:">xRadius: xr yRadius: yr 
	xRadius := xr max: 0.0d.
	yRadius := yr max: 0.0d.
	self changed</body>

<body package="xGeo" selector="yRadius">yRadius
	^yRadius</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOEllipse</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'Ellipse'.
	self refFrame store2DOn: aStream level: level + 1.
	aStream
		storeLevel: level + 1
		title: 'xRadius'
		object: xRadius.
	aStream
		storeLevel: level + 1
		title: 'yRadius'
		object: yRadius</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCircle</class-id> <category>accessing</category>

<body package="xGeo" selector="radius:">radius: r 
	xRadius := r abs.
	yRadius := xRadius.
	self changed</body>

<body package="xGeo" selector="xRadius:yRadius:">xRadius: xr yRadius: yr 
	xRadius := xr max: 0.0d.
	yRadius := xRadius.
	self changed</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCircle</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'Circle'.
	self refFrame store2DOn: aStream level: level + 1.
	aStream
		storeLevel: level + 1
		title: 'Radius'
		object: xRadius</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCircle</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aRefFrame magnifySelf: aDouble.
	xRadius := xRadius * aDouble.
	yRadius := yRadius * aDouble</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSolidModel class</class-id> <category>instance creation</category>

<body package="xGeo" selector="for:">for: part 
	^super new part: part</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getDisplayList;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	vertexs := IdentitySet new.
	edges := IdentitySet new.
	faces := IdentitySet new.
	boundingBox := CADSM.Misc.CADSMMiscBoundingBox new</body>

<body package="xGeo" selector="release">release
	self removeDisplayList.
	faces do: [:face | face release].
	super release</body>

<body package="xGeo" selector="removeGEO:">removeGEO: aGEO 
	"Do nothing for now."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>accessing</category>

<body package="xGeo" selector="aAPp">aAPp
	^momentsOfVolume aAPp</body>

<body package="xGeo" selector="aBoundingBox">aBoundingBox
	^boundingBox</body>

<body package="xGeo" selector="addCurveMarker:">addCurveMarker: geoMarker 
	container addCurveMarker: geoMarker</body>

<body package="xGeo" selector="addMarker:">addMarker: geoMarker 
	container addMarker: geoMarker</body>

<body package="xGeo" selector="aDisplayList">aDisplayList
	^self triggerEvent: #getDisplayList</body>

<body package="xGeo" selector="aDisplayList:">aDisplayList: aDisplayList 
	self removeActionsForEvent: #getDisplayList.
	aDisplayList notNil 
		ifTrue: 
			[self 
				when: #getDisplayList
				ask: aDisplayList
				perform: #yourself]</body>

<body package="xGeo" selector="boundingBox">boundingBox
	^boundingBox</body>

<body package="xGeo" selector="cEdge">cEdge
	^edges</body>

<body package="xGeo" selector="center">center
	^boundingBox center</body>

<body package="xGeo" selector="cFace">cFace
	^faces</body>

<body package="xGeo" selector="cMomentOfVolume">cMomentOfVolume
	^momentsOfVolume</body>

<body package="xGeo" selector="cVertex">cVertex
	^vertexs</body>

<body package="xGeo" selector="faces">faces
	^faces</body>

<body package="xGeo" selector="featureOrder">featureOrder
	^container featureOrder</body>

<body package="xGeo" selector="markers">markers
	^container markers</body>

<body package="xGeo" selector="momentsOfVolume">momentsOfVolume
	^momentsOfVolume</body>

<body package="xGeo" selector="momentsOfVolume:">momentsOfVolume: momentsOfVol 
	momentsOfVolume := momentsOfVol</body>

<body package="xGeo" selector="part:">part: part 
	container := part</body>

<body package="xGeo" selector="refFrame">refFrame
	^container refFrame</body>

<body package="xGeo" selector="solidModel">solidModel
	^self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>building</category>

<body package="xGeo" selector="buildExtrudedFeature:">buildExtrudedFeature: geoExtrudedFeature 
	| fsEsVs |
	fsEsVs := geoExtrudedFeature facesEdgesVertexs.
	fsEsVs do: [:fs | fs do: [:f | f container: self]].
	faces addAll: (fsEsVs at: 1).
	edges addAll: (fsEsVs at: 2).
	vertexs addAll: (fsEsVs at: 3)</body>

<body package="xGeo" selector="releaseFacesEdgesVertexs">releaseFacesEdgesVertexs
	self removeDisplayList.
	faces do: [:face | face release].
	edges do: [:edge | edge release].
	vertexs do: [:vertex | vertex release].
	vertexs := IdentitySet new.
	edges := IdentitySet new.
	faces := IdentitySet new.
	boundingBox := CADSM.Misc.CADSMMiscBoundingBox new.
	momentsOfVolume := nil</body>

<body package="xGeo" selector="removeDisplayList">removeDisplayList
	self aDisplayList ifNotNil: 
			[:listID | 
			self interface display aOpenGLContext removeDisplayList: listID.
			self aDisplayList: nil]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>copying</category>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	faces do: [:face | face preSave].
	self removeDisplayList</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>calc</category>

<body package="xGeo" selector="calcBoundingBox">calcBoundingBox
	"Assume solidModel has been built and valid."

	boundingBox := CADSM.Misc.CADSMMiscBoundingBox new.
	vertexs inject: boundingBox
		into: [:bbox :vertex | bbox expandToBound: vertex point]</body>

<body package="xGeo" selector="calcMomentsOfVolume">calcMomentsOfVolume
	momentsOfVolume := GEOInertiaMatrixSolver new momentsOfVolume: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	faces do: [:face | face renderOn: aRenderingContext]</body>

<body package="xGeo" selector="renderOn2:">renderOn2: aRenderingContext 
	| array |
aRenderingContext enableDepthTest.
	array := faces asArray.
"	(array at: 1) renderOn: aRenderingContext."
	(array at: 3) renderOn: aRenderingContext.
	(array at: 2) renderOn: aRenderingContext.
"	(array at: 4) renderOn: aRenderingContext."
"	(array at: 5) renderOn: aRenderingContext."
"	(array at: 6) renderOn: aRenderingContext"</body>

<body package="xGeo" selector="renderOn3:">renderOn3: aOpenGLContext 
	| block |
	block := 
			[| listID |
			listID := aOpenGLContext 
						createDisplayList: [faces do: [:face | face renderOn: aOpenGLContext]]
						displayImmediately: false.
			self aDisplayList: listID.
			aOpenGLContext callDisplayList: listID].
	self aDisplayList ifNil: block
		ifNotNil: 
			[:listID | 
			(aOpenGLContext isDisplayList: listID) 
				ifTrue: [aOpenGLContext callDisplayList: listID]
				ifFalse: block]</body>

<body package="xGeo" selector="renderOn:">renderOn: aOpenGLContext 
	| block |
	block := 
			[| listID |
			listID := aOpenGLContext 
						createDisplayList: [faces do: [:face | face renderOn: aOpenGLContext]]
						displayImmediately: false.
			self aDisplayList: listID.
			aOpenGLContext callDisplayList: listID].
	self aDisplayList ifNil: block
		ifNotNil: 
			[:listID | 
			(aOpenGLContext isDisplayList: listID) 
				ifTrue: [aOpenGLContext callDisplayList: listID]
				ifFalse: block]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>testing</category>

<body package="xGeo" selector="hasCentroid">hasCentroid
	^momentsOfVolume notNil</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSolidModel</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	^self notYetImplemented</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self cVertex do: [:aVertex | aVertex magnifySelf: aDouble].
	self cEdge do: [:aEdge | aEdge magnifySelf: aDouble].
	self cFace do: [:aFace | aFace magnifySelf: aDouble].
	self aBoundingBox magnifySelf: aDouble.
	self cMomentOfVolume 
		ifNotNil: [:cMomentOfVolume | cMomentOfVolume magnifySelf: aDouble]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOProjectionFrame2</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	rOfO := rFfF.
	aAOf := aAFf.
	rOPO := rOfO.
	aAOP := aAOf.
	aAOPT := aAOP transpose</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOProjectionFrame2</class-id> <category>change</category>

<body package="xGeo" selector="changed">changed
	rOPO := nil.
	aAOP := nil.
	aAOPT := nil.
	super changed</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOProjectionFrame2</class-id> <category>testing</category>

<body package="xGeo" selector="isInterface">isInterface
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOProjectionFrame2</class-id> <category>accessing</category>

<body package="xGeo" selector="aAOP">aAOP
	aAOP == nil ifTrue: [self calc].
	^aAOP</body>

<body package="xGeo" selector="aAOPT">aAOPT
	aAOPT == nil ifTrue: [self calc].
	^aAOPT</body>

<body package="xGeo" selector="aParallelCameraWithBounds:">aParallelCameraWithBounds: aRect 
	"
	ProjectionFrame x is to the right. ProjectionFrame y is down.	
	OpenGL x is to the right. OpenGL y is up.
	"

	| aCamera aCameraRefFrame openglAFf rDoriginPx rDcornerPx rPoriginP rPcornerP rCoriginC rCcornerC height aCamerarFfF |
	aCamera := CADSM.Geo.CADSMGeoParallelCamera new.
	aCameraRefFrame := aCamera aRefFrame.
	aCameraRefFrame rFfF: rFfF copy.
	openglAFf := StMFullMatrix rotationMatrixFromxDir: (aAFf column: 1)
				yDir: (aAFf column: 2) negated.
	aCameraRefFrame aAFf: openglAFf.
	rDoriginPx := StMFullColumn 
				with: aRect origin x asDouble
				with: aRect origin y asDouble
				with: 0.0d.
	rDcornerPx := StMFullColumn 
				with: aRect corner x asDouble
				with: aRect corner y asDouble
				with: 0.0d.
	rPoriginP := self rPpPfromrDpPx: rDoriginPx.
	rPcornerP := self rPpPfromrDpPx: rDcornerPx.
	rCoriginC := rPoriginP
				y: rPoriginP y negated;
				yourself.
	rCcornerC := rPcornerP
				y: rPcornerP y negated;
				yourself.
	aCamera left: (rCoriginC x min: rCcornerC x).
	aCamera right: (rCoriginC x max: rCcornerC x).
	aCamera bottom: (rCoriginC y min: rCcornerC y).
	aCamera top: (rCoriginC y max: rCcornerC y).
	height := (rCcornerC y - rCoriginC y) abs.
	aCamera near: 1.0d * height.
	aCamera far: 100.0d * height.
	aCamerarFfF := aCameraRefFrame rFpFfromrfpf: (StMFullColumn 
						with: 0.0d
						with: 0.0d
						with: 10.0d * height).
	aCameraRefFrame rFfF: aCamerarFfF.
	^aCamera</body>

<body package="xGeo" selector="aParallelCameraWithBounds:inPreferredRect:">aParallelCameraWithBounds: aRect inPreferredRect: aDrawingRect 
	"
	ProjectionFrame x is to the right. ProjectionFrame y is down.	
	OpenGL x is to the right. OpenGL y is up.
	"

	| aCamera aCameraRefFrame openglAFf rDoriginPx rDcornerPx rPoriginP rPcornerP rCoriginC rCcornerC height aCamerarFfF |
	aCamera := CADSM.Geo.CADSMGeoParallelCamera new.
	aCameraRefFrame := aCamera aRefFrame.
	aCameraRefFrame rFfF: rFfF copy.
	openglAFf := StMFullMatrix rotationMatrixFromxDir: (aAFf column: 1)
				yDir: (aAFf column: 2) negated.
	aCameraRefFrame aAFf: openglAFf.
	rDoriginPx := StMFullColumn 
				with: aRect origin x asDouble
				with: aRect origin y asDouble
				with: 0.0d.
	rDcornerPx := StMFullColumn 
				with: aRect corner x asDouble
				with: aRect corner y asDouble
				with: 0.0d.
	rPoriginP := self rPpPfromrDpPx: rDoriginPx.
	rPcornerP := self rPpPfromrDpPx: rDcornerPx.
	rCoriginC := rPoriginP
				y: rPoriginP y negated;
				yourself.
	rCcornerC := rPcornerP
				y: rPcornerP y negated;
				yourself.
	aCamera left: (rCoriginC x min: rCcornerC x).
	aCamera right: (rCoriginC x max: rCcornerC x).
	aCamera bottom: (rCoriginC y min: rCcornerC y).
	aCamera top: (rCoriginC y max: rCcornerC y).
	height := aDrawingRect extent y / pixelPerMetre.
	aCamera near: 1.0d * height.
	aCamera far: 100.0d * height.
	aCamerarFfF := aCameraRefFrame rFpFfromrfpf: (StMFullColumn 
						with: 0.0d
						with: 0.0d
						with: 10.0d * height).
	aCameraRefFrame rFfF: aCamerarFfF.
	^aCamera</body>

<body package="xGeo" selector="aPerspectiveCameraWithBounds:">aPerspectiveCameraWithBounds: aRect 
	"
	ProjectionFrame x is to the right. ProjectionFrame y is down.	
	OpenGL x is to the right. OpenGL y is up.
	"

	| aCamera aCameraRefFrame openglAFf rDoriginPx rDcornerPx rPoriginP rPcornerP rCoriginC rCcornerC left right bottom top height ratio distance aCamerarFfF |
	aCamera := CADSM.Geo.CADSMGeoPerspectiveCamera new.
	aCameraRefFrame := aCamera aRefFrame.
	aCameraRefFrame rFfF: rFfF copy.
	openglAFf := StMFullMatrix rotationMatrixFromxDir: (aAFf column: 1)
				yDir: (aAFf column: 2) negated.
	aCameraRefFrame aAFf: openglAFf.
	rDoriginPx := StMFullColumn 
				with: aRect origin x asDouble
				with: aRect origin y asDouble
				with: 0.0d.
	rDcornerPx := StMFullColumn 
				with: aRect corner x asDouble
				with: aRect corner y asDouble
				with: 0.0d.
	rPoriginP := self rPpPfromrDpPx: rDoriginPx.
	rPcornerP := self rPpPfromrDpPx: rDcornerPx.
	rCoriginC := rPoriginP
				y: rPoriginP y negated;
				yourself.
	rCcornerC := rPcornerP
				y: rPcornerP y negated;
				yourself.
	left := rCoriginC x min: rCcornerC x.
	right := rCoriginC x max: rCcornerC x.
	bottom := rCoriginC y min: rCcornerC y.
	top := rCoriginC y max: rCcornerC y.
	height := (rCcornerC y - rCoriginC y) abs.
	ratio := 5.0d.
	distance := ratio * height.
	aCamera height: height.
	aCamera distance: distance.
	aCamerarFfF := aCameraRefFrame rFpFfromrfpf: (StMFullColumn 
						with: (left + right) / 2
						with: (bottom + top) / 2
						with: distance).
	aCameraRefFrame rFfF: aCamerarFfF.
	aCamera calc.
	^aCamera</body>

<body package="xGeo" selector="fixedAtRef">fixedAtRef
	"Fix at world origin."
	"Convert y axis from pointing up to pointing down."

	rFfF := (StMFullColumn zero: 3).
	aAFf := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: 1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: 0.0d).
	self changed</body>

<body package="xGeo" selector="metrePerPixel">metrePerPixel
	^pixelPerMetre reciprocal</body>

<body package="xGeo" selector="pixelPerMetre">pixelPerMetre
	^pixelPerMetre</body>

<body package="xGeo" selector="pixelPerMetre:">pixelPerMetre: scale 
	pixelPerMetre := scale asDouble.
	self changed</body>

<body package="xGeo" selector="positionMemento">positionMemento
	| aMemento |
	aMemento := GFMemento originator: self.
	aMemento addActionSelector: #rFfF:aAFf:pixelPerMetre: arguments: (Array
			with: rFfF copy
			with: aAFf copy
			with: pixelPerMetre).
	^aMemento</body>

<body package="xGeo" selector="rDPPx">rDPPx
	^0 @ 0</body>

<body package="xGeo" selector="rDpPxfromrOpO:">rDpPxfromrOpO: rOpO 
	^self rDpPxfromrPpP: (self rPpPfromrOpO: rOpO)</body>

<body package="xGeo" selector="rDpPxfromrPpP:">rDpPxfromrPpP: rPpP 
	"rDpPx is in 2D integer coordinates."

	^((rPpP at: 1)
		* pixelPerMetre) rounded @ ((rPpP at: 2)
			* pixelPerMetre) rounded</body>

<body package="xGeo" selector="refFrame:">refFrame: aFrame 
	"aFrame should be the WorldFrame."

	refFrame := aFrame</body>

<body package="xGeo" selector="rFfF:aAFf:pixelPerMetre:">rFfF: r aAFf: aA pixelPerMetre: scale 
	rFfF := r.
	aAFf := aA.
	pixelPerMetre := scale asDouble.
	self changed</body>

<body package="xGeo" selector="rFfF:pixelPerMetre:">rFfF: r pixelPerMetre: scale 
	rFfF := r.
	pixelPerMetre := scale asDouble.
	self changed</body>

<body package="xGeo" selector="rOPO">rOPO
	rOPO == nil ifTrue: [self calc].
	^rOPO</body>

<body package="xGeo" selector="rOpOfromrPpP:">rOpOfromrPpP: rPpP 
	^self rOPO + (self aAOP timesFullColumn: rPpP)</body>

<body package="xGeo" selector="rPpPfromrDpPx:">rPpPfromrDpPx: rDpPx 
	^StMFullColumn
		with: rDpPx x / pixelPerMetre
		with: rDpPx y / pixelPerMetre
		with: 0.0d</body>

<body package="xGeo" selector="rPpPfromrOpO:">rPpPfromrOpO: rOpO 
	^self aAOPT timesFullColumn: rOpO - self rOPO</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOExtrudedFeature</class-id> <category>ops</category>

<body package="xGeo" selector="buildIn:">buildIn: solidModel 
	solidModel buildExtrudedFeature: self</body>

<body package="xGeo" selector="facesEdgesVertexs">facesEdgesVertexs
	"
	.											minusZendface 
	.												12 
	me(n+2-i)		1		mv(n+2-i)		2		me(n+2-i-1)		1		mv(n+2-i-1)		2		me(n+2-i-2)	 
	21						1						21							1	 						21 
	sfi-1			12		sei				21		sfi					12		sei+1				21		sfi+1	 
	21						2						21							2	 						21 
	ei-1			2		vi				1		ei					2		vi+1				1		ei+1	 
	.												12 
	.											plusZendface	 
	
	"

	| faces edges vertexs partRefFrame rGpolylineGs zfaceData zfaceFaces zfaceEdges zfaceVertexs mzfaceData mzfaceFaces mzfaceEdges mzfaceVertexs sideFaces sideEdges nvertex block mblock edge points polyline face iminus iplus mi miplus zfaceEdgeiminus sideEdgeiminus sideFaceiminus mzfaceEdgei sideEdgei zfaceEdgei sideFacei mzfaceEdgeiplus sideEdgeiplus |
	faces := OrderedCollection new.
	edges := OrderedCollection new.
	vertexs := OrderedCollection new.
	partRefFrame := self part refFrame.
	rGpolylineGs := sketch asPolylines.
	rGpolylineGs
		do: 
			[:rGpolylineG | 
			zfaceData := self zFaceDataFrom: rGpolylineG sign: 1.
			zfaceFaces := zfaceData at: 1.
			zfaceEdges := zfaceData at: 2.
			zfaceVertexs := zfaceData at: 3.
			mzfaceData := self zFaceDataFrom: rGpolylineG sign: -1.
			mzfaceFaces := mzfaceData at: 1.
			mzfaceEdges := mzfaceData at: 2.
			mzfaceVertexs := mzfaceData at: 3.
			sideFaces := OrderedCollection new.
			sideEdges := OrderedCollection new.
			nvertex := zfaceVertexs size.
			block := [:index | index - 1 \\ nvertex + 1].
			mblock := [:index | block value: nvertex + 2 - index].
			1 to: nvertex
				do: 
					[:i | 
					edge := GEOWingedEdge new.
					edge vertex1: (mzfaceVertexs at: (mblock value: i)).
					edge vertex2: (zfaceVertexs at: i).
					sideEdges add: edge.
					points := StMArray new: 5.
					points at: 1 put: (mzfaceVertexs at: (mblock value: i)) point.
					points at: 2 put: (zfaceVertexs at: i) point.
					points at: 3 put: (zfaceVertexs at: (block value: i - 1)) point.
					points at: 4 put: (mzfaceVertexs at: (mblock value: i - 1)) point.
					points at: 5 put: (points at: 1).
					polyline := GEOPolyline refFrame: partRefFrame rFpointsF: points.
					face := GEOWEFace new.
					face edge: edge.
					face polyline: polyline.
					sideFaces add: face].
			1 to: nvertex
				do: 
					[:i | 
					iminus := block value: i - 1.
					iplus := block value: i + 1.
					mi := mblock value: i.
					miplus := mblock value: i + 1.
					zfaceEdgeiminus := zfaceEdges at: iminus.
					sideEdgeiminus := sideEdges at: iminus.
					sideFaceiminus := sideFaces at: iminus.
					mzfaceEdgei := mzfaceEdges at: mi.
					sideEdgei := sideEdges at: i.
					zfaceEdgei := zfaceEdges at: i.
					sideFacei := sideFaces at: i.
					mzfaceEdgeiplus := mzfaceEdges at: miplus.
					sideEdgeiplus := sideEdges at: iplus.
					mzfaceEdgei edge11: sideEdgeiplus.
					mzfaceEdgei edge21: sideEdgeiminus.
					mzfaceEdgei face21: sideFaceiminus.
					sideEdgei edge11: mzfaceEdgei.
					sideEdgei edge12: mzfaceEdgeiplus.
					sideEdgei edge21: zfaceEdgeiminus.
					sideEdgei edge22: zfaceEdgei.
					sideEdgei face12: sideFaceiminus.
					sideEdgei face21: sideFacei.
					zfaceEdgei edge12: sideEdgei.
					zfaceEdgei edge22: sideEdgeiplus.
					zfaceEdgei face21: sideFacei].
			faces addAll: mzfaceFaces.
			faces addAll: sideFaces.
			faces addAll: zfaceFaces.
			edges addAll: mzfaceEdges.
			edges addAll: sideEdges.
			edges addAll: zfaceEdges.
			vertexs addAll: mzfaceVertexs.
			vertexs addAll: zfaceVertexs].
	faces do: [:aFace | aFace polyline refFrame removeFramesBetweenSelfAnd: partRefFrame].
	^Array
		with: faces
		with: edges
		with: vertexs</body>

<body package="xGeo" selector="zFaceDataFrom:sign:">zFaceDataFrom: graphicPolyline sign: sign 
	"
	graphicPolyline is in the plane of the sketch. 
	graphicPolyline is closed. 
	graphicPolyline is in graphic coordinates. 
	The points follows the right hand rule about the z axis. 
	
	
	v4		2		e3		1		v3	 
	1				11				2 
	e4		11	 zFace		11		e2	 
	2				11				1 
	v1		1		e1		2		v2	 
	
	
	mv2		1		me2		2		mv3	 
	2					11					1 
	me1		11		mzFace	11		me3	 
	1					11					2 
	mv1		2		me4		1		mv4	 
	"

	| faces edges vertexs nvertex vertex vertexi edge iplus zFace iminus block zFacePolyline zGvalueG rPpointsP |
	faces := OrderedCollection new.
	edges := OrderedCollection new.
	vertexs := OrderedCollection new.
	zFacePolyline := graphicPolyline copy.
	zGvalueG := sign positive
				ifTrue: [zEnd]
				ifFalse: [zStart].
	zFacePolyline refFrame translateSelfBy: (StMFullColumn
			with: 0.0d
			with: 0.0d
			with: zGvalueG).
	sign positive ifFalse: [zFacePolyline makeOppositeFacePositive].
	rPpointsP := zFacePolyline rPpointsP.
	nvertex := rPpointsP size - 1.
	block := [:index | index - 1 \\ nvertex + 1].
	1 to: nvertex
		do: 
			[:i | 
			vertex := GEOWEVertex new.
			vertex point: (rPpointsP at: i).
			vertexs add: vertex].
	1 to: nvertex
		do: 
			[:i | 
			vertexi := vertexs at: i.
			edge := GEOWingedEdge new.
			vertexi edge: edge.
			edge vertex1: vertexi.
			iplus := block value: i + 1.
			edge vertex2: (vertexs at: iplus).
			edges add: edge].
	zFace := GEOWEFace new.
	zFace edge: (edges at: 1).
	zFace polyline: zFacePolyline.
	faces add: zFace.
	1 to: nvertex
		do: 
			[:i | 
			edge := edges at: i.
			iminus := block value: i - 1.
			iplus := block value: i + 1.
			edge edge11: (edges at: iminus).
			edge face12: zFace.
			edge edge21: (edges at: iplus)].
	^Array
		with: faces
		with: edges
		with: vertexs</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOExtrudedFeature</class-id> <category>accessing</category>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer stream |
	answer := super asTreeNode.
	stream := String new writeStream.
	stream nextPutAll: 'Extrusion'.
	stream space.
	stream print: zStart.
	stream space.
	stream print: zEnd.
	answer displayString: stream contents.
	^answer</body>

<body package="xGeo" selector="zEnd">zEnd
	^zEnd == nil
		ifTrue: [1.0d]
		ifFalse: [zEnd]</body>

<body package="xGeo" selector="zEnd:">zEnd: double 
	zEnd := double</body>

<body package="xGeo" selector="zStart">zStart
	^zStart == nil
		ifTrue: [0.0d]
		ifFalse: [zStart]</body>

<body package="xGeo" selector="zStart:">zStart: double 
	zStart := double</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOExtrudedFeature</class-id> <category>printing</category>

<body package="xGeo" selector="printOn:">printOn: aStream 
	| title |
	title := self class name.
	aStream nextPutAll: ((title at: 1) isVowel
			ifTrue: ['an ']
			ifFalse: ['a ']).
	aStream print: self class.
	aStream space.
	aStream print: zStart.
	aStream space.
	aStream print: zEnd</body>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'Extrusion'.
	aStream
		storeLevel: level + 1
		title: 'zStart'
		object: zStart.
	aStream
		storeLevel: level + 1
		title: 'zEnd'
		object: zEnd.
	self sketch storeOn: aStream level: level + 1</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	"
	prism uses xz points extruded in y.	
	'freeCAD' uses xy points extruded in z.
	Hence the need for negation and rotation.
	"

	| rGpolylineGs npoints array index block |
	aStream storePOVLevel: level title: 'prism{'.
	rGpolylineGs := sketch asPolylines.
	npoints := rGpolylineGs inject: 0
				into: [:size :poly | size + poly rPpointsP size].
	array := Array 
				with: zStart negated asFloat printForExport
				with: zEnd negated asFloat printForExport
				with: npoints printForExport.
	aStream storePOVLevel: level + 1
		title: ('&lt;1s&gt;, &lt;2s&gt;, &lt;3s&gt;,' expandMacrosWithArguments: array).
	index := 0.
	block := 
			[:rPpointP | 
			aStream nextPut: $&lt;.
			aStream nextPutAll: (rPpointP at: 1) asFloat printForExport.
			aStream nextPutAll: ', '.
			aStream nextPutAll: (rPpointP at: 2) asFloat printForExport.
			aStream nextPut: $&gt;.
			index := index + 1].
	rGpolylineGs do: 
			[:rGpolylineG | 
			rGpolylineG rPpointsP do: 
					[:rPpointP | 
					block value: rPpointP.
					index &lt; npoints ifTrue: [aStream nextPutAll: ', '] ifFalse: [aStream cr]]].
	aStream storePOVLevel: level + 1 title: 'texture {pigment { color Blue }}'.
	aStream storePOVLevel: level + 1 title: 'rotate &lt;-90, 0, 0&gt;'.
	aStream storePOVLevel: level title: '}'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOExtrudedFeature</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="aSketch">aSketch
	^sketch</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	zStart := zStart * aDouble.
	zEnd := zEnd * aDouble.
	self aSketch magnifySelf: aDouble</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTreeNode</class-id> <category>accessing</category>

<body package="xGeo" selector="children">children
	^children isNil
		ifTrue: [children := Array new]
		ifFalse: [children]</body>

<body package="xGeo" selector="children:">children: aCollection 
	children := aCollection</body>

<body package="xGeo" selector="displayString">displayString
	^displayString</body>

<body package="xGeo" selector="displayString:">displayString: string 
	
	[geoItem name: string.
	displayString := string]
		on: Core.MessageNotUnderstood
		do: 
			[:ex | 
			displayString isNil ifTrue: [displayString := string].
			ex return]</body>

<body package="xGeo" selector="geoItem">geoItem
	^geoItem</body>

<body package="xGeo" selector="geoItem:">geoItem: item 
	geoItem := item</body>

<body package="xGeo" selector="inPlaceEdit:">inPlaceEdit: string 
	self displayString: string</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTreeNode</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTreeNode</class-id> <category>copying</category>

<body package="xGeo" selector="copyFrom:">copyFrom: node 
	| dictA dictB childB childA setA |
	geoItem == node geoItem 
		ifTrue: 
			[children notNil 
				ifTrue: 
					[dictA := Core.IdentityDictionary new: children size.
					children do: [:child | dictA at: child geoItem put: child].
					dictB := Core.IdentityDictionary new: node children size.
					node children do: [:child | dictB at: child geoItem put: child].
					children do: 
							[:child | 
							childB := dictB removeKey: child geoItem.
							childB notNil 
								ifTrue: 
									[childA := dictA removeKey: child geoItem.
									childA copyFrom: childB]].
					setA := nil.
					dictA isEmpty 
						ifFalse: 
							[setA isNil ifTrue: [setA := children asSet].
							dictA do: [:value | setA remove: value]].
					dictB isEmpty 
						ifFalse: 
							[setA isNil ifTrue: [setA := children asSet].
							dictB do: [:value | setA add: value]].
					setA notNil 
						ifTrue: 
							[children := setA asList.
							children sortWith: 
									[:node1 :node2 | 
									node1 displayString ifNil: [true] ifNotNil: [:a | a &lt;= node2 displayString]]]].
			displayString := node displayString]
		ifFalse: 
			[geoItem := node geoItem.
			children := node children.
			displayString := node displayString]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORectangle class</class-id> <category>instance creation</category>

<body package="xGeo" selector="minCorner:maxCorner:">minCorner: min maxCorner: max 
	^self new minCorner: min maxCorner: max</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORectangle</class-id> <category>accessing</category>

<body package="xGeo" selector="maxCorner">maxCorner
	^refFrame rFfF + (refFrame aAFf timesFullColumn: (StMFullColumn
				with: xLength
				with: yLength
				with: 0.0d))</body>

<body package="xGeo" selector="maxCorner:">maxCorner: max 
	self minCorner: self minCorner maxCorner: max</body>

<body package="xGeo" selector="minCorner">minCorner
	^refFrame rFfF</body>

<body package="xGeo" selector="minCorner:">minCorner: min 
	self minCorner: min maxCorner: self maxCorner</body>

<body package="xGeo" selector="minCorner:maxCorner1:">minCorner: min maxCorner1: max 
	| rMinMaxF rMinMaxf |
	refFrame rFfF: min.
	rMinMaxF := max - min.
	rMinMaxf := refFrame aAFf transposeTimesFullColumn: rMinMaxF.
	xLength := rMinMaxf at: 1.
	yLength := rMinMaxf at: 2.
	self changed</body>

<body package="xGeo" selector="minCorner:maxCorner:">minCorner: min maxCorner: max 
	| rMinMaxF rMinMaxf |
	refFrame rFfF: min.
	rMinMaxF := max - min.
	rMinMaxf := refFrame aAFf transposeTimesFullColumn: rMinMaxF.
	rMinMaxf := rMinMaxf max: (StMFullColumn zero: 3).
	xLength := rMinMaxf at: 1.
	yLength := rMinMaxf at: 2.
	self changed</body>

<body package="xGeo" selector="rfpointsf">rfpointsf
	| rfpointsf |
	rfpointsf := StMArray new: 5.
	rfpointsf at: 1 put: (StMFullColumn zero: 3).
	rfpointsf at: 2 put: (StMFullColumn
			with: xLength
			with: 0.0d
			with: 0.0d).
	rfpointsf at: 3 put: (StMFullColumn
			with: xLength
			with: yLength
			with: 0.0d).
	rfpointsf at: 4 put: (StMFullColumn
			with: 0.0d
			with: yLength
			with: 0.0d).
	rfpointsf at: 5 put: (rfpointsf at: 1).
	^rfpointsf</body>

<body package="xGeo" selector="theta:">theta: angle 
	| aA cosAngle sinAngle |
	aA := (StMFullMatrix zero: 3 by: 3).
	cosAngle := angle cos.
	sinAngle := angle sin.
	aA at: 1 and: 1 put: cosAngle.
	aA at: 1 and: 2 put: sinAngle negated.
	aA at: 2 and: 1 put: sinAngle.
	aA at: 2 and: 2 put: cosAngle.
	aA at: 3 and: 3 put: 1.0d.
	refFrame aAFf: aA.
	self changed</body>

<body package="xGeo" selector="xLength">xLength
	^xLength</body>

<body package="xGeo" selector="xLength:">xLength: double 
	xLength := double</body>

<body package="xGeo" selector="yLength">yLength
	^yLength</body>

<body package="xGeo" selector="yLength:">yLength: double 
	yLength := double</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORectangle</class-id> <category>testing</category>

<body package="xGeo" selector="isClosed">isClosed
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORectangle</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'Rectangle'.
	self refFrame store2DOn: aStream level: level + 1.
	aStream
		storeLevel: level + 1
		title: 'xLength'
		object: xLength.
	aStream
		storeLevel: level + 1
		title: 'yLength'
		object: yLength</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORectangle</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aRefFrame magnifySelf: aDouble.
	xLength := xLength * aDouble.
	yLength := yLength * aDouble</body>
</methods>


<methods>
<class-id>StCAD.StGeo.MotionFunctionParser</class-id> <category>function</category>

<body package="xGeo" selector="doNotRemove">doNotRemove =
	"This dummy method contains characters used in the super classes."
	"Otherwise the typeTable is not correct."

	$, $- $+ $* $/ $^</body>

<body package="xGeo" selector="namedFunction">namedFunction =
	intrinsic | invSD</body>
</methods>

<methods>
<class-id>StCAD.StGeo.MotionFunctionParser</class-id> <category>accessing</category>

<body package="xGeo" selector="functions">functions
	^self intrinsicFunctions</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTorqueIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dimension">dimension
	^'torque'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTorqueIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits torque</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyPart class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getRefCurves;
		add: #getRefPoints;
		add: #getRefSurfaces;
		add: #getNMT;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	markers := IdentitySet new</body>

<body package="xGeo" selector="release">release
	markers do: [:marker | marker release].
	super release</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	| originalMarkers |
	super postCopy.
	originalMarkers := markers.
	markers := originalMarkers class new.
	originalMarkers do: [:marker | self addMarker: marker copy]</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	markers do: [:marker | marker preSave]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>DYN</category>

<body package="xGeo" selector="addCurrentStateToDataSeries">addCurrentStateToDataSeries
	| data |
	data := self dataFromCurrentState.
	self dataSeries add: data</body>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^[(self dataSeries at: integer) notNil]
		on: Object subscriptOutOfBoundsSignal do: [:ex | ex return: false]</body>

<body package="xGeo" selector="createMbD">createMbD
	"MbDMarkers are created on demand by joints, forces, etc."

	| mbdUnits part |
	self dataSeries: OrderedCollection new.
	self discontinuities: OrderedCollection new.
	mbdUnits := self mbdUnits.
	part := MbDPart new.
	self mbdObject: part.
	part name: self fullName.
	part m: self mass / mbdUnits mass.
	part aJ: self mJpp / mbdUnits aJ.
	part qX: self rOcmO / mbdUnits length.
	part qE: self qEp.
	part qXdot: self vOcmO / mbdUnits velocity.
	part omeOpO: self omeOpO / mbdUnits omega.
	part qXddot: (StMFullColumn zero: 3).
	part qEddot: (StMFullColumn zero: 4).
	part submitToSystem</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| answer |
	answer := GEOPosVelAccData new.
	answer rOfO: refFrame rOfO.
	answer aAOf: refFrame aAOf.
	answer vOfO: refFrame vOfO.
	answer omeOfO: refFrame omeOfO.
	answer aOfO: refFrame aOfO.
	answer alpOfO: refFrame alpOfO.
	^answer</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	"
	P := part frame. 
	p := principal frame at cm. 
	rOcmO := rOPO + aAOP*rPcmP. 
	aAOp := aAOP*aAPp. 
	vOcmO := vOPO + aAdotOP*rPcmP 
	:= vOPO + (omeOPO cross: aAOP*rPcmP). 
	omeOpO := omeOPO. 
	aOcmO := aOPO + aAddotOP*rPcmP 
	:= aOPO + (alpOPO cross: aAOP*rPcmP) + (omeOPO cross: (omeOPO cross: aAOP*rPcmP)). 
	alpOpO := alpOPO. 
	
	Therefore 
	aAOP := aAOp*aAPpT 
	rOPO := rOcmO - aAOP*rPcmP. 
	omeOPO := omeOpO. 
	vOPO	:= vOcmO - (omeOPO cross: aAOP*rPcmP). 
	alpOPO := alpOpO. 
	aOPO	:= aOcmO - (alpOPO cross: aAOP*rPcmP) - (omeOPO cross: (omeOPO cross: 
	aAOP*rPcmP)). 
	"

	| mbdUnits mbdPart rOcmO aAOp vOcmO omeOPO aOcmO alpOPO rPcmP aAPp aAOP rPcmO rOPO vOPO aOPO answer |
	mbdUnits := self mbdUnits.
	mbdPart := self mbdObject.
	rOcmO := mbdPart qX * mbdUnits length.
	aAOp := mbdPart aA.
	vOcmO := mbdPart qXdot * mbdUnits velocity.
	omeOPO := mbdPart omeOpO * mbdUnits omega.
	aOcmO := mbdPart qXddot * mbdUnits acceleration.
	alpOPO := mbdPart alpOpO * mbdUnits alpha.
	rPcmP := self rPcmP.
	aAPp := self aAPp.
	aAOP := aAOp timesFullMatrix: aAPp transpose.
	rPcmO := aAOP timesFullColumn: rPcmP.
	rOPO := rOcmO - rPcmO.
	vOPO := vOcmO - (omeOPO cross: rPcmO).
	aOPO := aOcmO - (alpOPO cross: rPcmO) 
				- (omeOPO cross: (omeOPO cross: rPcmO)).
	answer := GEOPosVelAccData new.
	answer rOfO: rOPO.
	answer aAOf: aAOP.
	answer vOfO: vOPO.
	answer omeOfO: omeOPO.
	answer aOfO: aOPO.
	answer alpOfO: alpOPO.
	^answer</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	self mbdObject: nil</body>

<body package="xGeo" selector="storeInputFromMbD">storeInputFromMbD
	"Do nothing."</body>

<body package="xGeo" selector="storeInputState">storeInputState
	| data |
	data := self dataFromCurrentState.
	self inputData: data.
	markers do: [:marker | marker storeInputState]</body>

<body package="xGeo" selector="updateForFrame1:">updateForFrame1: integer 
	| data |
	data := self dataSeries at: integer.
	refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
	refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	| data |
	data := self dataSeries at: integer.
	refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
	refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	| dataSeries data |
	dataSeries := self dataSeries.
	(dataSeries notNil and: [dataSeries isEmpty not])
		ifTrue: 
			[data := dataSeries at: 1.
			data notNil
				ifTrue: 
					[refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
					refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO]]</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	| data |
	data := self inputData.
	data notNil 
		ifTrue: 
			[refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
			refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO].
	markers do: [:marker | marker updateFromInputState]</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	| data |
	data := self dataFromMbD.
	self dataSeries add: data.
	refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
	refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>printing</category>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentState.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	markers do: [:item | item storePOVdatCurrentOn: aStream]</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := self dataSeries.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	markers do: [:item | item storePOVTimeSeriesOn: aStream]</body>

<body package="xGeo" selector="storeTimeSeriesOn:">storeTimeSeriesOn: aStream 
	| inputData dataSeries series |
	aStream nextPutAll: self nameString; nextPutAll: 'Series'; space; nextPutAll: self fullName; cr.
	inputData := self inputData.
	dataSeries := self dataSeries.
	series := dataSeries collect: [:data | data rOfO].
	aStream
		storeTitle: 'X'
		input: (inputData rOfO at: 1)
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'Y'
		input: (inputData rOfO at: 2)
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'Z'
		input: (inputData rOfO at: 3)
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aAOf bryantAngles].
	aStream
		storeTitle: 'Bryantx'
		input: (inputData aAOf bryantAngles at: 1)
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'Bryanty'
		input: (inputData aAOf bryantAngles at: 2)
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'Bryantz'
		input: (inputData aAOf bryantAngles at: 3)
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data vOfO].
	aStream
		storeTitle: 'VX'
		input: (inputData vOfO at: 1)
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'VY'
		input: (inputData vOfO at: 2)
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'VZ'
		input: (inputData vOfO at: 3)
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream
		storeTitle: 'OmegaX'
		input: (inputData omeOfO at: 1)
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'OmegaY'
		input: (inputData omeOfO at: 2)
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'OmegaZ'
		input: (inputData omeOfO at: 3)
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aOfO].
	aStream
		storeTitle: 'AX'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'AY'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'AZ'
		input: 0
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream
		storeTitle: 'AlphaX'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'AlphaY'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'AlphaZ'
		input: 0
		series: (series collect: [:data | data at: 3])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>PDMS</category>

<body package="xGeo" selector="mosesFrame">mosesFrame
	^markers detect: [:marker | marker isMemberOf: StCAD.MOSES.Frame]</body>

<body package="xGeo" selector="pdmsFrame">pdmsFrame
	^markers detect: [:marker | marker isMemberOf: StCAD.PDMS.Frame]</body>

<body package="xGeo" selector="povrayFrame">povrayFrame
	^markers detect: [:marker | marker isMemberOf: StCAD.POVRay.Frame]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyPart</class-id> <category>accessing</category>

<body package="xGeo" selector="addCurveMarker1:">addCurveMarker1: curveMarker 
	| curveMarkerRefFrame curveMarkerRefFrameRefFrame newCurveMarkerRefFrameRefFrame |
	curveMarker container: self.
	curveMarkerRefFrame := curveMarker refFrame.
	curveMarkerRefFrameRefFrame := curveMarkerRefFrame refFrame.
	newCurveMarkerRefFrameRefFrame := GEOCartesianFrame2
				refFrame: refFrame
				rFfF: (refFrame rfpffromrOpO: curveMarkerRefFrameRefFrame rOfO)
				aAFf: (refFrame aAOf transpose timesFullMatrix: curveMarkerRefFrameRefFrame aAOf).
	curveMarkerRefFrame release.
	curveMarker refFrame: curveMarkerRefFrame.
	curveMarkerRefFrame refFrame: newCurveMarkerRefFrameRefFrame.
	curveMarker rFfFCurve refFrame: newCurveMarkerRefFrameRefFrame.
	markers add: curveMarker</body>

<body package="xGeo" selector="addCurveMarker:">addCurveMarker: curveMarker 
	| curveMarkerRefFrame curveMarkerRefFrameRefFrame newCurveMarkerRefFrameRefFrame |
	curveMarker container: self.
	curveMarkerRefFrame := curveMarker refFrame.
	curveMarkerRefFrameRefFrame := curveMarkerRefFrame refFrame.
	newCurveMarkerRefFrameRefFrame := curveMarkerRefFrameRefFrame ifNil: 
					[GEOCartesianFrame2 
						refFrame: refFrame
						rFfF: curveMarkerRefFrame rFfF
						aAFf: curveMarkerRefFrame aAFf]
				ifNotNil: 
					[GEOCartesianFrame2 
						refFrame: refFrame
						rFfF: (refFrame rfpffromrOpO: curveMarkerRefFrameRefFrame rOfO)
						aAFf: (refFrame aAOf transpose 
								timesFullMatrix: curveMarkerRefFrameRefFrame aAOf)].
	curveMarkerRefFrame release.
	curveMarker refFrame: curveMarkerRefFrame.
	curveMarkerRefFrame refFrame: newCurveMarkerRefFrameRefFrame.
	curveMarker rFfFCurve refFrame: newCurveMarkerRefFrameRefFrame.
	markers add: curveMarker</body>

<body package="xGeo" selector="addMarker2:">addMarker2: geoMarker 
	| markerFrame newMarkerFrame guideFrame newGuideFrame |
	geoMarker container: self.
	markerFrame := geoMarker refFrame.
	newMarkerFrame := GEOCartesianFrame2
				refFrame: refFrame
				rFfF: (refFrame rfpffromrOpO: markerFrame rOfO)
				aAFf: (refFrame aAOf transpose timesFullMatrix: markerFrame aAOf).
	markerFrame release.
	geoMarker refFrame: newMarkerFrame.
	(guideFrame := geoMarker guideFrame) notNil
		ifTrue: 
			[newGuideFrame := GEOCartesianFrame2
						refFrame: refFrame
						rFfF: (refFrame rfpffromrOpO: guideFrame rOfO)
						aAFf: (refFrame aAOf transpose timesFullMatrix: guideFrame aAOf).
			geoMarker guideFrame: newGuideFrame].
	markers add: geoMarker</body>

<body package="xGeo" selector="addMarker:">addMarker: geoMarker 
	| markerFrame newMarkerFrame guideFrame newGuideFrame |
	geoMarker container: self.
	markerFrame := geoMarker refFrame.
	newMarkerFrame := GEOCartesianFrame2 
				refFrame: refFrame
				rFfF: (refFrame rfpffromrOpO: markerFrame rOfO)
				aAFf: (refFrame aAOf transpose timesFullMatrix: markerFrame aAOf).
	markerFrame release.
	geoMarker refFrame: newMarkerFrame.
	newGuideFrame := (guideFrame := geoMarker guideFrame) ifNil: 
					[GEOCartesianFrame2 
						refFrame: refFrame
						rFfF: (StMFullColumn zero: 3)
						aAFf: (StMFullMatrix identity: 3)]
				ifNotNil: 
					[GEOCartesianFrame2 
						refFrame: refFrame
						rFfF: (refFrame rfpffromrOpO: guideFrame rOfO)
						aAFf: (refFrame aAOf transpose timesFullMatrix: guideFrame aAOf)].
	geoMarker guideFrame: newGuideFrame.
	markers add: geoMarker</body>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	set addAll: markers</body>

<body package="xGeo" selector="addRefCurves:">addRefCurves: array 
	array do: [:refCurve | refCurve markers
			do: 
				[:marker | 
				| curveMarker eqnCurveFrame |
				curveMarker := GEOCurveMarker new.
				curveMarker name: marker name.
				curveMarker rFfFCurve rfpfEqn: refCurve rfCurvef copy.
				curveMarker s: marker s.
				curveMarker container: self.
				eqnCurveFrame := GEOCartesianFrame2
							refFrame: refFrame
							rFfF: refCurve refFrame rFfF
							aAFf: refCurve refFrame aAFf.
				curveMarker rFfFCurve refFrame: eqnCurveFrame.
				curveMarker refFrame refFrame: eqnCurveFrame.
				markers add: curveMarker]]</body>

<body package="xGeo" selector="addRefPoints:">addRefPoints: array 
	array do: [:refPoint | refPoint markers
			do: 
				[:marker | 
				| geoMarker newGuideFrame newMarkerFrame |
				geoMarker := GEOMarker new.
				geoMarker name: marker name.
				geoMarker container: self.
				newGuideFrame := GEOCartesianFrame2
							refFrame: refFrame
							rFfF: refPoint refFrame rFfF
							aAFf: refPoint refFrame aAFf.
				geoMarker guideFrame: newGuideFrame.
				newMarkerFrame := GEOCartesianFrame2
							refFrame: refFrame
							rFfF: (newGuideFrame rFfF plusFullColumn: (newGuideFrame aAFf timesFullColumn: marker refFrame rFfF))
							aAFf: (newGuideFrame aAFf timesFullMatrix: marker refFrame aAFf).
				geoMarker refFrame: newMarkerFrame.
				markers add: geoMarker]]</body>

<body package="xGeo" selector="addRefSurfaces:">addRefSurfaces: array 
	"Do nothing for now."</body>

<body package="xGeo" selector="aDXFBLOCK">aDXFBLOCK
	^self triggerEvent: #getDXFBLOCK</body>

<body package="xGeo" selector="aDXFBLOCK:">aDXFBLOCK: aDXFBLOCK 
	"aSub maybe already in a tree. Make sure aSub is released by its aSup."

	aDXFBLOCK removeSup.
	super addRefFrame: aDXFBLOCK aRefFrame.
	self removeActionsForEvent: #getDXFBLOCK.
	aDXFBLOCK ifNotNil: 
			[self 
				when: #getDXFBLOCK
				ask: aDXFBLOCK
				perform: #yourself].
	aDXFBLOCK aSup: self.
	self calcBoundingBox.
	^aDXFBLOCK</body>

<body package="xGeo" selector="aJpp">aJpp
	^StMDiagonalMatrix
		with: 0.0d
		with: 0.0d
		with: 0.0d</body>

<body package="xGeo" selector="aMassMarker:">aMassMarker: aMassMarker 
	| guideFrame |
	self removeActionsForEvent: #getMassMarker.
	aMassMarker ifNotNil: 
			[aMassMarker container: self.
			aMassMarker refFrame refFrame: self refFrame.
			guideFrame := GEOCartesianFrame2 
						refFrame: refFrame
						rFfF: (StMFullColumn zero: 3)
						aAFf: (StMFullMatrix identity: 3).
			aMassMarker guideFrame: guideFrame.
			self 
				when: #getMassMarker
				ask: aMassMarker
				perform: #yourself]</body>

<body package="xGeo" selector="aNMT">aNMT
	^self triggerEvent: #getNMT</body>

<body package="xGeo" selector="aNMT:">aNMT: aNMT 
	"aSub maybe already in a tree. Make sure aSub is released by its aSup."

	aNMT removeSup.
	super addRefFrame: aNMT aRefFrame.
	self removeActionsForEvent: #getNMT.
	aNMT ifNotNil: 
			[self 
				when: #getNMT
				ask: aNMT
				perform: #yourself].
	aNMT aSup: self.
	self calcBoundingBox.
	^aNMT</body>

<body package="xGeo" selector="anyPart">anyPart
	^self</body>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer children add: (self treeNodesBlock value: markers value: 'Markers').
	^answer</body>

<body package="xGeo" selector="asTreeNode1">asTreeNode1
	| answer children child list |
	answer := StCAD.StGeo.GEOTreeNode new.
	answer geoItem: self.
	children := OrderedCollection new.
	child := StCAD.StGeo.GEOTreeNode new.
	child geoItem: markers.
	list := Core.List new: markers size.
	markers do: [:marker | list add: marker asTreeNode].
	list sortWith: [:node1 :node2 | node1 geoItem name &lt;= node2 geoItem name].
	child children: list.
	child displayString: 'Markers'.
	children add: child.
	answer children: children.
	answer displayString: self name.
	^answer</body>

<body package="xGeo" selector="cMarker">cMarker
	^markers</body>

<body package="xGeo" selector="cutMarker:">cutMarker: geoMarker 
	markers remove: geoMarker</body>

<body package="xGeo" selector="findMarkerNamed:">findMarkerNamed: nameComponents 
	^self name = (nameComponents at: 1)
		ifTrue: [markers detect: [:marker | marker name = (nameComponents at: 2)]
				ifNone: nil]
		ifFalse: [nil]</body>

<body package="xGeo" selector="generateUniqueMarkerName">generateUniqueMarkerName
	| aString aItemList nameList count newName |
	aString := 'Marker'.
	aItemList := self markerList.
	nameList := aItemList collect: 
					[:aItem | 
					(aItem name isKindOf: String) ifTrue: [aItem name asSymbol] ifFalse: [#'']].
	count := 0.
	
	[count := count + 1.
	newName := aString , count printString.
	nameList includes: newName asSymbol] 
			whileTrue.
	^newName</body>

<body package="xGeo" selector="getRefPoints">getRefPoints
	| answer |
	answer := self triggerEvent: #getRefPoints.
	answer == nil
		ifTrue: 
			[answer := IdentitySet new.
			self refPoints: answer].
	^answer</body>

<body package="xGeo" selector="inPlaneFrame">inPlaneFrame
	^self interface projectionFrame</body>

<body package="xGeo" selector="markerList">markerList
	^markers asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="markerList:">markerList: collection 
	collection addAll: markers</body>

<body package="xGeo" selector="markers">markers
	^markers</body>

<body package="xGeo" selector="mass">mass
	^0.0d</body>

<body package="xGeo" selector="mJpp">mJpp
	^StMDiagonalMatrix
		with: 0.0d
		with: 0.0d
		with: 0.0d</body>

<body package="xGeo" selector="omeOpO">omeOpO
	^StMFullColumn zero: 3</body>

<body package="xGeo" selector="qEp">qEp
	^refFrame aAOf mbdEulerParameters</body>

<body package="xGeo" selector="refCurves">refCurves
	^self markerList select: [:marker | marker isMemberOf: GEOCurveMarker]</body>

<body package="xGeo" selector="refPoints">refPoints
	^self markerList select: [:marker | (marker isMemberOf: GEOCurveMarker) not]</body>

<body package="xGeo" selector="refPoints:">refPoints: refPoints 
	self removeActionsForEvent: #getRefPoints.
	refPoints notNil ifTrue: [self
			when: #getRefPoints
			ask: refPoints
			perform: #yourself]</body>

<body package="xGeo" selector="refSurfaces">refSurfaces
	^Array new</body>

<body package="xGeo" selector="removeDXFBLOCK:">removeDXFBLOCK: aaDXFBLOCK 
	^self aDXFBLOCK == aaDXFBLOCK 
		ifTrue: 
			[self removeActionsForEvent: #getDXFBLOCK.
			aaDXFBLOCK aSup: nil.
			aaDXFBLOCK]
		ifFalse: [self halt: 'check this']</body>

<body package="xGeo" selector="removeNMT:">removeNMT: aaNMT 
	^self aNMT == aaNMT 
		ifTrue: 
			[self removeActionsForEvent: #getNMT.
			aaNMT aSup: nil.
			aaNMT]
		ifFalse: [self halt: 'check this']</body>

<body package="xGeo" selector="rOcmO">rOcmO
	^refFrame rOpOfromrfpf: self rPcmP</body>

<body package="xGeo" selector="uncutMarker:">uncutMarker: geoMarker 
	markers add: geoMarker</body>

<body package="xGeo" selector="vOcmO">vOcmO
	^StMFullColumn zero: 3</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPartLike class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #preBuildSolidModel;
		add: #postBuildSolidModel;
		add: #getMassMarker;
		add: #getColor;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPartLike</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	featureOrder := GEOFeatureOrder for: self.
	solidModel := GEOSolidModel for: self</body>

<body package="xGeo" selector="release">release
	| block |
	block := [:item | item release].
	self featureOrder ifNotNil: block.
	self solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block.
	super release</body>

<body package="xGeo" selector="removeGEO:">removeGEO: aGEO 
	featureOrder removeGEO: aGEO.
	solidModel removeGEO: aGEO</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPartLike</class-id> <category>accessing</category>

<body package="xGeo" selector="aAPp">aAPp
	^self massMarker aAPp</body>

<body package="xGeo" selector="aAPpv">aAPpv
	^solidModel momentsOfVolume aAPp</body>

<body package="xGeo" selector="aBoundingBox">aBoundingBox
	| aBoundingBox block |
	aBoundingBox := CADSM.Misc.CADSMMiscBoundingBox new.
	block := [:item | aBoundingBox expandToBound: item aBoundingBox].
	self solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block.
	^aBoundingBox</body>

<body package="xGeo" selector="addFeature:">addFeature: aFeature 
	featureOrder add: aFeature</body>

<body package="xGeo" selector="addFeatureOrder:">addFeatureOrder: array 
	array do: [:feature | self addFeature: feature]</body>

<body package="xGeo" selector="boundingBox">boundingBox
	^solidModel boundingBox</body>

<body package="xGeo" selector="center">center
	| sumDiagonal sumMoment block rPcenterP |
	sumDiagonal := 0.0d.
	sumMoment := StMFullColumn zero: 3.
	block := 
			[:object | 
			| aBBox diagonal |
			aBBox := object aBoundingBox.
			aBBox isDefined 
				ifTrue: 
					[diagonal := aBBox extent length.
					sumDiagonal := sumDiagonal + diagonal.
					sumMoment equalSelfPlus: aBBox center times: diagonal]].
	solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block.
	rPcenterP := sumDiagonal isZero 
				ifTrue: [sumMoment]
				ifFalse: [sumMoment times: sumDiagonal reciprocal].
	^rPcenterP</body>

<body package="xGeo" selector="featureOrder">featureOrder
	^featureOrder</body>

<body package="xGeo" selector="findMarkerNamed:">findMarkerNamed: nameComponents 
	| answer massMarker |
	answer := super findMarkerNamed: nameComponents.
	(answer isNil and: [(massMarker := self massMarker) notNil and: [massMarker name = (nameComponents at: 2)]])
		ifTrue: [answer := massMarker].
	^answer</body>

<body package="xGeo" selector="mass">mass
	^self massMarker mass</body>

<body package="xGeo" selector="mJpp">mJpp
	^self massMarker mJpp</body>

<body package="xGeo" selector="omeOpO">omeOpO
	| omeOpO |
	omeOpO := refFrame omeOfO.
	^omeOpO notNil
		ifTrue: [omeOpO]
		ifFalse: [(StMFullColumn zero: 3)]</body>

<body package="xGeo" selector="qEp">qEp
	^self massMarker qEp</body>

<body package="xGeo" selector="rOcenterO">rOcenterO
	| sumDiagonal sumMoment block rPcenterP |
	sumDiagonal := 0.0d.
	sumMoment := StMFullColumn zero: 3.
	block := 
			[:object | 
			| aBBox diagonal |
			aBBox := object aBoundingBox.
			aBBox isDefined 
				ifTrue: 
					[diagonal := aBBox extent length.
					sumDiagonal := sumDiagonal + diagonal.
					sumMoment equalSelfPlus: aBBox center times: diagonal]].
	self solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block.
	rPcenterP := sumDiagonal &gt; 0 
				ifTrue: [sumMoment times: sumDiagonal reciprocal]
				ifFalse: [0 yd: 0 zd: 0].
	^refFrame rOpOfromrfpf: rPcenterP</body>

<body package="xGeo" selector="rOcmO">rOcmO
	^self massMarker rOcmO</body>

<body package="xGeo" selector="rPcmP">rPcmP
	^self massMarker rPcmP</body>

<body package="xGeo" selector="rPcP">rPcP
	^solidModel momentsOfVolume rPcP</body>

<body package="xGeo" selector="sketchList">sketchList
	^featureOrder sketchList</body>

<body package="xGeo" selector="sketchList:">sketchList: collection 
	featureOrder sketchList: collection</body>

<body package="xGeo" selector="solidModel">solidModel
	^solidModel</body>

<body package="xGeo" selector="solidModel:">solidModel: solid 
	solid container: self.
	solidModel := solid</body>

<body package="xGeo" selector="vJpp">vJpp
	^solidModel momentsOfVolume vJpp</body>

<body package="xGeo" selector="vOcmO">vOcmO
	| vOPO omeOPO rPcmO |
	vOPO := refFrame vOfO.
	omeOPO := refFrame omeOfO.
	vOPO isNil ifTrue: [vOPO := (StMFullColumn zero: 3)].
	omeOPO isNil ifTrue: [omeOPO := (StMFullColumn zero: 3)].
	rPcmO := self massMarker rOcmO - refFrame rOfO.
	^vOPO + (omeOPO cross: rPcmO)</body>

<body package="xGeo" selector="volume">volume
	^solidModel momentsOfVolume volume</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPartLike</class-id> <category>testing</category>

<body package="xGeo" selector="hasVolume">hasVolume
	^solidModel notNil and: [solidModel momentsOfVolume notNil and: [solidModel momentsOfVolume volume notNil]]</body>

<body package="xGeo" selector="isCMtheCentriod">isCMtheCentriod
	| block |
	^solidModel hasCentroid 
		ifTrue: 
			[block := 
					[:num :den | 
					den &gt; StMMachineAccuracy OfDoubleTimesFour 
						ifTrue: [num / den &gt; 1.0d-12 ifTrue: [^false]]
						ifFalse: [num &gt; StMMachineAccuracy OfDoubleTimesFour ifTrue: [^false]]].
			block value: (self mass - (self density * self volume)) abs
				value: self mass.
			block value: (self mJpp - (self density * self vJpp)) sumOfSquares
				value: self mJpp sumOfSquares.
			block value: (self rPcmP - self rPcP) sumOfSquares
				value: self rPcmP sumOfSquares.
			block value: (self aAPp - self aAPpv) sumOfSquares
				value: self aAPp sumOfSquares.
			true]
		ifFalse: [false]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPartLike</class-id> <category>modeling</category>

<body package="xGeo" selector="buildSolidModel">buildSolidModel
	self preBuildSolidModel.
	self privateBuildSolidModel.
	self postBuildSolidModel</body>

<body package="xGeo" selector="postBuildSolidModel">postBuildSolidModel
	self interface createUpdateSelectGOfor: solidModel.
	solidModel removeDisplayList.
	self triggerEvent: #postBuildSolidModel.
	container postBuildSolidModelFrom: self</body>

<body package="xGeo" selector="preBuildSolidModel">preBuildSolidModel
	self triggerEvent: #preBuildSolidModel.
	self clearSolidModel.
	container preBuildSolidModelFrom: self</body>

<body package="xGeo" selector="privateBuildSolidModel">privateBuildSolidModel
	| massMarker |
	solidModel releaseFacesEdgesVertexs.
	featureOrder buildIn: solidModel.
	solidModel calcBoundingBox.
	solidModel calcMomentsOfVolume.
	massMarker := self massMarker.
	massMarker isNil
		ifTrue: 
			[massMarker := GEOMassMarker new.
			massMarker name: 'MassMarker'.
			massMarker container: self.
			self massMarker: massMarker.
			massMarker refFrame
				refFrame: refFrame
				rFfF: self rPcP copy
				aAFf: self aAPpv copy.
			massMarker guideFrame: refFrame.
			self interface createUpdateSelectGOfor: massMarker]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPartLike</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy1">postCopy1
	| originalFeatureOrder |
	super postCopy.
	originalFeatureOrder := featureOrder.
	featureOrder := GEOFeatureOrder for: self.
	originalFeatureOrder do: [:feature | self addFeature: feature copy].
	solidModel := GEOSolidModel for: self.
	self privateBuildSolidModel</body>

<body package="xGeo" selector="preSave">preSave
	| block |
	super preSave.
	block := [:item | item preSave].
	self featureOrder ifNotNil: block.
	self solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block.
	self massMarker ifNotNil: block.
	self removeActionsForEvent: #preBuildSolidModel.
	self removeActionsForEvent: #postBuildSolidModel</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPart class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'Part'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>DYN</category>

<body package="xGeo" selector="clearSolidModel">clearSolidModel
	solidModel releaseFacesEdgesVertexs</body>

<body package="xGeo" selector="createMbD">createMbD
"	solidModel momentsOfVolume isNil ifTrue: [solidModel calcMomentsOfVolume]."
	super createMbD</body>

<body package="xGeo" selector="zeroVelocities">zeroVelocities
	| zero |
	zero := (StCAD.StMath.StMFullColumn zero: 3).
	refFrame quietlyvOfO: zero omeOfO: zero</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	self refFrame storeVelocityOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'FeatureOrder'.
	self featureOrder do: [:feature | feature storeOn: aStream level: level + 2].
	self massMarker storeOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'RefPoints'.
	self refPoints do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'RefCurves'.
	self refCurves do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'RefSurfaces'.
	self refSurfaces do: [:item | item storeOn: aStream level: level + 2]</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	super storePOVdatCurrentOn: aStream.
	self massMarker storePOVdatCurrentOn: aStream</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	| fullNamePOV cColor index |
	fullNamePOV := self fullNamePOV.
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 1 title: 'object {'.
	self featureOrder 
		storePOVOn: aStream
		level: level + 1
		title: '&lt;t&gt;// Features' expandMacros.
	cColor := (OrderedCollection new)
				add: 'rgb &lt;1.0, 0.0, 0.0&gt;';
				add: 'rgb &lt;0.0, 1.0, 0.0&gt;';
				add: 'rgb &lt;0.0, 0.0, 1.0&gt;';
				add: 'rgb &lt;1.0, 1.0, 0.0&gt;';
				add: 'rgb &lt;0.0, 1.0, 1.0&gt;';
				add: 'rgb &lt;1.0, 0.0, 1.0&gt;';
				add: 'rgb &lt;1.0, 1.0, 1.0&gt;';
				yourself.
	index := fullNamePOV inject: 1 into: [:num :char | num + char asInteger].
	index := (index rem: cColor size) + 1.
	aStream storePOVLevel: level + 2
		title: ('texture {pigment { color &lt;1s&gt; }}' 
				expandMacrosWith: (cColor at: index)).
	aStream storePOVLevel: level + 2
		title: ('rotate %&lt;&lt;1s&gt;_RotX[clock],&lt;1s&gt;_RotY[clock],&lt;1s&gt;_RotZ[clock]&gt;' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 2
		title: ('translate %&lt;&lt;1s&gt;_X[clock],&lt;1s&gt;_Y[clock],&lt;1s&gt;_Z[clock]&gt;' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 1 title: '}'.
	self massMarker storePOVOn: aStream level: level + 1.
	self refPoints 
		storePOVOn: aStream
		level: level + 1
		title: '// RefPoints'.
	self refCurves 
		storePOVOn: aStream
		level: level + 1
		title: '// RefCurves'.
	self refSurfaces 
		storePOVOn: aStream
		level: level + 1
		title: '// RefSurfaces'</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	super storePOVTimeSeriesOn: aStream.
	self massMarker storePOVTimeSeriesOn: aStream</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>testing</category>

<body package="xGeo" selector="hasCentroid">hasCentroid
	^solidModel hasCentroid</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>rendering</category>

<body package="xGeo" selector="removeDisplayList">removeDisplayList
	| block |
	block := [:item | item removeDisplayList].
	self solidModel ifNotNil: block.
	self aDXFBLOCK ifNotNil: block.
	self aNMT ifNotNil: block</body>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	aRenderingContext productTransformation: refFrame aMFf
		while: 
			[markers do: [:marker | marker renderOn: aRenderingContext].
			self massMarker renderOn: aRenderingContext.
			featureOrder renderOn: aRenderingContext.
			solidModel renderOn: aRenderingContext.
			self aDXFBLOCK 
				ifNotNil: [:aDXFBLOCK | aDXFBLOCK renderOn: aRenderingContext].
			self aNMT ifNotNil: [:aNMT | aNMT renderOn: aRenderingContext]]</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	aRenderingContext pushTransformation: refFrame aMFf
		while: 
			[| block |
			block := [:a | a renderOn: aRenderingContext].
			markers do: block.
			self massMarker ifNotNil: block.
			self featureOrder ifNotNil: block.
			self solidModel ifNotNil: block.
			self aDXFBLOCK ifNotNil: block.
			self aNMT ifNotNil: block]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>accessing</category>

<body package="xGeo" selector="aColor">aColor
	^(self triggerEvent: #getColor) ifNil: 
			[| answer |
			answer := ColorValue cyan copy.
			self aColor: answer.
			answer]</body>

<body package="xGeo" selector="aColor:">aColor: aColor 
	self removeActionsForEvent: #getColor.
	aColor notNil 
		ifTrue: 
			[self 
				when: #getColor
				ask: aColor
				perform: #yourself]</body>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	super addMarkersIn: set.
	set add: self massMarker</body>

<body package="xGeo" selector="aMassMarker">aMassMarker
	^self triggerEvent: #getMassMarker</body>

<body package="xGeo" selector="assemblyList:">assemblyList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer children addFirst: (self treeNodesBlock value: featureOrder value: 'Features').
	self massMarker notNil ifTrue: [answer children addLast: self massMarker asTreeNode].
	^answer</body>

<body package="xGeo" selector="cFeature">cFeature
	^featureOrder</body>

<body package="xGeo" selector="cut">cut
	container cutPart: self.
	super cut</body>

<body package="xGeo" selector="density">density
	^self massMarker density</body>

<body package="xGeo" selector="density:">density: double 
	^self massMarker density: double</body>

<body package="xGeo" selector="forceList:">forceList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="forceTorqueList:">forceTorqueList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="isPart">isPart
	^true</body>

<body package="xGeo" selector="jointList:">jointList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="kineIJList:">kineIJList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self inputData magnifySelf: aDouble.
	self aRefFrame magnifySelf: aDouble.
	self aMassMarker magnifySelf: aDouble.
	self cMarker do: [:aMarker | aMarker magnifySelf: aDouble].
	self cFeature magnifySelf: aDouble.
	self solidModel magnifySelf: aDouble.
	self aNMT ifNotNil: [:aNMT | aNMT magnifySelf: aDouble]</body>

<body package="xGeo" selector="massMarker">massMarker
	^self triggerEvent: #getMassMarker</body>

<body package="xGeo" selector="massMarker:">massMarker: massMarker 
	self removeActionsForEvent: #getMassMarker.
	massMarker notNil ifTrue: [self
			when: #getMassMarker
			ask: massMarker
			perform: #yourself]</body>

<body package="xGeo" selector="motionList:">motionList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="part">part
	^self</body>

<body package="xGeo" selector="partList:">partList: collection 
	collection add: self</body>

<body package="xGeo" selector="torqueList:">torqueList: collection 
	"Do nothing."</body>

<body package="xGeo" selector="translateBy:">translateBy: shiftXYZ 
	refFrame translateBy: shiftXYZ.
	self dataSeries do: [:aData | aData translateBy: shiftXYZ]</body>

<body package="xGeo" selector="uncut">uncut
	container addAnyPart: self.
	super uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPart</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aPart aAssembly |
	aPart := CADSM.Geo.CADSMGeoPart new.
	aCADSMTest at: self put: aPart.
	aPart
		name: self name asString;
		aRefFrame: (refFrame driveCADSMTest: aCADSMTest).
	aAssembly := aCADSMTest at: container.
	aAssembly addAnyPart: aPart.
	markers do: [:arg | arg driveCADSMTest: aCADSMTest].
	self aMassMarker driveCADSMTest: aCADSMTest.
	solidModel driveCADSMTest: aCADSMTest.
	featureOrder driveCADSMTest: aCADSMTest.
	^aPart</body>

<body package="xGeo" selector="driveCOMCADSM1:">driveCOMCADSM1: aCOMCADSM 
	| aPartCtrl block |
	aPartCtrl := (aCOMCADSM at: container) addPart.
	aCOMCADSM at: self put: aPartCtrl.
	aPartCtrl name: self name asString.
	aPartCtrl
		rFfF: self rFfF;
		aEulerParametersFf: self aEulerParametersFf;
		vOfO: self vOfO;
		omeOfO: self omeOfO.
	self aMassMarker driveCOMCADSM: aCOMCADSM.
	block := [:arg | arg driveCOMCADSM: aCOMCADSM].
	markers do: block</body>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aPartCtrl block |
	aPartCtrl := (aCOMCADSM at: container) addPart.
	aCOMCADSM at: self put: aPartCtrl.
	aPartCtrl
		name: self name asString;
		aMFf: (CADSM.CADSMCoordinateFrame 
					arrayMFfFromrFfF: self rFfF
					aAFf: self aAFf);
		vOfO: self vOfO;
		omeOfO: self omeOfO.
	self aMassMarker driveCOMCADSM: aCOMCADSM.
	block := [:arg | arg driveCOMCADSM: aCOMCADSM].
	markers do: block</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAssembly class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getAnimationData;
		add: #getForcesTorques;
		add: #getGravity;
		add: #getSimulationData;
		add: #getTime;
		add: #getTimesAtDiscontinuities;
		add: #getTimeSeries;
		add: #getcLighting;
		yourself</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'Assembly'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	anyParts := IdentitySet new.
	constraintSets := IdentitySet new.
	self forcesTorques: IdentitySet new</body>

<body package="xGeo" selector="release">release
	"
	Order of release: connectors, markers, anyParts. 
	"

	| forcesTorques |
	constraintSets do: [:constraintSet | constraintSet release].
	forcesTorques := self forcesTorques.
	forcesTorques notNil ifTrue: [forcesTorques do: [:forceTorque | forceTorque release]].
	markers do: [:marker | marker release].
	anyParts do: [:anyPart | anyPart release].
	refFrame release.
	container := nil.
	self triggerEvent: #release.
	self releaseEventTable</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	| originalAnyParts |
	super postCopy.
	originalAnyParts := anyParts.
	anyParts := originalAnyParts class new.
	originalAnyParts do: [:anyPart | self addAnyPart: anyPart copy]</body>

<body package="xGeo" selector="preSave">preSave
	| forcesTorques |
	super preSave.
	anyParts do: [:anyPart | anyPart preSave].
	constraintSets do: [:constraintSet | constraintSet preSave].
	forcesTorques := self forcesTorques.
	forcesTorques notNil ifTrue: [forcesTorques do: [:forceTorque | forceTorque preSave]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>DYN</category>

<body package="xGeo" selector="calcCharacteristicDimensions">calcCharacteristicDimensions
	| unitMass unitLength unitTime unitAngle |
	unitTime := self calcCharacteristicTime.
	unitMass := self calcCharacteristicMass.
	unitLength := self calcCharacteristicLength.
	unitAngle := 1.0d.
"	self halt: 'For debug only'."
	unitTime := 1.0d.
	unitMass := 1.0d.
	unitLength := 1.0d.
	unitAngle := 1.0d.
	self interface mbdUnits: (StMUnits
			time: unitTime
			mass: unitMass
			length: unitLength
			angle: unitAngle)</body>

<body package="xGeo" selector="calcCharacteristicLength">calcCharacteristicLength
	| lengths sumOfSquares unitLength |
	lengths := OrderedCollection new.
	self interface connectorList
		do: 
			[:geoIJ | 
			lengths add: geoIJ aMarkerI rpmp length.
			lengths add: geoIJ aMarkerJ rpmp length].
	sumOfSquares := lengths inject: 0.0d into: [:subtotal :length | subtotal + (length * length)].
	unitLength := (sumOfSquares / (lengths size max: 1)) sqrt.
	unitLength &lt;= 0 ifTrue: [unitLength := 1.0d].
	^unitLength</body>

<body package="xGeo" selector="calcCharacteristicMass">calcCharacteristicMass
	| masses sumOfSquares unitMass |
	masses := self interface partList collect: [:part | part mass].
	sumOfSquares := masses inject: 0.0d into: [:subtotal :mass | subtotal + (mass * mass)].
	unitMass := (sumOfSquares / masses size) sqrt.
	unitMass &lt;= 0 ifTrue: [unitMass := 1.0d].
	^unitMass</body>

<body package="xGeo" selector="calcCharacteristicTime">calcCharacteristicTime
	^self aSimulationData hout abs</body>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	(super canUpdateForFrame: integer)
		ifFalse: [^false].
	anyParts do: [:anyPart | (anyPart canUpdateForFrame: integer)
			ifFalse: [^false]].
	constraintSets do: [:constraintSet | (constraintSet canUpdateForFrame: integer)
			ifFalse: [^false]].
	self forcesTorques do: [:forceTorque | (forceTorque canUpdateForFrame: integer)
			ifFalse: [^false]].
	^true</body>

<body package="xGeo" selector="createMbD">createMbD
	| simulationData mbdSystemSolver mbdUnits block |
	container isInterface 
		ifTrue: 
			[self gravity createMbD.
			self geoTime createMbD.
			self timesAtDiscontinuities: OrderedCollection new.
			simulationData := self aSimulationData.
			self timeSeries: OrderedCollection new.
			mbdSystemSolver := self interface mbdSystem mbdSystemSolver.
			mbdUnits := self mbdUnits.
			mbdSystemSolver errorTolPosKine: simulationData errorTolPosKine abs.
			mbdSystemSolver errorTolAccKine: simulationData errorTolAccKine abs.
			mbdSystemSolver iterMaxPosKine: simulationData iterMaxPosKine abs.
			mbdSystemSolver iterMaxAccKine: simulationData iterMaxAccKine abs.
			mbdSystemSolver tstart: simulationData tstart / mbdUnits time.
			mbdSystemSolver tend: simulationData tend / mbdUnits time.
			mbdSystemSolver hmin: simulationData hmin abs / mbdUnits time.
			mbdSystemSolver hmax: simulationData hmax abs / mbdUnits time.
			mbdSystemSolver hout: simulationData hout abs / mbdUnits time.
			mbdSystemSolver corAbsTol: simulationData corAbsTol abs.
			mbdSystemSolver corRelTol: simulationData corRelTol abs.
			mbdSystemSolver intAbsTol: simulationData intAbsTol abs.
			mbdSystemSolver intRelTol: simulationData intRelTol abs.
			mbdSystemSolver iterMaxDyn: simulationData iterMaxDyn abs.
			mbdSystemSolver orderMax: simulationData orderMax abs.
			mbdSystemSolver 
				translationLimit: simulationData translationLimit abs / mbdUnits length.
			mbdSystemSolver rotationLimit: simulationData rotationLimit abs]
		ifFalse: 
			[self gravity: nil.
			self mbdUnits: nil.
			self aSimulationData: nil.
			self geoTime: nil.
			self timeSeries: nil.
			self timesAtDiscontinuities: nil.
			self forcesTorques: nil].
	self animationData: nil.
	super createMbD.
	block := 
			[:collection | 
			(collection asSortedCollection: [:a :b | a name &lt;= b name]) 
				do: [:item | item createMbD]].
	block value: anyParts.
	block value: constraintSets.
	block value: self forcesTorques</body>

<body package="xGeo" selector="createMbD1">createMbD1
	| simulationData mbdSystemSolver mbdUnits |
	container isInterface
		ifTrue: 
			[self gravity createMbD.
			self geoTime createMbD.
			self timesAtDiscontinuities: OrderedCollection new.
			simulationData := self aSimulationData.
			self timeSeries: OrderedCollection new.
			mbdSystemSolver := self interface mbdSystem mbdSystemSolver.
			mbdUnits := self mbdUnits.
			mbdSystemSolver errorTolPosKine: simulationData errorTolPosKine abs.
			mbdSystemSolver errorTolAccKine: simulationData errorTolAccKine abs.
			mbdSystemSolver iterMaxPosKine: simulationData iterMaxPosKine abs.
			mbdSystemSolver iterMaxAccKine: simulationData iterMaxAccKine abs.
			mbdSystemSolver tstart: simulationData tstart / mbdUnits time.
			mbdSystemSolver tend: simulationData tend / mbdUnits time.
			mbdSystemSolver hmin: simulationData hmin abs / mbdUnits time.
			mbdSystemSolver hmax: simulationData hmax abs / mbdUnits time.
			mbdSystemSolver hout: simulationData hout abs / mbdUnits time.
			mbdSystemSolver corAbsTol: simulationData corAbsTol abs.
			mbdSystemSolver corRelTol: simulationData corRelTol abs.
			mbdSystemSolver intAbsTol: simulationData intAbsTol abs.
			mbdSystemSolver intRelTol: simulationData intRelTol abs.
			mbdSystemSolver iterMaxDyn: simulationData iterMaxDyn abs.
			mbdSystemSolver orderMax: simulationData orderMax abs.
			mbdSystemSolver translationLimit: simulationData translationLimit abs / mbdUnits length.
			mbdSystemSolver rotationLimit: simulationData rotationLimit abs]
		ifFalse: 
			[self gravity: nil.
			self mbdUnits: nil.
			self aSimulationData: nil.
			self geoTime: nil.
			self timeSeries: nil.
			self timesAtDiscontinuities: nil.
			self forcesTorques: nil].
	self animationData: nil.
	super createMbD.
	anyParts do: [:anyPart | anyPart createMbD].
	constraintSets do: [:constraintSet | constraintSet createMbD].
	self forcesTorques do: [:forceTorque | forceTorque createMbD]</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	super deleteMbD.
	self gravity deleteMbD.
	self geoTime deleteMbD.
	anyParts do: [:anyPart | anyPart deleteMbD].
	constraintSets do: [:constraintSet | constraintSet deleteMbD].
	self forcesTorques do: [:forceTorque | forceTorque deleteMbD]</body>

<body package="xGeo" selector="storeInputFromMbD">storeInputFromMbD
	super storeInputFromMbD.
	anyParts do: [:anyPart | anyPart storeInputFromMbD].
	constraintSets do: [:constraintSet | constraintSet storeInputFromMbD].
	self forcesTorques do: [:forceTorque | forceTorque storeInputFromMbD]</body>

<body package="xGeo" selector="storeInputState">storeInputState
	super storeInputState.
	anyParts do: [:anyPart | anyPart storeInputState].
	constraintSets do: [:constraintSet | constraintSet storeInputState].
	self forcesTorques do: [:forceTorque | forceTorque storeInputState]</body>

<body package="xGeo" selector="updateForFrame1:">updateForFrame1: integer 
	super updateForFrame: integer.
	anyParts do: [:anyPart | anyPart updateForFrame: integer].
	constraintSets do: [:constraintSet | constraintSet updateForFrame: integer].
	self forcesTorques do: [:forceTorque | forceTorque updateForFrame: integer]</body>

<body package="xGeo" selector="updateForFrame2:">updateForFrame2: integer 
	super updateForFrame: integer.
	anyParts do: [:anyPart | anyPart updateForFrame: integer].
	constraintSets do: [:constraintSet | constraintSet updateForFrame: integer].
	self forcesTorques do: [:forceTorque | forceTorque updateForFrame: integer]</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	super updateForFrame: integer.
	anyParts do: [:anyPart | anyPart updateForFrame: integer].
	markers do: [:marker | marker updateForFrame: integer].
	constraintSets do: [:constraintSet | constraintSet updateForFrame: integer].
	self forcesTorques do: [:forceTorque | forceTorque updateForFrame: integer]</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	super updateFromInitiallyAssembledState.
	anyParts do: [:anyPart | anyPart updateFromInitiallyAssembledState].
	constraintSets do: [:constraintSet | constraintSet updateFromInitiallyAssembledState].
	self forcesTorques do: [:forceTorque | forceTorque updateFromInitiallyAssembledState]</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	super updateFromInputState.
	anyParts do: [:anyPart | anyPart updateFromInputState].
	constraintSets do: [:constraintSet | constraintSet updateFromInputState].
	self forcesTorques do: [:forceTorque | forceTorque updateFromInputState]</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	super updateFromMbD.
	self timeSeries add: self geoTime value.
	anyParts do: [:anyPart | anyPart updateFromMbD].
	constraintSets do: [:constraintSet | constraintSet updateFromMbD].
	self forcesTorques do: [:forceTorque | forceTorque updateFromMbD]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>calc</category>

<body package="xGeo" selector="calcBoundingBox">calcBoundingBox
	self notYetImplemented</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>rendering</category>

<body package="xGeo" selector="preRenderOn:">preRenderOn: renderingContext 
	self cLighting do: [:aLighting | aLighting shineOn: renderingContext]</body>

<body package="xGeo" selector="removeDisplayList">removeDisplayList
	anyParts do: [:aAnyPart | aAnyPart removeDisplayList]</body>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	self preRenderOn: aRenderingContext.
	aRenderingContext productTransformation: refFrame aMFf
		while: [anyParts do: [:anyPart | anyPart renderOn: aRenderingContext]]</body>

<body package="xGeo" selector="renderOn2:">renderOn2: aRenderingContext 
	self preRenderOn: aRenderingContext.
	aRenderingContext createDisplayList: 
			[aRenderingContext productTransformation: refFrame aMFf
				while: [anyParts do: [:anyPart | anyPart renderOn: aRenderingContext]]]
		displayImmediately: true</body>

<body package="xGeo" selector="renderOn3:">renderOn3: aRenderingContext 
	self preRenderOn: aRenderingContext.
	aRenderingContext productTransformation: refFrame aMFf
		while: 
			[anyParts do: [:anyPart | anyPart renderOn: aRenderingContext].
			markers do: [:marker | marker renderOn: aRenderingContext].
			constraintSets 
				do: [:constraintSet | constraintSet renderOn: aRenderingContext].
			self forcesTorques 
				do: [:forceTorque | forceTorque renderOn: aRenderingContext]]</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	self preRenderOn: aRenderingContext.
	aRenderingContext pushTransformation: refFrame aMFf
		while: 
			[anyParts do: [:anyPart | anyPart renderOn: aRenderingContext].
			"(anyParts detect: [:anyPart | anyPart name = #sn5]) renderOn: aRenderingContext."
			markers do: [:marker | marker renderOn: aRenderingContext].
			constraintSets 
				do: [:constraintSet | constraintSet renderOn: aRenderingContext].
			self forcesTorques 
				do: [:forceTorque | forceTorque renderOn: aRenderingContext]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>ops</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self inputData magnifySelf: aDouble.
	self aRefFrame magnifySelf: aDouble.
	self cMarker do: [:aMarker | aMarker magnifySelf: aDouble].
	self cAnyPart do: [:aAnyPart | aAnyPart magnifySelf: aDouble].
	self cJoint do: [:aJoint | aJoint magnifySelf: aDouble].
	self cMotion do: [:aMotion | aMotion magnifySelf: aDouble].
	self cForceTorque do: [:aForceTorque | aForceTorque magnifySelf: aDouble]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream 
		storeLevel: level + 1
		title: 'Notes'
		object: (self notes ifNil: ['' asText]).
	aStream 
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	self refFrame storeOn: aStream level: level + 1.
	self refFrame storeVelocityOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'RefPoints'.
	self refPoints do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'RefCurves'.
	self refCurves do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'RefSurfaces'.
	self refSurfaces do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'Parts'.
	self partList do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'KinematicIJs'.
	self kineIJList do: [:item | item storeOn: aStream level: level + 2].
	aStream storeLevel: level + 1 title: 'ConstraintSets'.
	aStream storeLevel: level + 2 title: 'Joints'.
	self jointList do: [:item | item storeOn: aStream level: level + 3].
	aStream storeLevel: level + 2 title: 'Motions'.
	self motionList do: [:item | item storeOn: aStream level: level + 3].
	aStream storeLevel: level + 2 title: 'GeneralConstraintSets'.
	self generalConstraintSetList 
		do: [:item | item storeOn: aStream level: level + 3].
	aStream storeLevel: level + 1 title: 'ForceTorques'.
	self forceTorqueList do: [:item | item storeOn: aStream level: level + 2].
	self gravity storeOn: aStream level: level + 1.
	self aSimulationData storeOn: aStream level: level + 1.
	self animationData storeOn: aStream level: level + 1</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| timeSeries dataSeries ndata |
	timeSeries := Array with: 0.
	(timeSeries notNil and: [timeSeries isEmpty not]) 
		ifTrue: 
			[dataSeries := Array with: self dataFromCurrentState.
			ndata := dataSeries size.
			aStream storePOVTitle: 'Number' series: (1 to: ndata by: 1).
			aStream storePOVTitle: 'Time' series: (timeSeries copyFrom: 1 to: ndata).
			super storePOVdatCurrentOn: aStream.
			self partList do: [:item | item storePOVdatCurrentOn: aStream].
			self jointList do: [:item | item storePOVdatCurrentOn: aStream].
			self motionList do: [:item | item storePOVdatCurrentOn: aStream].
			self generalConstraintSetList 
				do: [:item | item storePOVdatCurrentOn: aStream].
			self forceTorqueList do: [:item | item storePOVdatCurrentOn: aStream]]</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: self fullNamePOV).
	self refPoints 
		storePOVOn: aStream
		level: level + 1
		title: '// RefPoints'.
	self refCurves 
		storePOVOn: aStream
		level: level + 1
		title: '// RefCurves'.
	self refSurfaces 
		storePOVOn: aStream
		level: level + 1
		title: '// RefSurfaces'.
	self partList 
		storePOVOn: aStream
		level: level + 1
		title: '// Parts'</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	| timeSeries dataSeries ndata |
	timeSeries := self timeSeries.
	(timeSeries notNil and: [timeSeries isEmpty not]) 
		ifTrue: 
			[dataSeries := self dataSeries.
			ndata := dataSeries size.
			aStream storePOVTitle: 'Number' series: (1 to: ndata by: 1).
			aStream storePOVTitle: 'Time' series: (timeSeries copyFrom: 1 to: ndata).
			super storePOVTimeSeriesOn: aStream.
			self partList do: [:item | item storePOVTimeSeriesOn: aStream].
			self jointList do: [:item | item storePOVTimeSeriesOn: aStream].
			self motionList do: [:item | item storePOVTimeSeriesOn: aStream].
			self generalConstraintSetList 
				do: [:item | item storePOVTimeSeriesOn: aStream].
			self forceTorqueList do: [:item | item storePOVTimeSeriesOn: aStream]]</body>

<body package="xGeo" selector="storeRobotAxesOn:">storeRobotAxesOn: writeStream 
	| nAxisLimit cAxisSeries timeSeries nrec cRobotAxis nRobotAxis dataSeries eulerAngleszyxIJSeries titleBlock recordBlock nExtra |
	nAxisLimit := 6.
	cAxisSeries := (StMArray new: nAxisLimit) writeStream.
	timeSeries := self timeSeries.
	nrec := timeSeries size.
	cRobotAxis := self cRobotAxis.
	nRobotAxis := cRobotAxis size.
	cRobotAxis do: 
			[:aRobotAxis | 
			dataSeries := aRobotAxis dataSeriesForChart.
			eulerAngleszyxIJSeries := dataSeries 
						collect: [:kineIkineJ | kineIkineJ eulerAngleszyxIJ].
			GEOEulerAngles conditionSeries: eulerAngleszyxIJSeries.
			cAxisSeries nextPut: eulerAngleszyxIJSeries].
	cAxisSeries := cAxisSeries contents.
	titleBlock := 
			[:n | 
			writeStream nextPutAll: 'Time'.
			1 to: n
				do: 
					[:i | 
					writeStream
						tab;
						nextPutAll: (cRobotAxis at: i) name]].
	recordBlock := 
			[:n :irec | 
			writeStream nextPutAll: (timeSeries at: irec) printForExport.
			1 to: n
				do: 
					[:i | 
					writeStream
						tab;
						nextPutAll: ((cAxisSeries at: i) at: irec) first printForExport]].
	nRobotAxis &gt; nAxisLimit 
		ifTrue: 
			[titleBlock value: nAxisLimit.
			writeStream cr.
			1 to: nrec
				do: 
					[:i | 
					recordBlock value: nAxisLimit value: i.
					writeStream cr]]
		ifFalse: 
			[nExtra := nAxisLimit - nRobotAxis.
			titleBlock value: nRobotAxis.
			nExtra timesRepeat: 
					[writeStream
						tab;
						nextPutAll: 'dummy'].
			writeStream cr.
			1 to: nrec
				do: 
					[:i | 
					recordBlock value: nRobotAxis value: i.
					nExtra timesRepeat: 
							[writeStream
								tab;
								nextPutAll: 0.0d printForExport].
					writeStream cr]]</body>

<body package="xGeo" selector="storeTimeSeriesOn:">storeTimeSeriesOn: aStream 
	| timeSeries dataSeries ndata |
	timeSeries := self timeSeries.
	(timeSeries notNil and: [timeSeries isEmpty not])
		ifTrue: 
			[aStream nextPutAll: 'TimeSeries'; cr.
			dataSeries := self dataSeries.
			ndata := dataSeries size.
			aStream
				storeTitle: 'Number'
				input: 'Input'
				series: (1 to: ndata by: 1).
			aStream
				storeTitle: 'Time'
				input: 'Input'
				series: (timeSeries copyFrom: 1 to: ndata).
			super storeTimeSeriesOn: aStream.
			self partList do: [:item | item storeTimeSeriesOn: aStream].
			self jointList do: [:item | item storeTimeSeriesOn: aStream].
			self motionList do: [:item | item storeTimeSeriesOn: aStream].
			self generalConstraintSetList do: [:item | item storeTimeSeriesOn: aStream].
			self forceTorqueList do: [:item | item storeTimeSeriesOn: aStream]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>accessing</category>

<body package="xGeo" selector="aAnimationData">aAnimationData
	| dataSeries answer nseries |
	dataSeries := self dataSeries.
	nseries := dataSeries isNil ifTrue: [0] ifFalse: [dataSeries size].
	answer := self triggerEvent: #getAnimationData.
	answer == nil 
		ifTrue: 
			[answer := GEOAnimationData new.
			self aAnimationData: answer].
	answer nframe: nseries.
	^answer</body>

<body package="xGeo" selector="aAnimationData:">aAnimationData: aAnimationData 
	self removeActionsForEvent: #getAnimationData.
	aAnimationData notNil 
		ifTrue: 
			[self 
				when: #getAnimationData
				ask: aAnimationData
				perform: #yourself]</body>

<body package="xGeo" selector="aAPp">aAPp
	^(StMFullMatrix identity: 3)</body>

<body package="xGeo" selector="addAnyPart:">addAnyPart: geoAnyPart 
	geoAnyPart container: self.
	geoAnyPart refFrame refFrame: refFrame.
	anyParts add: geoAnyPart</body>

<body package="xGeo" selector="addcAnyPart:">addcAnyPart: cAnyPart 
	cAnyPart do: [:aAnyPart | self addAnyPart: aAnyPart]</body>

<body package="xGeo" selector="addForce:">addForce: geoForce 
	geoForce container: self.
	self forcesTorques add: geoForce</body>

<body package="xGeo" selector="addForceTorque:">addForceTorque: geoForceTorque 
	geoForceTorque container: self.
	self forcesTorques add: geoForceTorque</body>

<body package="xGeo" selector="addForceTorques:">addForceTorques: array 
	array do: [:joint | self addForceTorque: joint]</body>

<body package="xGeo" selector="addGeneralConstraintSets:">addGeneralConstraintSets: array 
	array do: [:joint | self addGeneralConstraintSet: joint]</body>

<body package="xGeo" selector="addJoint:">addJoint: geoJoint 
	geoJoint container: self.
	constraintSets add: geoJoint</body>

<body package="xGeo" selector="addJoints:">addJoints: array 
	array do: [:joint | self addJoint: joint]</body>

<body package="xGeo" selector="addKineIJ:">addKineIJ: geoKineIJ 
	geoKineIJ container: self.
	constraintSets add: geoKineIJ</body>

<body package="xGeo" selector="addKinematicIJs:">addKinematicIJs: array 
	array do: [:kineIJ | self addKineIJ: kineIJ]</body>

<body package="xGeo" selector="addLighting:">addLighting: aLighting 
	"aSub maybe already in a tree. Make sure aSub is released by its aSup."

	aLighting removeSup.
	super addRefFrame: aLighting aRefFrame.
	self cLighting add: aLighting.
	aLighting aSup: self.
	self calcBoundingBox.
	^aLighting</body>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	super addMarkersIn: set.
	anyParts do: [:anyPart | anyPart addMarkersIn: set]</body>

<body package="xGeo" selector="addMotion:">addMotion: geoMotion 
	geoMotion container: self.
	constraintSets add: geoMotion</body>

<body package="xGeo" selector="addMotions:">addMotions: array 
	array do: [:item | self addMotion: item]</body>

<body package="xGeo" selector="addParts:">addParts: array 
	array do: [:part | self addAnyPart: part]</body>

<body package="xGeo" selector="addTorque:">addTorque: geoTorque 
	geoTorque container: self.
	self forcesTorques add: geoTorque</body>

<body package="xGeo" selector="animationData">animationData
	| dataSeries answer nseries |
	dataSeries := self dataSeries.
	nseries := dataSeries isNil
				ifTrue: [0]
				ifFalse: [dataSeries size].
	answer := self triggerEvent: #getAnimationData.
	answer == nil
		ifTrue: 
			[answer := GEOAnimationData new.
			self animationData: answer].
	answer nframe: nseries.
	^answer</body>

<body package="xGeo" selector="animationData1">animationData1
	| dataSeries answer data |
	dataSeries := self dataSeries.
	(dataSeries isNil or: [dataSeries isEmpty])
		ifTrue: [self error: 'There is no simulation data for animation.'].
	answer := self triggerEvent: #getAnimationData.
	answer := answer == nil
				ifTrue: 
					[data := GEOAnimationData new: dataSeries size.
					self animationData: data.
					data]
				ifFalse: 
					[answer nframe: dataSeries size.
					answer].
	^answer</body>

<body package="xGeo" selector="animationData:">animationData: animationData 
	self removeActionsForEvent: #getAnimationData.
	animationData notNil ifTrue: [self
			when: #getAnimationData
			ask: animationData
			perform: #yourself]</body>

<body package="xGeo" selector="anyParts">anyParts
	^anyParts</body>

<body package="xGeo" selector="aSimulationData">aSimulationData
	| answer |
	answer := self triggerEvent: #getSimulationData.
	answer == nil
		ifTrue: 
			[answer := GEOSimulationData new.
			self aSimulationData: answer].
	^answer</body>

<body package="xGeo" selector="aSimulationData:">aSimulationData: simulationData 
	self removeActionsForEvent: #getSimulationData.
	simulationData notNil ifTrue: [self
			when: #getSimulationData
			ask: simulationData
			perform: #yourself]</body>

<body package="xGeo" selector="assembly">assembly
	^self</body>

<body package="xGeo" selector="assemblyList:">assemblyList: collection 
	collection add: self.
	anyParts do: [:anyPart | anyPart assemblyList: collection]</body>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer children 
		addFirst: (self treeNodesBlock value: anyParts value: 'Parts').
	answer children 
		addFirst: (self treeNodesBlock value: self cLighting value: 'Lighting').
	answer children 
		addLast: (self treeNodesBlock value: constraintSets value: 'JointsMotions').
	answer children addLast: (self treeNodesBlock value: self forcesTorques
				value: 'ForcesTorques').
	answer children addLast: self gravity asTreeNode.
	^answer</body>

<body package="xGeo" selector="asTreeNode1">asTreeNode1
	| answer |
	answer := super asTreeNode.
	answer children addFirst: (self treeNodesBlock value: anyParts value: 'Parts').
	answer children addLast: (self treeNodesBlock value: constraintSets value: 'JointsMotions').
	answer children addLast: (self treeNodesBlock value: self forcesTorques value: 'ForcesTorques').	"
	answer children addLast: self gravity asTreeNode."
	^answer</body>

<body package="xGeo" selector="boundingBox">boundingBox
	| answer |
	answer := super boundingBox.
	anyParts do: [:part | answer merge: part boundingBoxF].
	^answer</body>

<body package="xGeo" selector="cAnyPart">cAnyPart
	^anyParts</body>

<body package="xGeo" selector="cForceTorque">cForceTorque
	^self triggerEvent: #getForcesTorques</body>

<body package="xGeo" selector="cJoint">cJoint
	^(constraintSets select: [:set | set isJoint]) 
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="cLighting">cLighting
	| cLighting |
	cLighting := self triggerEvent: #getcLighting.
	cLighting == nil 
		ifTrue: 
			[cLighting := CADSM.Misc.CADSMMiscOrderedSet new.
			self cLighting: cLighting.
			self 
				addLighting: ((CADSM.Geo.CADSMGeoAmbientLighting color: Color veryDarkGray copy)
						name: 'AmbientLighting';
						yourself).
			self 
				addLighting: ((CADSM.Geo.CADSMGeoParallelLighting color: Color veryDarkGray copy
						direction: #(1 0 0))
						name: 'ParallelLighting1';
						yourself).
			self 
				addLighting: ((CADSM.Geo.CADSMGeoParallelLighting color: Color veryDarkGray copy
						direction: #(0 1 0))
						name: 'ParallelLighting2';
						yourself).
			self addLighting: ((CADSM.Geo.CADSMGeoParallelLighting color: Color darkGray copy
						direction: #(0 0 -1))
						name: 'ParallelLighting3';
						yourself)].
	^cLighting</body>

<body package="xGeo" selector="cLighting:">cLighting: cLighting 
	self removeActionsForEvent: #getcLighting.
	cLighting notNil 
		ifTrue: 
			[self 
				when: #getcLighting
				ask: cLighting
				perform: #yourself]</body>

<body package="xGeo" selector="cMotion">cMotion
	^(constraintSets select: [:set | set isMotion]) 
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="connectorList">connectorList
	| answer |
	answer := OrderedCollection new.
	self jointList do: [:geoIJ | answer add: geoIJ].
	self motionList do: [:geoIJ | answer add: geoIJ].
	self kineIJList do: [:geoIJ | answer add: geoIJ].
	self forceTorqueList do: [:geoIJ | answer add: geoIJ].
	^answer</body>

<body package="xGeo" selector="connectorList:">connectorList: collection 
	anyParts do: [:anyPart | anyPart connectorList: collection].
	constraintSets do: [:constraintSet | constraintSet connectorList: collection].
	self forcesTorques do: [:forceTorque | forceTorque connectorList: collection]</body>

<body package="xGeo" selector="constraintSets">constraintSets
	^constraintSets</body>

<body package="xGeo" selector="cRobotAxis">cRobotAxis
	^(constraintSets select: [:set | set isRobotAxis]) 
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="cut">cut
	container cutAssembly: self.
	super cut</body>

<body package="xGeo" selector="cutForce:">cutForce: geoForce 
	self forcesTorques remove: geoForce</body>

<body package="xGeo" selector="cutForceTorque:">cutForceTorque: geoForceTorque 
	self forcesTorques remove: geoForceTorque</body>

<body package="xGeo" selector="cutJoint:">cutJoint: geoJoint 
	constraintSets remove: geoJoint</body>

<body package="xGeo" selector="cutKineIJ:">cutKineIJ: geoKineIJ 
	constraintSets remove: geoKineIJ</body>

<body package="xGeo" selector="cutMotion:">cutMotion: geoMotion 
	constraintSets remove: geoMotion</body>

<body package="xGeo" selector="cutPart:">cutPart: geoPart 
	anyParts remove: geoPart</body>

<body package="xGeo" selector="cutTorque:">cutTorque: geoTorque 
	self forcesTorques remove: geoTorque</body>

<body package="xGeo" selector="defaultGravity">defaultGravity
	^GEOGravity new
		gX: 0.0d
		gY: 0.0d
		gZ: 0.0d</body>

<body package="xGeo" selector="findMarkerNamed:">findMarkerNamed: nameComponents 
	| answer part newNameComponents |
	^self name = (nameComponents at: 1)
		ifTrue: 
			[answer := markers detect: [:marker | marker name = (nameComponents at: 2)]
						ifNone: nil.
			answer isNil
				ifTrue: 
					[part := anyParts detect: [:anyPart | anyPart name = (nameComponents at: 2)]
								ifNone: nil.
					part notNil
						ifTrue: 
							[newNameComponents := nameComponents asOrderedCollection.
							newNameComponents removeFirst.
							answer := part findMarkerNamed: newNameComponents]].
			answer]
		ifFalse: [nil]</body>

<body package="xGeo" selector="forceList">forceList
	^(self forcesTorques select: [:set | set isForce]) asList</body>

<body package="xGeo" selector="forceList:">forceList: collection 
	collection addAll: (self forcesTorques select: [:set | set isForce]).
	anyParts do: [:anyPart | anyPart forceList: collection]</body>

<body package="xGeo" selector="forcesTorques">forcesTorques
	^self triggerEvent: #getForcesTorques</body>

<body package="xGeo" selector="forcesTorques:">forcesTorques: forcesTorques 
	self removeActionsForEvent: #getForcesTorques.
	forcesTorques notNil ifTrue: [self
			when: #getForcesTorques
			ask: forcesTorques
			perform: #yourself]</body>

<body package="xGeo" selector="forceTorqueList">forceTorqueList
	^self forcesTorques asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="forceTorqueList:">forceTorqueList: collection 
	collection addAll: self forcesTorques.
	anyParts do: [:anyPart | anyPart forceTorqueList: collection]</body>

<body package="xGeo" selector="generalConstraintSetList">generalConstraintSetList
	^(constraintSets select: [:set | set isGeneralConstraintSet])
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="generateUniqueNameFor:">generateUniqueNameFor: aString 
	| aDict aItemList nameList count newName |
	aDict := IdentityDictionary new.
	aDict at: 'Part' asSymbol put: #partList.
	aDict at: 'Joint' asSymbol put: #jointList.
	aDict at: 'Motion' asSymbol put: #motionList.
	aDict at: 'ForceTorque' asSymbol put: #forceTorqueList.
	aItemList := self perform: (aDict at: aString asSymbol).
	nameList := aItemList collect: 
					[:aItem | 
					(aItem name isKindOf: String) ifTrue: [aItem name asSymbol] ifFalse: [#'']].
	count := 0.
	
	[count := count + 1.
	newName := aString , count printString.
	nameList includes: newName asSymbol] 
			whileTrue.
	^newName</body>

<body package="xGeo" selector="geoTime">geoTime
	| answer |
	^(container == nil or: [container isInterface])
		ifTrue: 
			[answer := self triggerEvent: #getTime.
			answer == nil
				ifTrue: 
					[answer := GEOTime new.
					self geoTime: answer].
			answer]
		ifFalse: [container geoTime]</body>

<body package="xGeo" selector="geoTime1">geoTime1
	| answer |
	^container == nil
		ifTrue: [nil]
		ifFalse: [container isInterface
				ifTrue: 
					[answer := self triggerEvent: #getTime.
					answer == nil
						ifTrue: 
							[answer := GEOTime new.
							self geoTime: answer].
					answer]
				ifFalse: [container geoTime]]</body>

<body package="xGeo" selector="geoTime:">geoTime: geoTime 
	self removeActionsForEvent: #getTime.
	geoTime notNil
		ifTrue: 
			[geoTime container: self.
			self
				when: #getTime
				ask: geoTime
				perform: #yourself]</body>

<body package="xGeo" selector="gravity">gravity
	| answer |
	answer := self triggerEvent: #getGravity.
	answer == nil 
		ifTrue: 
			[answer := self defaultGravity.
			self gravity: answer].
	^answer</body>

<body package="xGeo" selector="gravity:">gravity: gravity 
	self removeActionsForEvent: #getGravity.
	gravity notNil
		ifTrue: 
			[gravity container: self.
			self
				when: #getGravity
				ask: gravity
				perform: #yourself]</body>

<body package="xGeo" selector="insertAssembly:">insertAssembly: aAssembly 
	| shiftXYZ block cNameMarker cNameAnyPart cNameConstraintSet cNameForceTorque nameBlock |
	shiftXYZ := StMFullColumn zero: 3.
	CADXYZDialog openOn: shiftXYZ.
	aAssembly translateBy: shiftXYZ.
	block := 
			[:aItem | 
			(aItem name isKindOf: String) ifTrue: [aItem name asSymbol] ifFalse: [#'']].
	cNameMarker := self markers collect: block.
	cNameAnyPart := self anyParts collect: block.
	cNameConstraintSet := self constraintSets collect: block.
	cNameForceTorque := self forcesTorques collect: block.
	nameBlock := 
			[:nameList :item | 
			| count newName |
			count := 0.
			
			[count := count + 1.
			newName := (item name , count printString) asSymbol.
			nameList includes: newName] 
					whileTrue.
			item name: newName].
	aAssembly markers do: 
			[:aMarker | 
			(cNameMarker includes: aMarker name asSymbol) 
				ifTrue: [nameBlock value: cNameMarker value: aMarker].
			self addMarker: aMarker].
	aAssembly anyParts do: 
			[:aAnyPart | 
			(cNameAnyPart includes: aAnyPart name asSymbol) 
				ifTrue: [nameBlock value: cNameAnyPart value: aAnyPart].
			self addAnyPart: aAnyPart].
	aAssembly constraintSets do: 
			[:aConstraintSet | 
			(cNameConstraintSet includes: aConstraintSet name asSymbol) 
				ifTrue: [nameBlock value: cNameConstraintSet value: aConstraintSet].
			self addJoint: aConstraintSet].
	aAssembly forcesTorques do: 
			[:aForceTorque | 
			(cNameForceTorque includes: aForceTorque name asSymbol) 
				ifTrue: [nameBlock value: cNameForceTorque value: aForceTorque].
			self addForceTorque: aForceTorque]</body>

<body package="xGeo" selector="jointList">jointList
	^(constraintSets select: [:set | set isJoint])
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="jointList:">jointList: collection 
	collection addAll: (constraintSets select: [:set | set isJoint]).
	anyParts do: [:anyPart | anyPart jointList: collection]</body>

<body package="xGeo" selector="kineIJList">kineIJList
	^(constraintSets select: [:set | set isKineIJ])
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="kineIJList:">kineIJList: collection 
	collection addAll: (constraintSets select: [:set | set isKineIJ]).
	anyParts do: [:anyPart | anyPart kineIJList: collection]</body>

<body package="xGeo" selector="markerList:">markerList: collection 
	super markerList: collection.
	anyParts do: [:anyPart | anyPart markerList: collection]</body>

<body package="xGeo" selector="motionList">motionList
	^(constraintSets select: [:set | set isMotion])
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="motionList:">motionList: collection 
	collection addAll: (constraintSets select: [:set | set isMotion]).
	anyParts do: [:anyPart | anyPart motionList: collection]</body>

<body package="xGeo" selector="newDataSeries">newDataSeries
	self timeSeries: OrderedCollection new.
	self animationData: nil.
	super newDataSeries.
	anyParts do: [:anyPart | anyPart newDataSeries].
	constraintSets do: [:constraintSet | constraintSet newDataSeries].
	self forcesTorques do: [:forceTorque | forceTorque newDataSeries]</body>

<body package="xGeo" selector="part">part
	^nil</body>

<body package="xGeo" selector="partList">partList
	^anyParts asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="partList:">partList: collection 
	anyParts do: [:anyPart | anyPart partList: collection]</body>

<body package="xGeo" selector="removeSup">removeSup
	self aSup ifNotNil: [:aaSup | aaSup removeSub: self]</body>

<body package="xGeo" selector="rOcenterO">rOcenterO
	| sumDiagonal sumMoment block |
	sumDiagonal := 0.0d.
	sumMoment := StMFullColumn zero: 3.
	block := 
			[:aBBox | 
			| diagonal |
			aBBox isDefined 
				ifTrue: 
					[diagonal := aBBox extent length.
					sumDiagonal := sumDiagonal + diagonal.
					sumMoment equalSelfPlus: aBBox center times: diagonal]].
	self aDXFBLOCK 
		ifNotNil: [:aDXFBlock | aDXFBlock aBoundingBox ifNotNil: block].
	anyParts do: [:aPart | block value: aPart aBoundingBoxF].
	^sumDiagonal &gt; 0 
		ifTrue: [sumMoment times: sumDiagonal reciprocal]
		ifFalse: [self rOMarkerCenterO]</body>

<body package="xGeo" selector="rOcenterO1">rOcenterO1
	| zeroColumn sumOfrOcenterOs nAnyPart |
	zeroColumn := StMFullColumn zero: 3.
	sumOfrOcenterOs := anyParts inject: zeroColumn
				into: [:sum :anyPart | sum + anyPart rOcenterO].
	nAnyPart := anyParts size.
	^nAnyPart &gt; 0 
		ifTrue: [sumOfrOcenterOs / nAnyPart]
		ifFalse: [self rOMarkerCenterO]</body>

<body package="xGeo" selector="rOcenterO2">rOcenterO2
	| nAnyPart |
	nAnyPart := anyParts size.
	^nAnyPart &gt; 0 
		ifTrue: 
			[| sumDiagonal sumMoment block |
			sumDiagonal := 0.0d.
			sumMoment := StMFullColumn zero: 3.
			block := 
					[:aAnyPart | 
					| aBBox diagonal |
					aBBox := aAnyPart aBoundingBoxF.
					diagonal := aBBox extent length.
					sumDiagonal := sumDiagonal + diagonal.
					sumMoment equalSelfPlus: aBBox center times: diagonal].
			anyParts do: block.
			sumMoment times: sumDiagonal reciprocal]
		ifFalse: [self rOMarkerCenterO]</body>

<body package="xGeo" selector="rOMarkerCenterO">rOMarkerCenterO
	| zeroColumn sumOfrOfOs nmarker |
	zeroColumn := (StMFullColumn zero: 3).
	sumOfrOfOs := markers inject: zeroColumn
				into: [:sum :marker | sum + marker rOfO].
	nmarker := markers size.
	^nmarker &gt; 0 ifTrue: [sumOfrOfOs / nmarker] ifFalse: [sumOfrOfOs]</body>

<body package="xGeo" selector="rPcmP">rPcmP
	^StMFullColumn zero: 3</body>

<body package="xGeo" selector="simulationData1">simulationData1
	^self triggerEvent: #getSimulationData</body>

<body package="xGeo" selector="sketchList:">sketchList: collection 
	anyParts do: [:anyPart | anyPart sketchList: collection]</body>

<body package="xGeo" selector="timesAtDiscontinuities">timesAtDiscontinuities
	^self triggerEvent: #getTimesAtDiscontinuities</body>

<body package="xGeo" selector="timesAtDiscontinuities:">timesAtDiscontinuities: timesAtDiscontinuities 
	self removeActionsForEvent: #getTimesAtDiscontinuities.
	timesAtDiscontinuities notNil ifTrue: [self
			when: #getTimesAtDiscontinuities
			ask: timesAtDiscontinuities
			perform: #yourself]</body>

<body package="xGeo" selector="timeSeries">timeSeries
	^self triggerEvent: #getTimeSeries</body>

<body package="xGeo" selector="timeSeries:">timeSeries: timeSeries 
	self removeActionsForEvent: #getTimeSeries.
	timeSeries notNil ifTrue: [self
			when: #getTimeSeries
			ask: timeSeries
			perform: #yourself]</body>

<body package="xGeo" selector="translateBy:">translateBy: shiftXYZ 
	| block |
	block := [:item | item translateBy: shiftXYZ].
	self markers do: block.
	self anyParts do: block</body>

<body package="xGeo" selector="uncut">uncut
	container addAnyPart: self.
	super uncut</body>

<body package="xGeo" selector="vectorList:">vectorList: collection 
	"Do nothing for now."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aAssembly aFixedPart aMassMarker block |
	aAssembly := CADSM.Geo.CADSMGeoAssembly new.
	aCADSMTest at: self put: aAssembly.
	aCADSMTest aGeoUniverse addAssembly: aAssembly.
	aFixedPart := CADSM.Geo.CADSMGeoFixedPart new.
	aAssembly addAnyPart: aFixedPart.
	aMassMarker := CADSM.Geo.CADSMGeoMassMarker new zeroSelf.
	aFixedPart aMassMarker: aMassMarker.
	block := [:arg | arg driveCADSMTest: aCADSMTest].
	markers do: block.
	anyParts do: block.
	constraintSets do: block.
	self forcesTorques do: block.
	aAssembly
		name: self name asString;
		aGravity: (self gravity driveCADSMTest: aCADSMTest);
		aAnimationData: (self aAnimationData driveCADSMTest: aCADSMTest);
		cDataPosVelAcc: (self dataSeries collect: block);
		cTimeAtDiscontinuity: self timesAtDiscontinuities copy;
		aInputData: (self aInputData driveCADSMTest: aCADSMTest);
		aSimulationData: (self aSimulationData driveCADSMTest: aCADSMTest).
	^aAssembly</body>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aAssemblyCtrl block |
	aAssemblyCtrl := aCOMCADSM controller addAssembly.
	aCOMCADSM at: self put: aAssemblyCtrl.
	aAssemblyCtrl
		name: self name asString;
		aGravity: self gravity gXYZ.
	block := [:arg | arg driveCOMCADSM: aCOMCADSM].
	markers do: block.
	anyParts do: block.
	constraintSets do: block.
	self forcesTorques do: block.
	self aSimulationData driveCOMCADSM: aCOMCADSM</body>

<body package="xGeo" selector="isAssembly">isAssembly
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAssembly</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="aMediator">aMediator
	^self interface</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSimulationData</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSimulationData</class-id> <category>accessing</category>

<body package="xGeo" selector="corAbsTol">corAbsTol
	corAbsTol == nil ifTrue: [corAbsTol := 1.0d-6].
	^corAbsTol</body>

<body package="xGeo" selector="corAbsTol:">corAbsTol: double 
	corAbsTol := double</body>

<body package="xGeo" selector="corRelTol">corRelTol
	corRelTol == nil ifTrue: [corRelTol := 1.0d-6].
	^corRelTol</body>

<body package="xGeo" selector="corRelTol:">corRelTol: double 
	corRelTol := double</body>

<body package="xGeo" selector="errorTol">errorTol
	intRelTol == nil ifTrue: [intRelTol := 1.0d-6].
	^intRelTol</body>

<body package="xGeo" selector="errorTol:">errorTol: double 
	errorTolPosKine := double.
	errorTolAccKine := double.
	corAbsTol := double.
	corRelTol := double.
	intAbsTol := double.
	intRelTol := double</body>

<body package="xGeo" selector="errorTolAccKine">errorTolAccKine
	errorTolAccKine == nil ifTrue: [errorTolAccKine := 1.0d-6].
	^errorTolAccKine</body>

<body package="xGeo" selector="errorTolAccKine:">errorTolAccKine: double 
	errorTolAccKine := double</body>

<body package="xGeo" selector="errorTolPosKine">errorTolPosKine
	errorTolPosKine == nil ifTrue: [errorTolPosKine := 1.0d-6].
	^errorTolPosKine</body>

<body package="xGeo" selector="errorTolPosKine:">errorTolPosKine: double 
	errorTolPosKine := double</body>

<body package="xGeo" selector="hmax">hmax
	hmax == nil ifTrue: [hmax := 1.0d].
	^hmax</body>

<body package="xGeo" selector="hmax:">hmax: double 
	hmax := double</body>

<body package="xGeo" selector="hmin">hmin
	hmin == nil ifTrue: [hmin := 1.0d-9].
	^hmin</body>

<body package="xGeo" selector="hmin:">hmin: double 
	hmin := double</body>

<body package="xGeo" selector="hout">hout
	hout == nil ifTrue: [hout := 0.1d].
	^hout</body>

<body package="xGeo" selector="hout:">hout: double 
	hout := double</body>

<body package="xGeo" selector="intAbsTol">intAbsTol
	intAbsTol == nil ifTrue: [intAbsTol := 1.0d-6].
	^intAbsTol</body>

<body package="xGeo" selector="intAbsTol:">intAbsTol: double 
	intAbsTol := double</body>

<body package="xGeo" selector="intRelTol">intRelTol
	intRelTol == nil ifTrue: [intRelTol := 1.0d-6].
	^intRelTol</body>

<body package="xGeo" selector="intRelTol:">intRelTol: double 
	intRelTol := double</body>

<body package="xGeo" selector="iterMaxAccKine">iterMaxAccKine
	iterMaxAccKine == nil ifTrue: [iterMaxAccKine := 25].
	^iterMaxAccKine</body>

<body package="xGeo" selector="iterMaxAccKine:">iterMaxAccKine: integer 
	iterMaxAccKine := integer</body>

<body package="xGeo" selector="iterMaxDyn">iterMaxDyn
	iterMaxDyn == nil ifTrue: [iterMaxDyn := 4].
	^iterMaxDyn</body>

<body package="xGeo" selector="iterMaxDyn:">iterMaxDyn: integer 
	iterMaxDyn := integer</body>

<body package="xGeo" selector="iterMaxPosKine">iterMaxPosKine
	iterMaxPosKine == nil ifTrue: [iterMaxPosKine := 25].
	^iterMaxPosKine</body>

<body package="xGeo" selector="iterMaxPosKine:">iterMaxPosKine: integer 
	iterMaxPosKine := integer</body>

<body package="xGeo" selector="orderMax">orderMax
	orderMax == nil ifTrue: [orderMax := 5].
	^orderMax</body>

<body package="xGeo" selector="orderMax:">orderMax: integer 
	orderMax := integer</body>

<body package="xGeo" selector="rotationLimit">rotationLimit
	rotationLimit == nil ifTrue: [rotationLimit := 0.5d].
	^rotationLimit</body>

<body package="xGeo" selector="rotationLimit:">rotationLimit: double 
	rotationLimit := double</body>

<body package="xGeo" selector="tend">tend
	tend == nil ifTrue: [tend := 1.0d].
	^tend</body>

<body package="xGeo" selector="tend:">tend: double 
	tend := double</body>

<body package="xGeo" selector="translationLimit">translationLimit
	translationLimit == nil ifTrue: [translationLimit := 1.0d10].
	^translationLimit</body>

<body package="xGeo" selector="translationLimit:">translationLimit: double 
	translationLimit := double</body>

<body package="xGeo" selector="tstart">tstart
	tstart == nil ifTrue: [tstart := 0.0d].
	^tstart</body>

<body package="xGeo" selector="tstart:">tstart: double 
	tstart := double</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSimulationData</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'SimulationParameters'.
	aStream
		storeLevel: level + 1
		title: 'tstart'
		object: self tstart.
	aStream
		storeLevel: level + 1
		title: 'tend'
		object: self tend.
	aStream
		storeLevel: level + 1
		title: 'hmin'
		object: self hmin.
	aStream
		storeLevel: level + 1
		title: 'hmax'
		object: self hmax.
	aStream
		storeLevel: level + 1
		title: 'hout'
		object: self hout.
	aStream
		storeLevel: level + 1
		title: 'errorTol'
		object: self errorTol</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSimulationData</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aDataSimulation |
	aDataSimulation := CADSM.Misc.CADSMDataSimulation new.
	aCADSMTest at: self put: aDataSimulation.
	aDataSimulation
		errorTolPosKine: errorTolPosKine;
		errorTolAccKine: errorTolAccKine;
		iterMaxPosKine: iterMaxPosKine;
		iterMaxAccKine: iterMaxAccKine;
		tstart: tstart;
		hmin: hmin;
		hmax: hmax;
		tend: tend;
		hout: hout;
		corAbsTol: corAbsTol;
		corRelTol: corRelTol;
		intAbsTol: intAbsTol;
		intRelTol: intRelTol;
		iterMaxDyn: iterMaxDyn;
		orderMax: orderMax;
		translationLimit: translationLimit;
		rotationLimit: rotationLimit.
	^aDataSimulation</body>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aSimulationCtrl |
	aSimulationCtrl := aCOMCADSM aAssemblyCtrl aSimulationParameters.
	aSimulationCtrl
		tstart: self tstart;
		tend: self tend;
		hout: self hout;
		hmin: self hmin;
		hmax: self hmax;
		errorTol: self errorTol</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOKineIForceIKineJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dataTypes">dataTypes
	| answer |
	answer := super dataTypes.
	answer add: #forceIO1.
	answer add: #forceIO2.
	answer add: #forceIO3.
	answer add: #forceI.
	answer add: #torqueIO1.
	answer add: #torqueIO2.
	answer add: #torqueIO3.
	answer add: #torqueI.
	^answer</body>

<body package="xGeo" selector="forceI">forceI
	^self forceIO length</body>

<body package="xGeo" selector="forceI:">forceI: geoData 
	forceI := geoData</body>

<body package="xGeo" selector="forceIO">forceIO
	^forceI aFIO</body>

<body package="xGeo" selector="forceIO1">forceIO1
	^self forceIO at: 1</body>

<body package="xGeo" selector="forceIO2">forceIO2
	^self forceIO at: 2</body>

<body package="xGeo" selector="forceIO3">forceIO3
	^self forceIO at: 3</body>

<body package="xGeo" selector="torqueI">torqueI
	^self torqueIO length</body>

<body package="xGeo" selector="torqueIO">torqueIO
	^forceI aTIO</body>

<body package="xGeo" selector="torqueIO1">torqueIO1
	^self torqueIO at: 1</body>

<body package="xGeo" selector="torqueIO2">torqueIO2
	^self torqueIO at: 2</body>

<body package="xGeo" selector="torqueIO3">torqueIO3
	^self torqueIO at: 3</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet class</class-id> <category>instance creation</category>

<body package="xGeo" selector="markerI:markerJ:">markerI: markeri markerJ: markerj 
	^super new markerI: markeri markerJ: markerj</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet</class-id> <category>accessing</category>

<body package="xGeo" selector="addCurrentStateToDataSeries">addCurrentStateToDataSeries
	super addCurrentStateToDataSeries.
	markerI addCurrentStateToDataSeries.
	markerJ addCurrentStateToDataSeries</body>

<body package="xGeo" selector="aMarkerI">aMarkerI
	^markerI</body>

<body package="xGeo" selector="aMarkerI:">aMarkerI: markeri 
	markerI := markeri</body>

<body package="xGeo" selector="aMarkerJ">aMarkerJ
	^markerJ</body>

<body package="xGeo" selector="aMarkerJ:">aMarkerJ: markerj 
	markerJ := markerj</body>

<body package="xGeo" selector="connectorList:">connectorList: collection 
	collection add: self</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEOKineIForceIKineJ</body>

<body package="xGeo" selector="dataIntersectLine:tolerance:">dataIntersectLine: geoLine tolerance: tol 
	| jointLine answer |
	jointLine := GEOLine start: markerI refFrame rOfO end: markerJ refFrame rOfO.
	jointLine refFrame: self interface worldFrame.
	answer := jointLine dataIntersectLine: geoLine tolerance: tol.
	jointLine release.
	^answer</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	| kineIs kineJs forceIs index kineIforceIkineJ |
	kineIs := markerI dataSeriesForChart.
	kineJs := markerJ dataSeriesForChart.
	forceIs := self dataSeries.
	^(kineIs isSequenceable and: [kineJs isSequenceable and: [forceIs isSequenceable]])
		ifTrue: 
			[index := 0.
			kineIs
				collect: 
					[:kineI | 
					index := index + 1.
					kineIforceIkineJ := self dataClass new.
					kineIforceIkineJ kineI: (kineIs at: index).
					kineIforceIkineJ forceI: (forceIs at: index).
					kineIforceIkineJ kineJ: (kineJs at: index).
					kineIforceIkineJ]]
		ifFalse: 
			[Dialog warn: 'Simulation data is incomplete. Rerun a simulation.'.
			Array new]</body>

<body package="xGeo" selector="dataTypes">dataTypes
	^self dataClass new dataTypes</body>

<body package="xGeo" selector="markerI:markerJ:">markerI: markeri markerJ: markerj 
	markerI := markeri.
	markerJ := markerj</body>

<body package="xGeo" selector="newDataSeries">newDataSeries
	super newDataSeries.
	markerI newDataSeries.
	markerJ newDataSeries</body>

<body package="xGeo" selector="positionMemento">positionMemento
	| aMemento |
	aMemento := GFMemento originator: self.
	aMemento addActionSelector: #yourself arguments: Array new.
	^aMemento</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| oodsJt |
	self dataSeries: OrderedCollection new.
	self discontinuities: OrderedCollection new.
	oodsJt := self mbdClass new.
	oodsJt name: self fullName.
	oodsJt connectsI: markerI mbdObject toJ: markerJ mbdObject.
	oodsJt submitToSystem.
	self mbdObject: oodsJt</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	self mbdObject: nil.
	markerI deleteMbD.
	markerJ deleteMbD</body>

<body package="xGeo" selector="storeInputState">storeInputState
	markerI storeInputState.
	markerJ storeInputState</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aConstraintSet aAssembly |
	aConstraintSet := self aCADSMClass new.
	aConstraintSet
		name: self name asString;
		aMarkerI: (aCADSMTest at: markerI);
		aMarkerJ: (aCADSMTest at: markerJ).
	aAssembly := aCADSMTest at: container.
	aAssembly addConstraintSet: aConstraintSet.
	^aConstraintSet</body>

<body package="xGeo" selector="isConnectedTo:">isConnectedTo: markerList 
	^(markerList includes: markerI)
		or: [markerList includes: markerJ]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 1
		title: 'MarkerI'
		object: markerI fullName.
	aStream
		storeLevel: level + 1
		title: 'MarkerJ'
		object: markerJ fullName</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentState.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data aFIO].
	aStream storePOVTitle: fullNamePOV , '_FXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_FYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_FZonI'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aTIO].
	aStream storePOVTitle: fullNamePOV , '_TXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_TYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_TZonI'
		series: (series collect: [:data | data at: 3])</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: self fullNamePOV)</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := self dataSeries.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data aFIO].
	aStream storePOVTitle: fullNamePOV , '_FXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_FYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_FZonI'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aTIO].
	aStream storePOVTitle: fullNamePOV , '_TXonI'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_TYonI'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_TZonI'
		series: (series collect: [:data | data at: 3])</body>

<body package="xGeo" selector="storeTimeSeriesOn:">storeTimeSeriesOn: aStream 
	| dataSeries series |
	aStream nextPutAll: self nameString; nextPutAll: 'Series'; space; nextPutAll: self fullName; cr.
	dataSeries := self dataSeries.
	series := dataSeries collect: [:data | data aFIO].
	aStream
		storeTitle: 'FXonI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'FYonI'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'FZonI'
		input: 0
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data aTIO].
	aStream
		storeTitle: 'TXonI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	aStream
		storeTitle: 'TYonI'
		input: 0
		series: (series collect: [:data | data at: 2]).
	aStream
		storeTitle: 'TZonI'
		input: 0
		series: (series collect: [:data | data at: 3])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORelativeConstraintSet</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	aRenderingContext lineWidth: 1.
	aRenderingContext paint: Color black.
	aRenderingContext displayLine: (Array with: markerI rOfO with: markerJ rOfO).</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	| aString className |
	aString := self fullName.
	('StCAD.StGeo.GEO*Joint' match: aString) 
		ifTrue: 
			[className := aString copyReplaceAll: 'StCAD.StGeo.GEO' with: 'CADSMGeo']
		ifFalse: [self error: 'Check this'].
	^CADSM.Geo at: className asSymbol</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOJoint</class-id> <category>testing</category>

<body package="xGeo" selector="isJoint">isJoint
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="cut">cut
	container cutJoint: self.
	super cut</body>

<body package="xGeo" selector="uncut">uncut
	container addJoint: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	"Do nothing."

	</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM1:">driveCOMCADSM1: aCOMCADSM 
	| aString aJointCtrl |
	aString := self class fullName.
	('StCAD.StGeo.GEO*Joint' match: aString) 
		ifTrue: [aString := aString copyReplaceAll: 'StCAD.StGeo.GEO' with: 'add']
		ifFalse: [self error: 'Check this'].
	aJointCtrl := (aCOMCADSM at: container) perform: aString asSymbol.
	aJointCtrl
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString</body>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aString aJointCtrl |
	aString := self class fullName.
	('StCAD.StGeo.GEO*Joint' match: aString) 
		ifTrue: [aString := aString copyReplaceAll: 'StCAD.StGeo.GEO' with: 'add']
		ifFalse: [self error: 'Check this'].
	aJointCtrl := (aCOMCADSM at: container) perform: aString asSymbol.
	self driveCOMJoint: aJointCtrl</body>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aCOMJoint 
	aCOMJoint
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORackPinJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDRackPinJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'RackPinionJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEORackPinJoint 
	(eventTable container constraints markerI markerJ pitchRadius ) 
	to 
	StCAD.StGeo.GEORackPinJoint 
	(eventTable container constraints markerI markerJ pitchRadius aConstant )"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.GEORackPinJoint basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 7.
			new 
				replaceFrom: 1
				to: 6
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj aConstant: nil.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdRackPinJoint |
	super createMbD.
	mbdRackPinJoint := self mbdObject.
	mbdRackPinJoint pitchRadius: pitchRadius / self mbdUnits length.
	mbdRackPinJoint aConstant: aConstant</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="aConstant">aConstant
	^aConstant</body>

<body package="xGeo" selector="aConstant:">aConstant: anObject
	aConstant := anObject</body>

<body package="xGeo" selector="pitchRadius">pitchRadius
	^pitchRadius</body>

<body package="xGeo" selector="pitchRadius:">pitchRadius: double 
	pitchRadius := double</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'pitchRadius'
		object: pitchRadius</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	pitchRadius := pitchRadius * aDouble</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aConstant: aConstant.
	aJointCtrl aPitchRadius: pitchRadius</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	aConstant := nil</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORackPinJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTranslationalJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDTranslationalJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'TranslationalJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change 
	StCAD.StGeo.GEOInPlaneJoint 
	(eventTable container constraints markerI markerJ ) 
	to 
	StCAD.StGeo.GEOPointInPlaneJoint 
	(eventTable container constraints markerI markerJ offset)
	"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.GEOPointInPlaneJoint basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 6.
			new 
				replaceFrom: 1
				to: 5
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj offset: 0.0d.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	offset := 0.0d.
	super initialize</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="offset">offset
	^offset</body>

<body package="xGeo" selector="offset:">offset: anObject
	offset := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdInPlaneJoint |
	super createMbD.
	mbdInPlaneJoint := self mbdObject.
	mbdInPlaneJoint offset: offset / self mbdUnits length</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream 
		storeLevel: level + 1
		title: 'offset'
		object: offset</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aOffset: offset</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOInPlaneJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFixedJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDFixedJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'FixedJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPointInPlaneJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDPointInPlaneJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'PointInPlaneJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint class</class-id> <category>instance creation</category>

<body package="xGeo" selector="faceI:faceJ:">faceI: facei faceJ: facej 
	^super new faceI: facei faceJ: facej</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDFullySeparatedCVCVJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'CurveCurveContact'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="coeffRestitution">coeffRestitution
	^coeffRestitution</body>

<body package="xGeo" selector="coeffRestitution:">coeffRestitution: double 
	coeffRestitution := double</body>

<body package="xGeo" selector="cut">cut
	markerI cut.
	markerJ cut.
	super cut</body>

<body package="xGeo" selector="faceI:faceJ:">faceI: facei faceJ: facej 
	markerI := GEOCurveMarker newOnFace: facei.
	markerJ := GEOCurveMarker newOnFace: facej</body>

<body package="xGeo" selector="uncut">uncut
	markerI uncut.
	markerJ uncut.
	super uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	(super canUpdateForFrame: integer)
		ifFalse: [^false].
	(markerI canUpdateForFrame: integer)
		ifFalse: [^false].
	(markerJ canUpdateForFrame: integer)
		ifFalse: [^false].
	^true</body>

<body package="xGeo" selector="createMbD">createMbD
	| mbdCVCVJoint |
	super createMbD.
	mbdCVCVJoint := self mbdObject.
	mbdCVCVJoint coeffRestitution: coeffRestitution</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	"
	MbD returns aFIeO and aTIeO.
	GEO needs aFImO and aTImO.
	For CVCV geoIm = mbdIe.
	aFImO := aFIeO.
	aTImO := aTIeO.
	"

	| mbdUnits mbdItem answer aFIeO aTIeO |
	mbdUnits := self mbdUnits.
	mbdItem := self mbdObject.
	answer := GEOForceTorqueData new.
	aFIeO := mbdItem aFX * mbdUnits force.
	aTIeO := mbdItem aTX * mbdUnits torque.
	answer aFIO: aFIeO.
	answer aTIO: aTIeO.
	^answer</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	super updateForFrame: integer.
	markerI updateForFrame: integer.
	markerJ updateForFrame: integer</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	super updateFromInitiallyAssembledState.
	markerI updateFromInitiallyAssembledState.
	markerJ updateFromInitiallyAssembledState</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	super updateFromInputState.
	markerI updateFromInputState.
	markerJ updateFromInputState</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	super updateFromMbD.
	markerI updateFromMbD.
	markerJ updateFromMbD</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'coeffRestitution'
		object: coeffRestitution</body>

<body package="xGeo" selector="storeTimeSeriesOn:">storeTimeSeriesOn: aStream 
	| dataSeries series |
	super storeTimeSeriesOn: aStream.
	dataSeries := markerI dataSeries.
	series := dataSeries collect: [:data | data s].
	aStream
		storeTitle: 'sI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	series := dataSeries collect: [:data | data sdot].
	aStream
		storeTitle: 'sdotI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	series := dataSeries collect: [:data | data sddot].
	aStream
		storeTitle: 'sddotI'
		input: 0
		series: (series collect: [:data | data at: 1]).
	dataSeries := markerJ dataSeries.
	series := dataSeries collect: [:data | data s].
	aStream
		storeTitle: 'sJ'
		input: 0
		series: (series collect: [:data | data at: 1]).
	series := dataSeries collect: [:data | data sdot].
	aStream
		storeTitle: 'sdotJ'
		input: 0
		series: (series collect: [:data | data at: 1]).
	series := dataSeries collect: [:data | data sddot].
	aStream
		storeTitle: 'sddotJ'
		input: 0
		series: (series collect: [:data | data at: 1])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aCoeffRestitution: coeffRestitution</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCVCVJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	aJoint coeffRestitution: coeffRestitution.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPlanarJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDPlanarJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'PlanarJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPlanarJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change 
	StCAD.StGeo.GEOInPlaneJoint 
	(eventTable container constraints markerI markerJ ) 
	to 
	StCAD.StGeo.GEOPointInPlaneJoint 
	(eventTable container constraints markerI markerJ offset)
	"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 6.
			new 
				replaceFrom: 1
				to: 5
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj offset: 0.0d.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEONoRotationJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDNoRotationJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'NoRotationJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORevoluteJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDRevoluteJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'RevoluteJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOLineInPlaneJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDLineInPlaneJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'LineInPlaneJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOLineInPlaneJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change 
	StCAD.StGeo.GEOInPlaneJoint 
	(eventTable container constraints markerI markerJ ) 
	to 
	StCAD.StGeo.GEOPointInPlaneJoint 
	(eventTable container constraints markerI markerJ offset)
	"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := self basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 6.
			new 
				replaceFrom: 1
				to: 5
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj offset: 0.0d.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDParallelGearJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'ParallelGearJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOParallelGearJoint 
	(eventTable container constraints markerI markerJ ratio ) 
	to 
	StCAD.StGeo.GEOParallelGearJoint 
	(eventTable container constraints markerI markerJ ratio aConstant )"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.GEOParallelGearJoint basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 7.
			new 
				replaceFrom: 1
				to: 6
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj aConstant: nil.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="aConstant">aConstant
	^aConstant</body>

<body package="xGeo" selector="aConstant:">aConstant: anObject
	aConstant := anObject</body>

<body package="xGeo" selector="ratio">ratio
	^ratio</body>

<body package="xGeo" selector="ratio:">ratio: anObject
	ratio := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'ratio'
		object: ratio</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdParallelGearJoint |
	super createMbD.
	mbdParallelGearJoint := self mbdObject.
	mbdParallelGearJoint ratio: ratio.
	mbdParallelGearJoint aConstant: aConstant</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	aConstant := 0.0d</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOParallelGearJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aConstant: aConstant.
	aJointCtrl aRatio: ratio</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORevCylJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDRevCylJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'RevCylJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="distanceIJ">distanceIJ
	^distanceIJ</body>

<body package="xGeo" selector="distanceIJ:">distanceIJ: anObject
	distanceIJ := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdRevCylJoint |
	super createMbD.
	mbdRevCylJoint := self mbdObject.
	mbdRevCylJoint distanceIJ: distanceIJ / self mbdUnits length</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	distanceIJ := distanceIJ * aDouble</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'distanceIJ'
		object: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl distanceIJ: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORevCylJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOScrewJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDScrewJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'ScrewJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOScrewJoint 
	(eventTable container constraints markerI markerJ pitch ) 
	to 
	StCAD.StGeo.GEOScrewJoint 
	(eventTable container constraints markerI markerJ pitch aConstant )"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.GEOScrewJoint basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: 7.
			new 
				replaceFrom: 1
				to: 6
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj aConstant: nil.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdScrewJoint |
	super createMbD.
	mbdScrewJoint := self mbdObject.
	mbdScrewJoint pitch: pitch / self mbdUnits length.
	mbdScrewJoint aConstant: aConstant</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="aConstant">aConstant
	^aConstant</body>

<body package="xGeo" selector="aConstant:">aConstant: anObject
	aConstant := anObject</body>

<body package="xGeo" selector="pitch">pitch
	^pitch</body>

<body package="xGeo" selector="pitch:">pitch: double 
	pitch := double</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'pitch'
		object: pitch</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	pitch := pitch * aDouble</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aConstant: aConstant.
	aJointCtrl aPitch: pitch</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	aConstant := nil</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOScrewJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOUniversalJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDUniversalJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'UniversalJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOKineIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'KinematicIJ'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOKineIJ</class-id> <category>testing</category>

<body package="xGeo" selector="isKineIJ">isKineIJ
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOKineIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="cut">cut
	container cutKineIJ: self.
	super cut</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEOKineIKineJ</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	| kineIs kineJs index kineIforceIkineJ |
	kineIs := markerI dataSeriesForChart.
	kineJs := markerJ dataSeriesForChart.
	^(kineIs isSequenceable and: [kineJs isSequenceable])
		ifTrue: 
			[index := 0.
			kineIs
				collect: 
					[:kineI | 
					index := index + 1.
					kineIforceIkineJ := self dataClass new.
					kineIforceIkineJ kineI: (kineIs at: index).
					kineIforceIkineJ kineJ: (kineJs at: index).
					kineIforceIkineJ]]
		ifFalse: 
			[Dialog warn: 'Simulation data is incomplete. Rerun a simulation.'.
			Array new]</body>

<body package="xGeo" selector="uncut">uncut
	container addKineIJ: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOKineIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	"Do nothing."</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	"Do nothing."</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGearJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDGearJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'GearJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="aConstant">aConstant
	^aConstant</body>

<body package="xGeo" selector="aConstant:">aConstant: anObject
	aConstant := anObject</body>

<body package="xGeo" selector="radiusI">radiusI
	^radiusI</body>

<body package="xGeo" selector="radiusI:">radiusI: anObject
	radiusI := anObject</body>

<body package="xGeo" selector="radiusJ">radiusJ
	^radiusJ</body>

<body package="xGeo" selector="radiusJ:">radiusJ: anObject
	radiusJ := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
			title: 'radiusI'
			object: radiusI;
		storeLevel: level + 1
			title: 'radiusJ'
			object: radiusJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdGearJoint |
	super createMbD.
	mbdGearJoint := self mbdObject.
	mbdGearJoint radiusI: radiusI / self mbdUnits length.
	mbdGearJoint radiusJ: radiusJ / self mbdUnits length.
	mbdGearJoint aConstant: aConstant</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	aConstant := nil</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl aConstant: aConstant.
	aJointCtrl aRadiusI: radiusI.
	aJointCtrl aRadiusJ: radiusJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGearJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDCylSphJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'CylSphJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="distanceIJ">distanceIJ
	^distanceIJ</body>

<body package="xGeo" selector="distanceIJ:">distanceIJ: anObject
	distanceIJ := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdCylSphJoint |
	super createMbD.
	mbdCylSphJoint := self mbdObject.
	mbdCylSphJoint distanceIJ: distanceIJ / self mbdUnits length</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	distanceIJ := distanceIJ * aDouble</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream 
		storeLevel: level + 1
		title: 'distanceIJ'
		object: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl distanceIJ: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylSphJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPerpendicularJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDPerpendicularJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'PerpendicularJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAngleJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDAngleJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'AngleJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAngleJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="theIzJz">theIzJz
	^theIzJz</body>

<body package="xGeo" selector="theIzJz:">theIzJz: anObject
	theIzJz := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'theIzJz'
		object: theIzJz</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdScrewJoint |
	super createMbD.
	mbdScrewJoint := self mbdObject.
	mbdScrewJoint theIzJz: theIzJz</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	aJointCtrl theIzJz: theIzJz</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAngleJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMotion class</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	| aString className |
	aString := self fullName.
	('StCAD.StGeo.GEO*Motion' match: aString) 
		ifTrue: 
			[className := aString copyReplaceAll: 'StCAD.StGeo.GEO' with: 'CADSMGeo']
		ifFalse: [self error: 'Check this'].
	^CADSM.Geo at: className asSymbol</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMotion</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aMotion |
	aMotion := super driveCADSMTest: aCADSMTest.
	xIJ ifNotNil: [aMotion xIJ: (xIJ driveCADSMTest: aCADSMTest)].
	yIJ ifNotNil: [aMotion yIJ: (yIJ driveCADSMTest: aCADSMTest)].
	zIJ ifNotNil: [aMotion zIJ: (zIJ driveCADSMTest: aCADSMTest)].
	phiIJ ifNotNil: [aMotion phiIJ: (phiIJ driveCADSMTest: aCADSMTest)].
	theIJ ifNotNil: [aMotion theIJ: (theIJ driveCADSMTest: aCADSMTest)].
	psiIJ ifNotNil: [aMotion psiIJ: (psiIJ driveCADSMTest: aCADSMTest)].
	^aMotion</body>

<body package="xGeo" selector="isMotion">isMotion
	^true</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMotion</class-id> <category>accessing</category>

<body package="xGeo" selector="cut">cut
	container cutMotion: self.
	super cut</body>

<body package="xGeo" selector="functionParser">functionParser
	| parser |
	parser := MotionFunctionParser new.
	parser container: self.
	parser initVariables.
	^parser</body>

<body package="xGeo" selector="phiIJ">phiIJ
	^phiIJ</body>

<body package="xGeo" selector="phiIJ1">phiIJ1
	| coeffs phiIJcopy |
	^phiIJ isNil
		ifTrue: ['']
		ifFalse: [phiIJ isCharacters
				ifTrue: [phiIJ]
				ifFalse: 
					["For backward compatibility"
					phiIJcopy := phiIJ copy.
					coeffs := phiIJcopy coeffs collect: [:coeff | coeff value radiansToDegrees].
					phiIJcopy coeffs: coeffs.
					phiIJcopy displayString]]</body>

<body package="xGeo" selector="phiIJ:">phiIJ: function 
	phiIJ := function</body>

<body package="xGeo" selector="psiIJ">psiIJ
	^psiIJ</body>

<body package="xGeo" selector="psiIJ:">psiIJ: function 
	psiIJ := function</body>

<body package="xGeo" selector="theIJ">theIJ
	^theIJ</body>

<body package="xGeo" selector="theIJ:">theIJ: function 
	theIJ := function</body>

<body package="xGeo" selector="uncut">uncut
	container addMotion: self</body>

<body package="xGeo" selector="xIJ">xIJ
	^xIJ</body>

<body package="xGeo" selector="xIJ:">xIJ: function 
	xIJ := function</body>

<body package="xGeo" selector="yIJ">yIJ
	^yIJ</body>

<body package="xGeo" selector="yIJ:">yIJ: function 
	yIJ := function</body>

<body package="xGeo" selector="zIJ">zIJ
	^zIJ</body>

<body package="xGeo" selector="zIJ1">zIJ1
	^zIJ isNil
		ifTrue: ['']
		ifFalse: ["For backward compatibility"
			zIJ displayString]</body>

<body package="xGeo" selector="zIJ:">zIJ: function 
	zIJ := function</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMotion</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	xIJ ifNotNil: [xIJ magnifySelf: aDouble].
	yIJ ifNotNil: [xIJ magnifySelf: aDouble].
	zIJ ifNotNil: [xIJ magnifySelf: aDouble]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTranslationalMotion class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDZTranslation</body>

<body package="xGeo" selector="nameString">nameString
	^'TranslationalMotion'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOTranslationalMotion</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| zFunc parser stack func mbdZTranslation |
	super createMbD.
	zFunc := zIJ isNil
				ifTrue: [StMConstant with: 0]
				ifFalse: [zIJ isUserFunction
						ifTrue: 
							[parser := self functionParser.
							stack := parser
										parseUserFunction: zIJ
										notifying: nil
										ifFail: nil.
							func := stack last.
							func]
						ifFalse: [zIJ]].
	zFunc := (zFunc / self mbdUnits length) createMbD simplified.
	mbdZTranslation := self mbdObject.
	mbdZTranslation zBlk: zFunc</body>

<body package="xGeo" selector="createMbD1">createMbD1
	| mbdZTranslation |
	super createMbD.
	mbdZTranslation := self mbdObject.
	mbdZTranslation zBlk: zIJ simplified</body>

<body package="xGeo" selector="validateFormulas">validateFormulas
	self zFunc</body>

<body package="xGeo" selector="zFunc">zFunc
	| parser stack func |
	^zIJ isNil
		ifTrue: [StMConstant with: 0]
		ifFalse: [zIJ isUserFunction
				ifTrue: 
					[parser := self functionParser.
					stack := parser
								parseUserFunction: zIJ
								notifying: nil
								ifFail: nil.
					func := stack last.
					func]
				ifFalse: [zIJ]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTranslationalMotion</class-id> <category>accessing</category>

<body package="xGeo" selector="joint">joint
	^self interface jointList detect: [:joint | ((joint isMemberOf: GEOTranslationalJoint)
			or: [joint isMemberOf: GEOCylindricalJoint])
			and: [joint aMarkerI == markerI and: [joint aMarkerJ == markerJ]]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTranslationalMotion</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 1
		title: 'MotionJoint'
		object: self joint fullName.
	aStream
		storeLevel: level + 1
		title: 'TranslationZ'
		object: zIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOTranslationalMotion</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMotionCtrl |
	aMotionCtrl := (aCOMCADSM at: container) addTranslationalMotion.
	aMotionCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString;
		aFormula: zIJ funcText asString</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAllowZRotation class</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^CADSM.Geo.CADSMGeoAllowZRotation</body>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDAllowZRotation</body>

<body package="xGeo" selector="nameString">nameString
	^'AllowRotation'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAllowZRotation</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMotionCtrl |
	aMotionCtrl := (aCOMCADSM at: container) addAllowZRotation.
	aMotionCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAllowZRotation</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream 
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	aStream 
		storeLevel: level + 1
		title: 'MotionJoint'
		object: self joint fullName</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORotationalMotion class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDZRotation</body>

<body package="xGeo" selector="nameString">nameString
	^'RotationalMotion'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORotationalMotion</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| phiFunc parser stack func mbdZRotation |
	super createMbD.
	phiFunc := phiIJ isNil
				ifTrue: [StMConstant with: 0]
				ifFalse: [phiIJ isUserFunction
						ifTrue: 
							[parser := self functionParser.
							stack := parser
										parseUserFunction: phiIJ
										notifying: nil
										ifFail: nil.
							func := stack last.
							func]
						ifFalse: [phiIJ]].
	phiFunc := (phiFunc / self mbdUnits angle) createMbD simplified.
	mbdZRotation := self mbdObject.
	mbdZRotation phiBlk: phiFunc</body>

<body package="xGeo" selector="phiFunc">phiFunc
	| parser stack func |
	^phiIJ isNil
		ifTrue: [StMConstant with: 0]
		ifFalse: [phiIJ isUserFunction
				ifTrue: 
					[parser := self functionParser.
					stack := parser
								parseUserFunction: phiIJ
								notifying: nil
								ifFail: nil.
					func := stack last.
					func]
				ifFalse: [phiIJ]]</body>

<body package="xGeo" selector="validateFormulas">validateFormulas
	self phiFunc</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORotationalMotion</class-id> <category>accessing</category>

<body package="xGeo" selector="eqnLabel">eqnLabel
	^'Rotation Motion Function'</body>

<body package="xGeo" selector="explainText">explainText
	^#'The motion constraint takes a prescribed function of time. It can accept a smooth expression created with the following operators or functions: +, -, *, /, ^ (raised to), pi, (-pi/2 &lt;= arctan(x) &lt;= pi/2), (-pi &lt;= arctan2(x,y) &lt;= pi), cos(x), exp(x), lg(x) (log base 10), ln(x) (natural log), sin(x), sqrt(x), tan(x).

You can cut, paste and modify the example functions below for use in the User Function Dialog.

Constant value function:
60.0d

Linear function with offset, 60.0d, and slope, 2.0d:
60.0d + 2.0d*time

Polynomial expression:
60.0d + 2.0d*time + 1.0d*time^2 + 0.1d*time^3

Simple harmonic motion with offset, 60.0d, amplitude, 2.0d, angular velocity, 6.0d*pi, phase lag, pi/4.0d:
60.0d + 2.0d*sin(6.0d*pi*time - pi/4.0d)

Exponential decay with initial value, 10.0d, time constant, 1.0d2:
10.0d*exp(-time/1.0d2)

CAD: Copyright (C) 2001, Aik-Siong Koh, All Rights Reserved.
'</body>

<body package="xGeo" selector="explainTitle">explainTitle
	^'Rotation Motion Function'</body>

<body package="xGeo" selector="joint">joint
	^self interface jointList detect: [:joint | ((joint isMemberOf: GEORevoluteJoint)
			or: [joint isMemberOf: GEOCylindricalJoint])
			and: [joint aMarkerI == markerI and: [joint aMarkerJ == markerJ]]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORotationalMotion</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self nameString.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 1
		title: 'MotionJoint'
		object: self joint fullName.
	aStream
		storeLevel: level + 1
		title: 'RotationZ'
		object: phiIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEORotationalMotion</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMotionCtrl |
	aMotionCtrl := (aCOMCADSM at: container) addRotationalMotion.
	aMotionCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString;
		aFormula: phiIJ funcText asString</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEORobotAxis</class-id> <category>testing</category>

<body package="xGeo" selector="isRobotAxis">isRobotAxis
	^true</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSphericalJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDSphericalJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'SphericalJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOInLineJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change 
	StCAD.StGeo.GEOInLineJoint 
	(eventTable container constraints markerI markerJ) 
	to 
	StCAD.StGeo.GEOPointInLineJoint 
	(eventTable container constraints markerI markerJ)
	"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.GEOPointInLineJoint basicNew.
			^
			[:oldObj | 
			oldObj changeClassToThatOf: inst.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPointInLineJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDPointInLineJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'PointInLineJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCylindricalJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDCylindricalJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'CylindricalJoint'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCylindricalJoint class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^nil</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOdAngleIJy class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'dAngleIJy'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOdAngleIJy</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDSmallAngleyIecJec</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOdAngleIJy</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ bryantIJ2]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder class</class-id> <category>instance creation</category>

<body package="xGeo" selector="for:">for: part 
	^super new part: part</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	features := OrderedCollection new</body>

<body package="xGeo" selector="release">release
	features do: [:feature | feature release].
	super release</body>

<body package="xGeo" selector="removeGEO:">removeGEO: aGEO 
	features do: [:feature | feature removeGEO: aGEO]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>accessing</category>

<body package="xGeo" selector="add:">add: aFeature 
	aFeature container: self.
	aFeature refFrame refFrame: self refFrame.
	features add: aFeature</body>

<body package="xGeo" selector="features">features
	^features</body>

<body package="xGeo" selector="part:">part: part 
	container := part</body>

<body package="xGeo" selector="refFrame">refFrame
	^container refFrame</body>

<body package="xGeo" selector="sketchList">sketchList
	^(features select: [:feature | feature hasSketch])
		asSortedCollection: [:a :b | a name &lt;= b name]</body>

<body package="xGeo" selector="sketchList:">sketchList: collection 
	features do: [:feature | feature sketchList: collection]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>ops</category>

<body package="xGeo" selector="buildIn:">buildIn: solidModel 
	features do: [:feature | feature buildIn: solidModel]</body>

<body package="xGeo" selector="do:">do: block 
	features do: block</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	"Do not need super&gt;postCopy because container is now valid."
	"container must be valid in order for self&gt;add: to work properly."

	| originalFeatures |
	originalFeatures := features.
	features := originalFeatures class new.
	originalFeatures do: [:feature | self add: feature copy]</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	features do: [:feature | feature preSave]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>testing</category>

<body package="xGeo" selector="isDone">isDone
	^true</body>

<body package="xGeo" selector="isEmpty">isEmpty
	^features isEmpty</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>printing</category>

<body package="xGeo" selector="storePOVOn:level:title:">storePOVOn: aStream level: level title: title 
	features 
		storePOVOn: aStream
		level: level
		title: title</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOFeatureOrder</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="cFeature">cFeature
	^features</body>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	^self notYetImplemented</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self cFeature do: [:aFeature | aFeature magnifySelf: aDouble]</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	features do: [:feature | feature renderOn: aRenderingContext]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOomeIJKi class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'omeIJKi'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOomeIJKi</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ perform: 'omeIJ' , markerK , axisK printString]</body>

<body package="xGeo" selector="dimension">dimension
	^'omega'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOomeIJKi</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClassKComp">mbdClassKComp
	^StCAD.StMbD.MbDOmeCompIecJecKec</body>

<body package="xGeo" selector="mbdClassOComp">mbdClassOComp
	^StCAD.StMbD.MbDOmeCompIeqcJeqcO</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits omega</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine class</class-id> <category>accessing</category>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^CADSM.Geo.CADSMGeoForceTorqueInLine</body>

<body package="xGeo" selector="nameString">nameString
	^'InLineForceTorque'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>accessing</category>

<body package="xGeo" selector="cut">cut
	container cutForceTorque: self.
	super cut</body>

<body package="xGeo" selector="tensionFunc">tensionFunc
	^tensionFunc</body>

<body package="xGeo" selector="tensionFunc:">tensionFunc: userFunc 
	tensionFunc := userFunc</body>

<body package="xGeo" selector="twistFunc">twistFunc
	^twistFunc</body>

<body package="xGeo" selector="twistFunc:">twistFunc: userFunc 
	twistFunc := userFunc</body>

<body package="xGeo" selector="uncut">uncut
	container addForceTorque: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>testing</category>

<body package="xGeo" selector="isForce">isForce
	^true</body>

<body package="xGeo" selector="isTorque">isTorque
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| eFrmI eFrmJ mbdForceTorqueInLine tension parser stack func twist |
	super createMbD.
	eFrmI := markerI mbdObject.
	eFrmJ := markerJ mbdObject.
	mbdForceTorqueInLine := StCAD.StMbD.ForceTorqueInLine onFrmI: eFrmI andFrmJ: eFrmJ.
	mbdForceTorqueInLine name: self fullName.
	tension := tensionFunc notNil
				ifTrue: 
					[func := tensionFunc isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: tensionFunc
												notifying: nil
												ifFail: nil.
									stack last]
								ifFalse: [tensionFunc].
					(func / self mbdUnits force) createMbD simplified]
				ifFalse: [nil].
	mbdForceTorqueInLine tension: tension.
	twist := twistFunc notNil
				ifTrue: 
					[func := twistFunc isUserFunction
								ifTrue: 
									[parser := self functionParser.
									stack := parser
												parseUserFunction: twistFunc
												notifying: nil
												ifFail: nil.
									stack last]
								ifFalse: [twistFunc].
					(func / self mbdUnits torque) createMbD simplified]
				ifFalse: [nil].
	mbdForceTorqueInLine twist: twist.
	mbdForceTorqueInLine submitToSystem.
	self mbdObject: mbdForceTorqueInLine.
	[mbdForceTorqueInLine initializeLocally]
		on: self messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == #isKineIJ
				ifTrue: 
					[Dialog warn: 'ForceTorque function cannot use a ''geoIJ'' that also uses marker I of a motion constraint.&lt;n&gt;Just create extra markers and geoIJs.' expandMacros.
					StCAD.StMbD.SimulationStoppingError raiseSignal]
				ifFalse: [ex pass]]</body>

<body package="xGeo" selector="tension">tension
	| parser stack |
	^tensionFunc notNil
		ifTrue: [tensionFunc isUserFunction
				ifTrue: 
					[parser := self functionParser.
					stack := parser
								parseUserFunction: tensionFunc
								notifying: nil
								ifFail: nil.
					stack last]
				ifFalse: [tensionFunc]]
		ifFalse: [nil]</body>

<body package="xGeo" selector="twist">twist
	| parser stack |
	^twistFunc notNil
		ifTrue: [twistFunc isUserFunction
				ifTrue: 
					[parser := self functionParser.
					stack := parser
								parseUserFunction: twistFunc
								notifying: nil
								ifFail: nil.
					stack last]
				ifFalse: [twistFunc]]
		ifFalse: [nil]</body>

<body package="xGeo" selector="validateFormulas">validateFormulas
	self tension.
	self twist</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'tension'
		object: tensionFunc.
	aStream
		storeLevel: level + 1
		title: 'twist'
		object: twistFunc</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aForceTorqueCtrl |
	aForceTorqueCtrl := (aCOMCADSM at: container) addForceTorqueInLine.
	aForceTorqueCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString.
	tensionFunc 
		ifNotNil: [aForceTorqueCtrl tensionFunc: tensionFunc funcText asString].
	twistFunc 
		ifNotNil: [aForceTorqueCtrl twistFunc: twistFunc funcText asString]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.ForceTorqueInLine</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aForceTorque |
	aForceTorque := super driveCADSMTest: aCADSMTest.
	tensionFunc 
		ifNotNil: [aForceTorque tensionFunc: (tensionFunc driveCADSMTest: aCADSMTest)].
	twistFunc 
		ifNotNil: [aForceTorque twistFunc: (twistFunc driveCADSMTest: aCADSMTest)]</body>
</methods>


<methods>
<class-id>Core.Text</class-id> <category>StGeo</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: self storeString replaceCRandTabWithMacros</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGeneralTorque class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"Change 
	StCAD.StGeo.GEOSpringDamperTorque 
	(eventTable container markerI markerJ markerK aTIeKe) 
	to 
	StCAD.StGeo.ForceTorqueGeneral 
	(eventTable container markerI markerJ markerK aFIeKe aTIeKe)"

	oldVersion == nil
		ifTrue: 
			[| inst |
			inst := StCAD.StGeo.ForceTorqueGeneral basicNew.
			^
			[:oldObj | 
			| new markerk aTIeKe |
			new := Array new: 7.
			new
				replaceFrom: 1
				to: 4
				with: oldObj
				startingAt: 1.
			StCAD.StMath.StMUnits new.
			markerk := oldObj at: oldObj size - 1.
			aTIeKe := oldObj at: oldObj size.
			oldObj become: new.
			oldObj changeClassToThatOf: inst.
			oldObj markerK: markerk.
			oldObj aFIeKe: (StCAD.StMath.StMFullColumn new: 3).
			oldObj aTIeKe: aTIeKe.
			oldObj]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^40</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngles class</class-id> <category>instance creation</category>

<body package="xGeo" selector="new">new
	^super new: 3</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOEulerAngles class</class-id> <category>conditioning</category>

<body package="xGeo" selector="conditionSeries:">conditionSeries: series 
	"-pi &lt; Euler angles &lt;= pi"

	| pi twopi previousAngle piPlusPrevious ncycle previousRemainder currentAngle piPlusCurrentAngle currentRemainder |
	series isEmpty not
		ifTrue: 
			[pi := Double pi.
			twopi := 2 * pi.
			(series at: 1) isSequenceable
				ifTrue: [1 to: 3
						do: 
							[:j | 
							previousAngle := (series at: 1)
										at: j.
							piPlusPrevious := pi + previousAngle.
							ncycle := piPlusPrevious // twopi.
							previousRemainder := piPlusPrevious \\ twopi.
							2 to: series size
								do: 
									[:i | 
									currentAngle := (series at: i)
												at: j.
									piPlusCurrentAngle := pi + currentAngle.
									currentRemainder := piPlusCurrentAngle \\ twopi.
									(currentRemainder - previousRemainder) abs &gt; pi ifTrue: [currentRemainder &lt; previousRemainder
											ifTrue: [ncycle := ncycle + 1]
											ifFalse: [ncycle := ncycle - 1]].
									currentAngle := ncycle * twopi + currentRemainder - pi.
									(series at: i)
										at: j put: currentAngle.
									previousAngle := currentAngle.
									previousRemainder := currentRemainder]]]
				ifFalse: 
					[previousAngle := series at: 1.
					piPlusPrevious := pi + previousAngle.
					ncycle := piPlusPrevious // twopi.
					previousRemainder := piPlusPrevious \\ twopi.
					2 to: series size
						do: 
							[:i | 
							currentAngle := series at: i.
							piPlusCurrentAngle := pi + currentAngle.
							currentRemainder := piPlusCurrentAngle \\ twopi.
							(currentRemainder - previousRemainder) abs &gt; pi ifTrue: [currentRemainder &lt; previousRemainder
									ifTrue: [ncycle := ncycle + 1]
									ifFalse: [ncycle := ncycle - 1]].
							currentAngle := ncycle * twopi + currentRemainder - pi.
							series at: i put: currentAngle.
							previousAngle := currentAngle.
							previousRemainder := currentRemainder]]]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngles</class-id> <category>accessing</category>

<body package="xGeo" selector="aA">aA
	aA == nil ifTrue: [self calc].
	^aA</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOEulerAngles</class-id> <category>calc</category>

<body package="xGeo" selector="rotatex:">rotatex: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := StMFullMatrix new: 3 by: 3.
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

<body package="xGeo" selector="rotatey:">rotatey: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := StMFullMatrix new: 3 by: 3.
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

<body package="xGeo" selector="rotatez:">rotatez: the 
	| sthe cthe answer |
	sthe := the sin.
	cthe := the cos.
	answer := StMFullMatrix new: 3 by: 3.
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
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngleszyx class</class-id> <category>instance creation</category>

<body package="xGeo" selector="fromA:">fromA: aA 
	| answer msthe2y the1z the2y the3x cthe1z sthe1z y x |
	answer := self new.
	msthe2y := aA at: 3 and: 1.
	msthe2y abs &gt; 0.999999d
		ifTrue: [msthe2y strictlyPositive
				ifTrue: 
					[the1z := Double arcTanMpiTOpiY: (aA at: 1 and: 2) negated overX: (aA at: 2 and: 2).
					the2y := Double pi / -2.0d.
					the3x := 0.0d]
				ifFalse: 
					[the1z := Double arcTanMpiTOpiY: (aA at: 1 and: 2) negated overX: (aA at: 2 and: 2).
					the2y := Double pi / 2.0d.
					the3x := 0.0d]]
		ifFalse: 
			[the1z := Double arcTanMpiTOpiY: (aA at: 2 and: 1)
						overX: (aA at: 1 and: 1).
			cthe1z := the1z cos.
			sthe1z := the1z sin.
			y := msthe2y negated.
			x := cthe1z abs &gt; sthe1z abs
						ifTrue: [(aA at: 1 and: 1)
								/ cthe1z]
						ifFalse: [(aA at: 2 and: 1)
								/ sthe1z].
			the2y := Double arcTanMpiTOpiY: y overX: x.
			the3x := Double arcTanMpiTOpiY: (aA at: 3 and: 2)
						overX: (aA at: 3 and: 3)].
	answer at: 1 put: the1z.
	answer at: 2 put: the2y.
	answer at: 3 put: the3x.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngleszyx</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	| aA1 aA2 aA3 |
	aA1 := self rotatez: (self at: 1).
	aA2 := self rotatey: (self at: 2).
	aA3 := self rotatex: (self at: 3).
	aA := aA1 timesFullMatrix: (aA2 timesFullMatrix: aA3)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAnglesxyz class</class-id> <category>instance creation</category>

<body package="xGeo" selector="fromA:">fromA: aA 
	| answer sthe2y the1x the2y the3z cthe1x sthe1x y x |
	answer := self new.
	sthe2y := aA at: 1 and: 3.
	sthe2y abs &gt; 0.999999d
		ifTrue: [sthe2y strictlyPositive
				ifTrue: 
					[the1x := Double arcTanMpiTOpiY: (aA at: 3 and: 2)
								overX: (aA at: 2 and: 2).
					the2y := Double pi / 2.0d.
					the3z := 0.0d]
				ifFalse: 
					[the1x := Double arcTanMpiTOpiY: (aA at: 3 and: 2)
								overX: (aA at: 2 and: 2).
					the2y := Double pi / -2.0d.
					the3z := 0.0d]]
		ifFalse: 
			[the1x := Double arcTanMpiTOpiY: (aA at: 2 and: 3) negated overX: (aA at: 3 and: 3).
			cthe1x := the1x cos.
			sthe1x := the1x sin.
			y := sthe2y.
			x := cthe1x abs &gt; sthe1x abs
						ifTrue: [(aA at: 3 and: 3)
								/ cthe1x]
						ifFalse: [(aA at: 2 and: 3)
								/ sthe1x negated].
			the2y := Double arcTanMpiTOpiY: y overX: x.
			the3z := Double arcTanMpiTOpiY: (aA at: 1 and: 2) negated overX: (aA at: 1 and: 1)].
	answer at: 1 put: the1x.
	answer at: 2 put: the2y.
	answer at: 3 put: the3z.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAnglesxyz</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	| aA1 aA2 aA3 |
	aA1 := self rotatex: (self at: 1).
	aA2 := self rotatey: (self at: 2).
	aA3 := self rotatez: (self at: 3).
	aA := aA1 timesFullMatrix: (aA2 timesFullMatrix: aA3)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngleszxz class</class-id> <category>instance creation</category>

<body package="xGeo" selector="fromA:">fromA: aA 
	| answer cthe2x the1z the2x the3z cthe3z sthe3z |
	answer := self new.
	cthe2x := aA at: 3 and: 3.
	cthe2x abs &gt; 0.999999d 
		ifTrue: 
			[cthe2x strictlyPositive 
				ifTrue: 
					[the1z := Double arcTanMpiTOpiY: (aA at: 2 and: 1) overX: (aA at: 1 and: 1).
					the2x := 0.0d.
					the3z := 0.0d]
				ifFalse: 
					[the1z := Double arcTanMpiTOpiY: (aA at: 2 and: 1) overX: (aA at: 1 and: 1).
					the2x := Double pi.
					the3z := 0.0d]]
		ifFalse: 
			[the3z := Double arcTanMpiTOpiY: (aA at: 3 and: 1) overX: (aA at: 3 and: 2).
			cthe3z := the3z cos.
			sthe3z := the3z sin.
			the2x := cthe3z abs &gt; sthe3z abs 
						ifTrue: 
							[Double arcTanMpiTOpiY: (aA at: 3 and: 2) overX: cthe3z * (aA at: 3 and: 3)]
						ifFalse: 
							[Double arcTanMpiTOpiY: (aA at: 3 and: 1) overX: sthe3z * (aA at: 3 and: 3)].
			the1z := Double arcTanMpiTOpiY: (aA at: 1 and: 3) overX: (aA at: 2 and: 3)].
	answer at: 1 put: the1z.
	answer at: 2 put: the2x.
	answer at: 3 put: the3z.
	^answer</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOEulerAngleszxz</class-id> <category>calc</category>

<body package="xGeo" selector="calc">calc
	| aA1 aA2 aA3 |
	aA1 := self rotatez: (self at: 1).
	aA2 := self rotatex: (self at: 2).
	aA3 := self rotatez: (self at: 3).
	aA := aA1 timesFullMatrix: (aA2 timesFullMatrix: aA3)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDSphSphJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'SphSphJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>accessing</category>

<body package="xGeo" selector="distanceIJ">distanceIJ
	^distanceIJ</body>

<body package="xGeo" selector="distanceIJ:">distanceIJ: anObject
	distanceIJ := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdSphSphJoint |
	super createMbD.
	mbdSphSphJoint := self mbdObject.
	mbdSphSphJoint distanceIJ: distanceIJ / self mbdUnits length</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>ops on self</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	distanceIJ := distanceIJ * aDouble</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream
		storeLevel: level + 1
		title: 'distanceIJ'
		object: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMJoint:">driveCOMJoint: aJointCtrl 
	super driveCOMJoint: aJointCtrl.
	aJointCtrl distanceIJ: distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSphSphJoint</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aJoint |
	aJoint := super driveCADSMTest: aCADSMTest.
	self halt.
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEONotDoneFeature</class-id> <category>building</category>

<body package="xGeo" selector="buildIn:">buildIn: solidModel 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEONotDoneFeature</class-id> <category>testing</category>

<body package="xGeo" selector="isDone">isDone
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEONotDoneFeature</class-id> <category>accessing</category>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer displayString: 'NotDoneFeature'.
	^answer</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEONotDoneFeature</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	feature renderOn: aRenderingContext</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOdAngleIJx class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'dAngleIJx'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOdAngleIJx</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDSmallAnglexIecJec</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOdAngleIJx</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ bryantIJ1]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGravity</class-id> <category>initialize-release</category>

<body package="xGeo" selector="asTreeNode">asTreeNode
	| answer |
	answer := super asTreeNode.
	answer displayString: 'Gravity'.
	^answer</body>

<body package="xGeo" selector="gX:gY:gZ:">gX: gX gY: gY gZ: gZ 
	""

	gXYZ := StMFullColumn new: 3.
	gXYZ at: 1 put: gX.
	gXYZ at: 2 put: gY.
	gXYZ at: 3 put: gZ</body>

<body package="xGeo" selector="gXYZ">gXYZ
	^gXYZ</body>

<body package="xGeo" selector="gXYZ:">gXYZ: col 
	gXYZ := col</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGravity</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mbdGravity |
	mbdGravity := MbDConstantGravity new.
	mbdGravity gXYZ: gXYZ / self mbdUnits acceleration.
	mbdGravity submitToSystem.
	self mbdObject: mbdGravity</body>

<body package="xGeo" selector="deleteMbD">deleteMbD
	self mbdObject: nil</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGravity</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream
		storeLevel: level
		title: 'ConstantGravity'
		object: gXYZ</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGravity</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aGravity |
	aGravity := CADSM.Geo.CADSMGeoGravity new.
	aCADSMTest at: self put: aGravity.
	aGravity gXYZ: gXYZ copy.
	^aGravity</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGravity</class-id> <category>accessing</category>

<body package="xGeo" selector="rDfD">rDfD
	^container rDfD</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGeneralMotion class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDFullMotion</body>

<body package="xGeo" selector="nameString">nameString
	^'GeneralMotion'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOGeneralMotion</class-id> <category>accessing</category>

<body package="xGeo" selector="angleIJJ">angleIJJ
	^StMFullColumn 
		with: phiIJ
		with: theIJ
		with: psiIJ</body>

<body package="xGeo" selector="angleIJJ:">angleIJJ: col 
	phiIJ := col at: 1.
	theIJ := col at: 2.
	psiIJ := col at: 3</body>

<body package="xGeo" selector="rIJI">rIJI
	^StMFullColumn 
		with: xIJ
		with: yIJ
		with: zIJ</body>

<body package="xGeo" selector="rIJI:">rIJI: col 
	xIJ := col at: 1.
	yIJ := col at: 2.
	zIJ := col at: 3</body>

<body package="xGeo" selector="rotOrder">rotOrder
	^rotOrder</body>

<body package="xGeo" selector="rotOrder:">rotOrder: col 
	rotOrder := col</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGeneralMotion</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| block mbdFullMotion length frIJI angle fangIJJ |
	super createMbD.
	block := 
			[:ufunc :mbdUnit | 
			| func parser stack |
			func := ufunc isNil 
						ifTrue: [StMConstant with: 0]
						ifFalse: 
							[parser := self functionParser.
							stack := parser 
										parseUserFunction: ufunc
										notifying: nil
										ifFail: nil.
							stack last].
			(func / mbdUnit) createMbD simplified].
	mbdFullMotion := self mbdObject.
	length := self mbdUnits length.
	frIJI := StMFullColumn 
				with: (block value: xIJ value: length)
				with: (block value: yIJ value: length)
				with: (block value: zIJ value: length).
	angle := self mbdUnits angle.
	fangIJJ := MbDEulerAngles 
				with: (block value: phiIJ value: angle)
				with: (block value: theIJ value: angle)
				with: (block value: psiIJ value: angle).
	fangIJJ rotOrder: rotOrder.
	mbdFullMotion frIJI: frIJI.
	mbdFullMotion fangIJJ: fangIJJ</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGeneralMotion</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	super storeOn: aStream level: level.
	aStream 
		storeLevel: level + 1
		title: 'rIJI1'
		object: xIJ.
	aStream 
		storeLevel: level + 1
		title: 'rIJI2'
		object: yIJ.
	aStream 
		storeLevel: level + 1
		title: 'rIJI3'
		object: zIJ.
	aStream 
		storeLevel: level + 1
		title: 'angIJJ1'
		object: phiIJ.
	aStream 
		storeLevel: level + 1
		title: 'angIJJ2'
		object: theIJ.
	aStream 
		storeLevel: level + 1
		title: 'angIJJ3'
		object: psiIJ.
	aStream 
		storeLevel: level + 1
		title: 'RotationOrder'
		object: rotOrder</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOGeneralMotion</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMotionCtrl |
	aMotionCtrl := (aCOMCADSM at: container) addGeneralMotion.
	aMotionCtrl
		name: self name asString;
		aMarkerIFullName: markerI fullName asString;
		aMarkerJFullName: markerJ fullName asString.
	xIJ ifNotNil: [aMotionCtrl xIJ: xIJ funcText asString].
	yIJ ifNotNil: [aMotionCtrl yIJ: yIJ funcText asString].
	zIJ ifNotNil: [aMotionCtrl zIJ: zIJ funcText asString].
	phiIJ ifNotNil: [aMotionCtrl phiIJ: phiIJ funcText asString].
	theIJ ifNotNil: [aMotionCtrl theIJ: theIJ funcText asString].
	psiIJ ifNotNil: [aMotionCtrl psiIJ: psiIJ funcText asString].
	aMotionCtrl aRotationOrder: rotOrder</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyMarker class</class-id> <category>triggering events</category>

<body package="xGeo" selector="constructEventsTriggered">constructEventsTriggered
	^(super constructEventsTriggered)
		add: #getaxisLength;
		add: #getlineWidth;
		yourself</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOAnyMarker</class-id> <category>DYN</category>

<body package="xGeo" selector="deleteMbD">deleteMbD
	self mbdObject: nil</body>

<body package="xGeo" selector="storeInputState">storeInputState
	"Do nothing."

	</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	"Do nothing."

	</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyMarker</class-id> <category>accessing</category>

<body package="xGeo" selector="addMarkersIn:">addMarkersIn: set 
	set add: self</body>

<body package="xGeo" selector="axisLength">axisLength
	| answer |
	answer := self triggerEvent: #getaxisLength.
	answer == nil 
		ifTrue: 
			[answer := 0.2d.
			self axisLength: answer].
	^answer</body>

<body package="xGeo" selector="axisLength:">axisLength: axisLength 
	self removeActionsForEvent: #getaxisLength.
	axisLength notNil 
		ifTrue: 
			[self 
				when: #getaxisLength
				ask: axisLength
				perform: #yourself]</body>

<body package="xGeo" selector="cut">cut
	container cutMarker: self.
	super cut</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEOTimePosVelAccData</body>

<body package="xGeo" selector="dataTypes">dataTypes
	^self dataClass new dataTypes</body>

<body package="xGeo" selector="lineWidth">lineWidth
	| answer |
	answer := self triggerEvent: #getlineWidth.
	answer == nil 
		ifTrue: 
			[answer := 2.
			self lineWidth: answer].
	^answer</body>

<body package="xGeo" selector="lineWidth:">lineWidth: lineWidth 
	self removeActionsForEvent: #getlineWidth.
	lineWidth notNil 
		ifTrue: 
			[self 
				when: #getlineWidth
				ask: lineWidth
				perform: #yourself]</body>

<body package="xGeo" selector="rOfO">rOfO
	^refFrame rOfO</body>

<body package="xGeo" selector="uncut">uncut
	container addMarker: self.
	super uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyMarker</class-id> <category>printing</category>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentState.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees])</body>

<body package="xGeo" selector="storePOVOn:level1:">storePOVOn: aStream level1: level 
	| fullNamePOV |
	fullNamePOV := self fullNamePOV.
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level title: 'box{&lt;0,0,0&gt;,&lt;0.1,0.1,0.1&gt;'.
	aStream storePOVLevel: level + 1 title: 'texture {pigment { color Blue }}'.
	aStream storePOVLevel: level + 1
		title: ('rotate %&lt;&lt;1s&gt;_RotX[clock],&lt;1s&gt;_RotY[clock],&lt;1s&gt;_RotZ[clock]&gt;' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 1
		title: ('translate %&lt;&lt;1s&gt;_X[clock],&lt;1s&gt;_Y[clock],&lt;1s&gt;_Z[clock]&gt;' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level title: '}'</body>

<body package="xGeo" selector="storePOVOn:level:">storePOVOn: aStream level: level 
	| fullNamePOV |
	fullNamePOV := self fullNamePOV.
	aStream storePOVLevel: level
		title: ('// &lt;1s&gt;' expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level title: 'MARKER('.
	aStream storePOVLevel: level + 1
		title: ('&lt;1s&gt;_RotX[clock], &lt;1s&gt;_RotY[clock], &lt;1s&gt;_RotZ[clock], ' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 1
		title: ('&lt;1s&gt;_X[clock], &lt;1s&gt;_Y[clock], &lt;1s&gt;_Z[clock], ' 
				expandMacrosWith: fullNamePOV).
	aStream storePOVLevel: level + 1
		title: self cadObject axisLength asFloat printForExport.
	aStream storePOVLevel: level title: ')'</body>

<body package="xGeo" selector="storePOVTimeSeriesOn:">storePOVTimeSeriesOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := self dataSeriesForChart.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOAnyMarker</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	| length pt000 pt100 pt010 pt001 |
	self cadObject notNil 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: 
					[length := self cadObject axisLength.
					pt000 := 0.0d yd: 0.0d zd: 0.0d.
					pt100 := length yd: 0.0d zd: 0.0d.
					pt010 := 0.0d yd: length zd: 0.0d.
					pt001 := 0.0d yd: 0.0d zd: length.
					aRenderingContext lineWidth: self lineWidth.
					aRenderingContext paint: Color red.
					aRenderingContext displayLine: (Array with: pt000 with: pt100).
					aRenderingContext paint: Color green.
					aRenderingContext displayLine: (Array with: pt000 with: pt010).
					aRenderingContext paint: Color blue.
					aRenderingContext displayLine: (Array with: pt000 with: pt001)]]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCurveMarker class</class-id> <category>instance creation</category>

<body package="xGeo" selector="newOnFace:">newOnFace: face 
	^super new face: face</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'CurveMarker'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	rFfFCurve := GEOEquationCurve new.
	rFfFCurve container: self</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	rFfFCurve preSave</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>accessing</category>

<body package="xGeo" selector="aAeqnfat:">aAeqnfat: col 
	| prmemps tem1 te1 iem iem1 iem2 aAme |
	prmemps := rFfFCurve rfpfEqn pvalueps: col.
	tem1 := prmemps column: 1.
	te1 := tem1 length.
	iem := tem1 times: 1.0d / te1.
	iem1 := iem at: 1.
	iem2 := iem at: 2.
	aAme := StMFullMatrix new: 3 by: 3.
	(aAme at: 1) at: 1 put: iem1; at: 2 put: 0.0d; at: 3 put: iem2.
	(aAme at: 2) at: 1 put: iem2; at: 2 put: 0.0d; at: 3 put: iem1 negated.
	(aAme at: 3) at: 1 put: 0.0d; at: 2 put: 1.0d; at: 3 put: 0.0d.
	^aAme</body>

<body package="xGeo" selector="aApm">aApm
	| aAPp aAPm |
	aAPp := self anyPart aAPp.
	aAPm := refFrame refFrame aAFf.
	^aAPp transposeTimesFullMatrix: aAPm</body>

<body package="xGeo" selector="cut">cut
	container cutMarker: self.
	rFfFCurve refFrame cut.
	self triggerEvent: #release</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEORelPosVelAccData</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	"
	reqnfeqn := eqn y: s.
	rPfP := rPeqnP + aAPeqn*reqnfeqn.
	rOfO := rOPO + aAOP*rPfP.
	aAeqnf := self aAeqnf.
	aAPf := aAPeqn * aAeqnf.
	aAOf := aAOP * aAPf.
	Only the material point velocity and accelerations are calculated. Not the contact point in space.
	"

	| markerFrame eqnFrame rPeqnP aAPeqn timeSeries partDataSeries dataSeries index markerData rOPO aAOP vOPO omeOPO aOPO alpOPO reqnfeqn aAeqnf rPfP aAPf rPfO zero |
	markerFrame := self refFrame.
	eqnFrame := markerFrame refFrame.
	rPeqnP := eqnFrame rFfF.
	aAPeqn := eqnFrame aAFf.
	timeSeries := self interface timeSeries.
	^timeSeries notNil 
		ifTrue: 
			[partDataSeries := container dataSeries.
			dataSeries := self dataSeries.
			index := 0.
			partDataSeries collect: 
					[:partData | 
					index := index + 1.
					markerData := self dataClass new.
					markerData time: (timeSeries at: index).
					rOPO := partData rOfO.
					aAOP := partData aAOf.
					vOPO := partData vOfO.
					omeOPO := partData omeOfO.
					aOPO := partData aOfO.
					alpOPO := partData alpOfO.
					reqnfeqn := self rFfFat: (dataSeries at: index) s.
					aAeqnf := self aAeqnfat: (dataSeries at: index) s.
					rPfP := rPeqnP + (aAPeqn timesFullColumn: reqnfeqn).
					aAPf := aAPeqn timesFullMatrix: aAeqnf.
					rPfO := aAOP timesFullColumn: rPfP.
					markerData rFfF: reqnfeqn.
					markerData aAFf: aAeqnf.
					zero := (StMFullColumn zero: 3).
					markerData vFfF: zero.
					markerData omeFfF: zero.
					markerData aFfF: zero.
					markerData alpFfF: zero.
					markerData rOfO: rOPO + rPfO.
					markerData aAOf: (aAOP timesFullMatrix: aAPf).
					markerData vOfO: vOPO + (omeOPO cross: rPfO).
					markerData omeOfO: omeOPO.
					markerData 
						aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
					markerData alpOfO: alpOPO]]
		ifFalse: [Array new]</body>

<body package="xGeo" selector="face:">face: face 
	| interface name polyline rFpointsF sSeries |
	interface := face interface.
	name := interface promptUserForMarkerNameIn: face part.
	self name: name.
	polyline := face polyline.
	rFpointsF := polyline rfpointsf.
	sSeries := Interval
				from: -1.0d
				to: 1.0d
				by: 2.0d / (rFpointsF size - 1).
	rFfFCurve rfpfEqn: (StMGeneralSpline
			with: StMIndependentVariable new
			order: 5
			xs: sSeries
			ys: rFpointsF).
	self s: -1.0d.
	face addCurveMarker: self.
	interface createUpdateSelectGOfor: self</body>

<body package="xGeo" selector="rFfFat:">rFfFat: col 
	^rFfFCurve rfpfEqn value: col</body>

<body package="xGeo" selector="rFfFCurve">rFfFCurve
	^rFfFCurve</body>

<body package="xGeo" selector="rpmp">rpmp
	| anyPart rPmP rPpP aAPp |
	anyPart := self anyPart.
	rPmP := refFrame refFrame rFfF.
	rPpP := anyPart rPcmP.
	aAPp := anyPart aAPp.
	^aAPp transposeTimesFullColumn: (rPmP minusFullColumn: rPpP)</body>

<body package="xGeo" selector="s">s
	^s</body>

<body package="xGeo" selector="s:">s: double 
	| rFfFEqn aAFf1 aAFf2 aAFf3 aAFf rFfF |
	s := double.
	rFfFEqn := rFfFCurve rfpfEqn.
	rFfF := rFfFEqn y: s.
	aAFf1 := (rFfFEqn dydx: s) normalizeSelf.
	aAFf2 := StMFullColumn
				with: 0.0d
				with: 0.0d
				with: 1.0d.
	aAFf3 := aAFf1 cross: aAFf2.
	aAFf := StMFullMatrix new: 3 by: 3.
	aAFf
		at: 1
		and: 1
		putFullColumn: aAFf1.
	aAFf
		at: 1
		and: 2
		putFullColumn: aAFf2.
	aAFf
		at: 1
		and: 3
		putFullColumn: aAFf3.
	refFrame quietlyrFfF: rFfF aAFf: aAFf</body>

<body package="xGeo" selector="sets:">sets: double 
	s := double</body>

<body package="xGeo" selector="uncut">uncut
	rFfFCurve refFrame uncut.
	container uncutMarker: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>DYN</category>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^[(self dataSeries at: integer) notNil]
		on: Object subscriptOutOfBoundsSignal do: [:ex | ex return: false]</body>

<body package="xGeo" selector="createMbD">createMbD
	| mkr eFrm |
	self dataSeries: OrderedCollection new.
	self discontinuities: OrderedCollection new.
	mkr := MbDMarkerFrame new.
	mkr isOn: self anyPart mbdObject partFrame.
	mkr rpmp: self rpmp / self mbdUnits length.
	mkr aApm: self aApm.
	eFrm := MbDEndFrameqcs new.
	eFrm name: self fullName.
	eFrm isOn: mkr.
	eFrm rmemBlk: rFfFCurve rfpfEqn / self mbdUnits length.
	eFrm sSize: 1.
	eFrm s: (StMFullColumn with: 0.0d).
	eFrm sdot: (StMFullColumn with: 0.0d).
	eFrm submitToSystem.
	self mbdObject: eFrm</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| answer |
	answer := GEOSSdotSddotData new.
	answer s: (Array with: s).
	answer sdot: (Array with: 0.0d).
	answer sddot: (Array with: 0.0d).
	^answer</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	| mbdTime mbdItem answer |
	mbdTime := self mbdUnits time.
	mbdItem := self mbdObject.
	answer := GEOSSdotSddotData new.
	answer s: mbdItem s copy.
	answer sdot: mbdItem sdot copy / mbdTime.
	answer sddot: mbdItem sddot copy / (mbdTime * mbdTime).
	^answer</body>

<body package="xGeo" selector="storeInputState">storeInputState
	| data |
	data := self dataFromCurrentState.
	self inputData: data</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	| data |
	data := self dataSeries at: integer.
	self s: (data s at: 1)</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	| dataSeries data |
	dataSeries := self dataSeries.
	dataSeries notNil
		ifTrue: 
			[data := dataSeries at: 1.
			data notNil ifTrue: [self s: (data s at: 1)]]</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	| data |
	data := self inputData.
	data notNil ifTrue: [self s: (data s at: 1)]</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	| data |
	data := self dataFromMbD.
	self dataSeries add: data.
	self s: (data s at: 1)</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>printing</category>

<body package="xGeo" selector="dataFromCurrentStatePOV">dataFromCurrentStatePOV
	"
	reqnfeqn := eqn y: s.
	rPfP := rPeqnP + aAPeqn*reqnfeqn.
	rOfO := rOPO + aAOP*rPfP.
	aAeqnf := self aAeqnf.
	aAPf := aAPeqn * aAeqnf.
	aAOf := aAOP * aAPf.
	"

	| markerFrame eqnFrame partFrame rPeqnP aAPeqn partData markerData rOPO aAOP vOPO omeOPO aOPO alpOPO reqnfeqn aAeqnf rPfP aAPf rPfO scol |
	markerFrame := self refFrame.
	eqnFrame := markerFrame refFrame.
	partFrame := eqnFrame refFrame.
	rPeqnP := eqnFrame rFfF.
	aAPeqn := eqnFrame aAFf.
	partData := partFrame body dataFromCurrentState.
	markerData := self dataClass new.
	markerData time: self geoTime value.
	rOPO := partData rOfO.
	aAOP := partData aAOf.
	vOPO := partData vOfO.
	omeOPO := partData omeOfO.
	aOPO := partData aOfO.
	alpOPO := partData alpOfO.
	scol := StMFullColumn with: s.
	reqnfeqn := self rFfFat: scol.
	aAeqnf := self aAeqnfat: scol.
	rPfP := rPeqnP + (aAPeqn timesFullColumn: reqnfeqn).
	aAPf := aAPeqn timesFullMatrix: aAeqnf.
	rPfO := aAOP timesFullColumn: rPfP.
	markerData rOfO: rOPO + rPfO.
	markerData aAOf: (aAOP timesFullMatrix: aAPf).
	markerData vOfO: vOPO + (omeOPO cross: rPfO).
	markerData omeOfO: omeOPO.
	markerData 
		aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
	markerData alpOfO: alpOPO.
	^markerData</body>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'RefCurve'.
	rFfFCurve refFrame storeOn: aStream level: level + 1.
	rFfFCurve rfpfEqn storeOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'CurveMarkers'.
	aStream storeLevel: level + 2 title: 'CurveMarker'.
	aStream
		storeLevel: level + 3
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 3
		title: 's'
		object: s</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentStatePOV.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>rendering</category>

<body package="xGeo" selector="basicRenderOn:">basicRenderOn: aRenderingContext 
	super renderOn: aRenderingContext</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	rFfFCurve renderOn: aRenderingContext withCurveMarker: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>testing</category>

<body package="xGeo" selector="isCutable">isCutable
	^false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMarkerCtrl |
	aMarkerCtrl := (aCOMCADSM at: container) addCurveMarker.
	aCOMCADSM at: self put: aMarkerCtrl.
	aMarkerCtrl
		name: self name asString;
		aMFf: (CADSM.CADSMCoordinateFrame arrayMFfFromrFfF: rFfFCurve rFfF
					aAFf: rFfFCurve aAFf);
		rFpointsF: 
				[| rFpointsF aStream |
				rFpointsF := rFfFCurve rfpfEqn ys.
				aStream := (Array new: 3 * rFpointsF size) writeStream.
				rFpointsF do: [:rFpF | aStream nextPutAll: rFpF].
				aStream contents] 
						value;
		sParameter: s</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOCurveMarker</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aRefCurve aCurveMarker aAnyPart |
	aRefCurve := CADSM.Geo.CADSMGeoRefCurve new.
	aCADSMTest at: rFfFCurve put: aRefCurve.
	aRefCurve aRefFrame: (rFfFCurve refFrame driveCADSMTest: aCADSMTest).
	aRefCurve rfCurvef: rFfFCurve rfpfEqn copy.
	aCurveMarker := CADSM.Geo.CADSMGeoCurveMarker new.
	aCADSMTest at: self put: aCurveMarker.
	aCurveMarker
		aRefFrame: (refFrame driveCADSMTest: aCADSMTest);
		name: self name asString.
	aRefCurve addMarker: aCurveMarker.
	aAnyPart := container isAssembly 
				ifTrue: [aCADSMTest aFixedPart]
				ifFalse: [aCADSMTest at: container].
	aAnyPart addRefCurve: aRefCurve.
	^aCurveMarker</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>DYN</category>

<body package="xGeo" selector="createMbD">createMbD
	| mkr eFrm |
	mkr := MbDMarkerFrame new.
	mkr isOn: self anyPart mbdObject partFrame.
	mkr rpmp: self rpmp / self mbdUnits length.
	mkr aApm: self aApm.
	eFrm := MbDEndFrameqc new.
	eFrm name: self fullName.
	eFrm isOn: mkr.
	eFrm submitToSystem.
	self mbdObject: eFrm</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	| dataSeries data |
	dataSeries := self dataSeries.
	(dataSeries notNil and: [dataSeries isEmpty not]) 
		ifTrue: 
			[data := dataSeries at: integer.
			refFrame quietlyrOfO: data rOfO aAOf: data aAOf.
			refFrame quietlyvOfO: data vOfO omeOfO: data omeOfO]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	super postCopy.
	self guideFrame: guideFrame copy.
	self name: container generateUniqueMarkerName.
	container addMarker: self</body>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	guideFrame preSave</body>

<body package="xGeo" selector="release">release
	guideFrame release.
	super release</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	| dummyEndFrame |
	aStream
		storeLevel: level
		title: 'RefPoint'
		object: guideFrame.
	aStream storeLevel: level + 1 title: 'Markers'.
	aStream storeLevel: level + 2 title: 'Marker'.
	aStream
		storeLevel: level + 3
		title: 'Name'
		object: self name.
	dummyEndFrame := GEOCartesianFrame2
				refFrame: nil
				rFfF: (guideFrame rfpffromrOpO: refFrame rOfO)
				aAFf: (guideFrame aAOf transpose timesFullMatrix: refFrame aAOf).
	dummyEndFrame storeOn: aStream level: level + 3</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>accessing</category>

<body package="xGeo" selector="aApm">aApm
	| aAPp aAPm |
	aAPp := self anyPart aAPp.
	aAPm := refFrame aAFf.
	^aAPp transposeTimesFullMatrix: aAPm</body>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^CADSM.Geo.CADSMGeoMarker</body>

<body package="xGeo" selector="addCurrentStateToDataSeries">addCurrentStateToDataSeries
	"Do nothing."</body>

<body package="xGeo" selector="aPVADataFromPartPVAData:">aPVADataFromPartPVAData: partData 
	| rPfP aAPf markerData rOPO aAOP vOPO omeOPO aOPO alpOPO rPfO |
	rPfP := refFrame rFfF.
	aAPf := refFrame aAFf.
	markerData := partData class new.
	rOPO := partData rOfO.
	aAOP := partData aAOf.
	vOPO := partData vOfO.
	omeOPO := partData omeOfO.
	aOPO := partData aOfO.
	alpOPO := partData alpOfO.
	rPfO := aAOP timesFullColumn: rPfP.
	markerData rOfO: rOPO + rPfO.
	markerData aAOf: (aAOP timesFullMatrix: aAPf).
	markerData vOfO: vOPO + (omeOPO cross: rPfO).
	markerData omeOfO: omeOPO.
	markerData 
		aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
	markerData alpOfO: alpOPO.
	^markerData</body>

<body package="xGeo" selector="cut">cut
	guideFrame cut.
	super cut</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| rPfP aAPf partData markerData rOPO aAOP vOPO omeOPO aOPO alpOPO rPfO |
	rPfP := refFrame rFfF.
	aAPf := refFrame aAFf.
	partData := container dataFromCurrentState.
	markerData := self dataClass new.
	markerData time: self geoTime value.
	rOPO := partData rOfO.
	aAOP := partData aAOf.
	vOPO := partData vOfO.
	omeOPO := partData omeOfO.
	aOPO := partData aOfO.
	alpOPO := partData alpOfO.
	rPfO := aAOP timesFullColumn: rPfP.
	markerData rOfO: rOPO + rPfO.
	markerData aAOf: (aAOP timesFullMatrix: aAPf).
	markerData vOfO: vOPO + (omeOPO cross: rPfO).
	markerData omeOfO: omeOPO.
	markerData 
		aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
	markerData alpOfO: alpOPO.
	^markerData</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	| rPfP aAPf timeSeries partDataSeries index markerData rOPO aAOP vOPO omeOPO aOPO alpOPO rPfO dataSeries |
	rPfP := refFrame rFfF.
	aAPf := refFrame aAFf.
	timeSeries := self interface timeSeries.
	^timeSeries notNil 
		ifTrue: 
			[partDataSeries := container dataSeries.
			dataSeries := self dataSeries.
			index := 0.
			partDataSeries collect: 
					[:partData | 
					index := index + 1.
					markerData := self dataClass new.
					markerData time: (timeSeries at: index).
					rOPO := partData rOfO.
					aAOP := partData aAOf.
					vOPO := partData vOfO.
					omeOPO := partData omeOfO.
					aOPO := partData aOfO.
					alpOPO := partData alpOfO.
					(dataSeries notNil and: [dataSeries isEmpty not]) 
						ifTrue: 
							[rPfP := (dataSeries at: index) rOfO.
							aAPf := (dataSeries at: index) aAOf].
					rPfO := aAOP timesFullColumn: rPfP.
					markerData rOfO: rOPO + rPfO.
					markerData aAOf: (aAOP timesFullMatrix: aAPf).
					markerData vOfO: vOPO + (omeOPO cross: rPfO).
					markerData omeOfO: omeOPO.
					markerData 
						aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
					markerData alpOfO: alpOPO]]
		ifFalse: [Array new]</body>

<body package="xGeo" selector="dataSeriesForChart1">dataSeriesForChart1
	| rPfP aAPf timeSeries partDataSeries index markerData rOPO aAOP vOPO omeOPO aOPO alpOPO rPfO |
	rPfP := refFrame rFfF.
	aAPf := refFrame aAFf.
	timeSeries := self interface timeSeries.
	^timeSeries notNil
		ifTrue: 
			[partDataSeries := container dataSeries.
			index := 0.
			partDataSeries
				collect: 
					[:partData | 
					index := index + 1.
					markerData := self dataClass new.
					markerData time: (timeSeries at: index).
					rOPO := partData rOfO.
					aAOP := partData aAOf.
					vOPO := partData vOfO.
					omeOPO := partData omeOfO.
					aOPO := partData aOfO.
					alpOPO := partData alpOfO.
					rPfO := aAOP timesFullColumn: rPfP.
					markerData rOfO: rOPO + rPfO.
					markerData aAOf: (aAOP timesFullMatrix: aAPf).
					markerData vOfO: vOPO + (omeOPO cross: rPfO).
					markerData omeOfO: omeOPO.
					markerData aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
					markerData alpOfO: alpOPO]]
		ifFalse: [Array new]</body>

<body package="xGeo" selector="guideFrame">guideFrame
	^guideFrame</body>

<body package="xGeo" selector="guideFrame:">guideFrame: aFrame 
	"Do not initialize body since it complicates postCopy."

	guideFrame := aFrame</body>

<body package="xGeo" selector="inPlaneFrame">inPlaneFrame
	^guideFrame</body>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aRefFrame magnifySelf: aDouble.
	guideFrame ~~ container aRefFrame 
		ifTrue: [guideFrame magnifySelf: aDouble]</body>

<body package="xGeo" selector="newDataSeries">newDataSeries
	"Do nothing."</body>

<body package="xGeo" selector="rpmp">rpmp
	| anyPart rPmP rPpP aAPp |
	anyPart := self anyPart.
	rPmP := refFrame rFfF.
	rPpP := anyPart rPcmP.
	aAPp := anyPart aAPp.
	^aAPp transposeTimesFullColumn: (rPmP minusFullColumn: rPpP)</body>

<body package="xGeo" selector="translateBy:">translateBy: shiftXYZ 
	refFrame translateBy: shiftXYZ</body>

<body package="xGeo" selector="uncut">uncut
	guideFrame uncut.
	super uncut</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM1:">driveCOMCADSM1: aCOMCADSM 
	| aMarkerCtrl |
	aMarkerCtrl := (aCOMCADSM at: container) addMarker.
	aCOMCADSM at: self put: aMarkerCtrl.
	aMarkerCtrl name: self name asString.
	aMarkerCtrl
		rFfF: self rFfF;
		aEulerParametersFf: self aEulerParametersFf</body>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMarkerCtrl |
	aMarkerCtrl := (aCOMCADSM at: container) addMarker.
	aCOMCADSM at: self put: aMarkerCtrl.
	aMarkerCtrl
		name: self name asString;
		aMFf: (CADSM.CADSMCoordinateFrame 
					arrayMFfFromrFfF: self rFfF
					aAFf: self aAFf)</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMarker</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aRefPoint aMarker aMarkerRefFrame aAnyPart |
	aRefPoint := CADSM.Geo.CADSMGeoRefPoint new.
	aRefPoint aRefFrame: (guideFrame driveCADSMTest: aCADSMTest).
	aMarker := self aCADSMClass new.
	aCADSMTest at: self put: aMarker.
	aMarkerRefFrame := refFrame driveCADSMTest: aCADSMTest.
	aMarkerRefFrame
		rFfF: (guideFrame rfpffromrOpO: refFrame rOfO);
		aAFf: (guideFrame aAOf transposeTimesFullMatrix: refFrame aAOf).
	aMarker
		aRefFrame: aMarkerRefFrame;
		name: self name asString.
	aRefPoint addMarker: aMarker.
	aAnyPart := container isAssembly 
				ifTrue: [aCADSMTest aFixedPart]
				ifFalse: [aCADSMTest at: container].
	aAnyPart addRefPoint: aRefPoint.
	^aMarker</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	mass := 0.0d.
	aJppx := 0.0d.
	aJppy := 0.0d.
	aJppz := 0.0d.
	density := 0.0d</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>accessing</category>

<body package="xGeo" selector="aAPp">aAPp
	^refFrame aAFf</body>

<body package="xGeo" selector="aCADSMClass">aCADSMClass
	^CADSM.Geo.CADSMGeoMassMarker</body>

<body package="xGeo" selector="aJpp">aJpp
	^StMDiagonalMatrix 
		with: self aJppx
		with: self aJppy
		with: self aJppz</body>

<body package="xGeo" selector="aJppx">aJppx
	^aJppx == nil
		ifTrue: [0.0d]
		ifFalse: [aJppx]</body>

<body package="xGeo" selector="aJppx:">aJppx: double 
	aJppx := double</body>

<body package="xGeo" selector="aJppy">aJppy
	^aJppy == nil
		ifTrue: [0.0d]
		ifFalse: [aJppy]</body>

<body package="xGeo" selector="aJppy:">aJppy: double 
	aJppy := double</body>

<body package="xGeo" selector="aJppz">aJppz
	^aJppz == nil
		ifTrue: [0.0d]
		ifFalse: [aJppz]</body>

<body package="xGeo" selector="aJppz:">aJppz: double 
	aJppz := double</body>

<body package="xGeo" selector="cut">cut
	Dialog warn: 'Not appropriate to cut the mass marker.'</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEOTimePosVelAccDynData</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	| answer |
	answer := super dataSeriesForChart.
	answer
		do: 
			[:data | 
			data rfpf: (StMFullColumn zero: 3).
			data aAfp: (StMFullMatrix identity: 3).
			data mass: mass.
			data aJpp: self mJpp].
	^answer</body>

<body package="xGeo" selector="density">density
	^density == nil
		ifTrue: [0.0d]
		ifFalse: [density]</body>

<body package="xGeo" selector="density:">density: double 
	density := double</body>

<body package="xGeo" selector="mass">mass
	^mass == nil
		ifTrue: [0.0d]
		ifFalse: [mass]</body>

<body package="xGeo" selector="mass:">mass: double 
	mass := double</body>

<body package="xGeo" selector="mJpp">mJpp
	^StMDiagonalMatrix
		with: self aJppx
		with: self aJppy
		with: self aJppz</body>

<body package="xGeo" selector="qEp">qEp
	^refFrame aAOf mbdEulerParameters</body>

<body package="xGeo" selector="rOcmO">rOcmO
	^refFrame rOfO</body>

<body package="xGeo" selector="rPcmP">rPcmP
	^refFrame rFfF</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'PrincipalMassMarker'.
	aStream
		storeLevel: level + 1
		title: 'Name'
		object: self name.
	refFrame storeOn: aStream level: level + 1.
	aStream
		storeLevel: level + 1
		title: 'Mass'
		object: self mass.
	aStream
		storeLevel: level + 1
		title: 'MomentOfInertias'
		object: self mJpp.
	aStream
		storeLevel: level + 1
		title: 'Density'
		object: self density</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>testing</category>

<body package="xGeo" selector="driveCADSMTest:">driveCADSMTest: aCADSMTest 
	| aMassMarker aAnyPart |
	super driveCADSMTest: aCADSMTest.
	aMassMarker := aCADSMTest at: self.
	aMassMarker
		mass: mass;
		aJppx: aJppx;
		aJppy: aJppy;
		aJppz: aJppz;
		density: density.
	aAnyPart := aCADSMTest at: container.
	aAnyPart aMassMarker: aMassMarker.
	^aMassMarker</body>

<body package="xGeo" selector="hasCentroid">hasCentroid
	^self anyPart hasCentroid</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	| sq |
	super magnifySelf: aDouble.
	sq := aDouble squared.
	aJppx := aJppx * sq.
	aJppy := aJppy * sq.
	aJppz := aJppz * sq</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOMassMarker</class-id> <category>COM</category>

<body package="xGeo" selector="driveCOMCADSM:">driveCOMCADSM: aCOMCADSM 
	| aMassMarkerCtrl |
	aMassMarkerCtrl := (aCOMCADSM at: container) addMassMarker.
	aCOMCADSM at: self put: aMassMarkerCtrl.
	aMassMarkerCtrl
		name: self name asString;
		aMFf: (CADSM.CADSMCoordinateFrame 
					arrayMFfFromrFfF: self rFfF
					aAFf: self aAFf);
		mass: mass;
		aJpp: (StCAD.StMath.StMFullColumn 
					with: aJppx
					with: aJppy
					with: aJppz)</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker class</class-id> <category>instance creation</category>

<body package="xGeo" selector="newOnFace:">newOnFace: face 
	^super new face: face</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker class</class-id> <category>accessing</category>

<body package="xGeo" selector="nameString">nameString
	^'SurfaceMarker'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>initialize-release</category>

<body package="xGeo" selector="preSave">preSave
	super preSave.
	rFfFSurface preSave</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>accessing</category>

<body package="xGeo" selector="aAeqnfat:">aAeqnfat: col 
	| prmemps tem1 tem2 iem kem jem aAme |
	prmemps := rFfFSurface pvalueps: col.
	tem1 := prmemps column: 1.
	tem2 := prmemps column: 2.
	iem := tem1 normalizeSelf.
	kem := (iem cross: tem2) normalizeSelf.
	jem := kem cross: iem.
	aAme := StMFullMatrix new: 3 by: 3.
	(aAme at: 1) at: 1 put: (iem at: 1); at: 2 put: (jem at: 1); at: 3 put: (kem at: 1).
	(aAme at: 2) at: 1 put: (iem at: 2); at: 2 put: (jem at: 2); at: 3 put: (kem at: 2).
	(aAme at: 3) at: 1 put: (iem at: 3); at: 2 put: (jem at: 3); at: 3 put: (kem at: 3).
	^aAme</body>

<body package="xGeo" selector="aApm">aApm
	| aAPp aAPm |
	aAPp := self anyPart aAPp.
	aAPm := refFrame refFrame aAFf.
	^aAPp transposeTimesFullMatrix: aAPm</body>

<body package="xGeo" selector="cut">cut
	container cutMarker: self.
	rFfFSurface refFrame cut.
	self triggerEvent: #release</body>

<body package="xGeo" selector="dataClass">dataClass
	^GEORelPosVelAccData</body>

<body package="xGeo" selector="dataSeriesForChart">dataSeriesForChart
	"
	reqnfeqn := eqn y: s.
	rPfP := rPeqnP + aAPeqn*reqnfeqn.
	rOfO := rOPO + aAOP*rPfP.
	aAeqnf := self aAeqnf.
	aAPf := aAPeqn * aAeqnf.
	aAOf := aAOP * aAPf.
	Only the material point velocity and accelerations are calculated. Not the contact point in space.
	"

	| markerFrame eqnFrame rPeqnP aAPeqn timeSeries partDataSeries dataSeries index markerData rOPO aAOP vOPO omeOPO aOPO alpOPO reqnfeqn aAeqnf rPfP aAPf rPfO zero |
	markerFrame := self refFrame.
	eqnFrame := markerFrame refFrame.
	rPeqnP := eqnFrame rFfF.
	aAPeqn := eqnFrame aAFf.
	timeSeries := self interface timeSeries.
	^timeSeries notNil 
		ifTrue: 
			[partDataSeries := container dataSeries.
			dataSeries := self dataSeries.
			index := 0.
			partDataSeries collect: 
					[:partData | 
					index := index + 1.
					markerData := self dataClass new.
					markerData time: (timeSeries at: index).
					rOPO := partData rOfO.
					aAOP := partData aAOf.
					vOPO := partData vOfO.
					omeOPO := partData omeOfO.
					aOPO := partData aOfO.
					alpOPO := partData alpOfO.
					reqnfeqn := self rFfFat: (dataSeries at: index) s.
					aAeqnf := self aAeqnfat: (dataSeries at: index) s.
					rPfP := rPeqnP + (aAPeqn timesFullColumn: reqnfeqn).
					aAPf := aAPeqn timesFullMatrix: aAeqnf.
					rPfO := aAOP timesFullColumn: rPfP.
					markerData rFfF: reqnfeqn.
					markerData aAFf: aAeqnf.
					zero := (StMFullColumn zero: 3).
					markerData vFfF: zero.
					markerData omeFfF: zero.
					markerData aFfF: zero.
					markerData alpFfF: zero.
					markerData rOfO: rOPO + rPfO.
					markerData aAOf: (aAOP timesFullMatrix: aAPf).
					markerData vOfO: vOPO + (omeOPO cross: rPfO).
					markerData omeOfO: omeOPO.
					markerData 
						aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
					markerData alpOfO: alpOPO]]
		ifFalse: [Array new]</body>

<body package="xGeo" selector="face:">face: face 
	| interface name polyline rFpointsF sSeries |
	interface := face interface.
	name := interface promptUserForMarkerNameIn: face part.
	self name: name.
	polyline := face polyline.
	rFpointsF := polyline rfpointsf.
	sSeries := Interval
				from: -1.0d
				to: 1.0d
				by: 2.0d / (rFpointsF size - 1).
	rFfFSurface rfpfEqn: (StMGeneralSpline
			with: StMIndependentVariable new
			order: 5
			xs: sSeries
			ys: rFpointsF).
	self s: -1.0d.
	face addSurfaceMarker: self.
	interface createUpdateSelectGOfor: self</body>

<body package="xGeo" selector="rFfFat:">rFfFat: col 
	^rFfFSurface rfpfEqn value: col</body>

<body package="xGeo" selector="rFfFSurface">rFfFSurface
	^rFfFSurface</body>

<body package="xGeo" selector="rpmp">rpmp
	| anyPart rPmP rPpP aAPp |
	anyPart := self anyPart.
	rPmP := refFrame refFrame rFfF.
	rPpP := anyPart rPcmP.
	aAPp := anyPart aAPp.
	^aAPp transposeTimesFullColumn: (rPmP minusFullColumn: rPpP)</body>

<body package="xGeo" selector="s">s
	^s</body>

<body package="xGeo" selector="s:">s: col 
	| rFfF prmemps tem1 tem2 iem kem jem aAFf |
	s := col.
	rFfF := rFfFSurface value: s.
	prmemps := rFfFSurface pvalueps: s.
	tem1 := prmemps column: 1.
	tem2 := prmemps column: 2.
	iem := tem1 normalizeSelf.
	kem := (iem cross: tem2) normalizeSelf.
	jem := kem cross: iem.
	aAFf := StMFullMatrix new: 3 by: 3.
	(aAFf at: 1) at: 1 put: (iem at: 1); at: 2 put: (jem at: 1); at: 3 put: (kem at: 1).
	(aAFf at: 2) at: 1 put: (iem at: 2); at: 2 put: (jem at: 2); at: 3 put: (kem at: 2).
	(aAFf at: 3) at: 1 put: (iem at: 3); at: 2 put: (jem at: 3); at: 3 put: (kem at: 3).
	refFrame quietlyrFfF: rFfF aAFf: aAFf</body>

<body package="xGeo" selector="sets:">sets: col 
	s := col</body>

<body package="xGeo" selector="uncut">uncut
	rFfFSurface refFrame uncut.
	container uncutMarker: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>DYN</category>

<body package="xGeo" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^[(self dataSeries at: integer) notNil]
		on: Object subscriptOutOfBoundsSignal do: [:ex | ex return: false]</body>

<body package="xGeo" selector="createMbD">createMbD
	| sSize mkr eFrm |
	sSize := 2.
	self dataSeries: OrderedCollection new.
	self discontinuities: OrderedCollection new.
	mkr := MbDMarkerFrame new.
	mkr isOn: self anyPart mbdObject partFrame.
	mkr rpmp: self rpmp / self mbdUnits length.
	mkr aApm: self aApm.
	eFrm := MbDEndFrameqcs new.
	eFrm name: self fullName.
	eFrm isOn: mkr.
	eFrm rmemBlk: rFfFSurface / self mbdUnits length.
	eFrm sSize: sSize.
	eFrm s: (StMFullColumn zero: sSize).
	eFrm sdot: (StMFullColumn zero: sSize).
	eFrm submitToSystem.
	self mbdObject: eFrm</body>

<body package="xGeo" selector="dataFromCurrentState">dataFromCurrentState
	| answer |
	answer := GEOSSdotSddotData new.
	answer s: s.
	answer sdot: (StMArray zero: 2).
	answer sddot: (StMArray zero: 2).
	^answer</body>

<body package="xGeo" selector="dataFromMbD">dataFromMbD
	| mbdTime mbdItem answer |
	mbdTime := self mbdUnits time.
	mbdItem := self mbdObject.
	answer := GEOSSdotSddotData new.
	answer s: mbdItem s copy.
	answer sdot: mbdItem sdot copy / mbdTime.
	answer sddot: mbdItem sddot copy / (mbdTime * mbdTime).
	^answer</body>

<body package="xGeo" selector="storeInputState">storeInputState
	| data |
	data := self dataFromCurrentState.
	self inputData: data</body>

<body package="xGeo" selector="updateForFrame:">updateForFrame: integer 
	| data |
	data := self dataSeries at: integer.
	self s: data s</body>

<body package="xGeo" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	| dataSeries data |
	dataSeries := self dataSeries.
	dataSeries notNil 
		ifTrue: 
			[data := dataSeries at: 1.
			data notNil ifTrue: [self s: data s]]</body>

<body package="xGeo" selector="updateFromInputState">updateFromInputState
	| data |
	data := self inputData.
	data notNil ifTrue: [self s: data s]</body>

<body package="xGeo" selector="updateFromMbD">updateFromMbD
	| data |
	data := self dataFromMbD.
	self dataSeries add: data.
	self s: data s</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>printing</category>

<body package="xGeo" selector="dataFromCurrentStatePOV">dataFromCurrentStatePOV
	"
	reqnfeqn := eqn y: s.
	rPfP := rPeqnP + aAPeqn*reqnfeqn.
	rOfO := rOPO + aAOP*rPfP.
	aAeqnf := self aAeqnf.
	aAPf := aAPeqn * aAeqnf.
	aAOf := aAOP * aAPf.
	"

	| markerFrame eqnFrame partFrame rPeqnP aAPeqn partData markerData rOPO aAOP vOPO omeOPO aOPO alpOPO reqnfeqn aAeqnf rPfP aAPf rPfO scol |
	markerFrame := self refFrame.
	eqnFrame := markerFrame refFrame.
	partFrame := eqnFrame refFrame.
	rPeqnP := eqnFrame rFfF.
	aAPeqn := eqnFrame aAFf.
	partData := partFrame body dataFromCurrentState.
	markerData := self dataClass new.
	markerData time: self geoTime value.
	rOPO := partData rOfO.
	aAOP := partData aAOf.
	vOPO := partData vOfO.
	omeOPO := partData omeOfO.
	aOPO := partData aOfO.
	alpOPO := partData alpOfO.
	scol := StMFullColumn with: s.
	reqnfeqn := self rFfFat: scol.
	aAeqnf := self aAeqnfat: scol.
	rPfP := rPeqnP + (aAPeqn timesFullColumn: reqnfeqn).
	aAPf := aAPeqn timesFullMatrix: aAeqnf.
	rPfO := aAOP timesFullColumn: rPfP.
	markerData rOfO: rOPO + rPfO.
	markerData aAOf: (aAOP timesFullMatrix: aAPf).
	markerData vOfO: vOPO + (omeOPO cross: rPfO).
	markerData omeOfO: omeOPO.
	markerData 
		aOfO: aOPO + (alpOPO cross: rPfO) + (omeOPO cross: (omeOPO cross: rPfO)).
	markerData alpOfO: alpOPO.
	^markerData</body>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	aStream storeLevel: level title: 'RefSurface'.
	rFfFSurface refFrame storeOn: aStream level: level + 1.
	rFfFSurface rfpfEqn storeOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'SurfaceMarkers'.
	aStream storeLevel: level + 2 title: 'SurfaceMarker'.
	aStream
		storeLevel: level + 3
		title: 'Name'
		object: self name.
	aStream
		storeLevel: level + 3
		title: 's'
		object: s</body>

<body package="xGeo" selector="storePOVdatCurrentOn:">storePOVdatCurrentOn: aStream 
	| dataSeries fullNamePOV series |
	dataSeries := Array with: self dataFromCurrentStatePOV.
	fullNamePOV := self fullNamePOV.
	series := dataSeries collect: [:data | data rOfO].
	aStream storePOVTitle: fullNamePOV , '_X'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_Y'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_Z'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | GEOEulerAngleszyx fromA: data aAOf].
	aStream storePOVTitle: fullNamePOV , '_RotX'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_RotZ'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	series := dataSeries collect: [:data | data vOfO].
	aStream storePOVTitle: fullNamePOV , '_VX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_VY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_VZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data omeOfO].
	aStream storePOVTitle: fullNamePOV , '_OmegaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_OmegaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees]).
	series := dataSeries collect: [:data | data aOfO].
	aStream storePOVTitle: fullNamePOV , '_AX'
		series: (series collect: [:data | data at: 1]).
	aStream storePOVTitle: fullNamePOV , '_AY'
		series: (series collect: [:data | data at: 2]).
	aStream storePOVTitle: fullNamePOV , '_AZ'
		series: (series collect: [:data | data at: 3]).
	series := dataSeries collect: [:data | data alpOfO].
	aStream storePOVTitle: fullNamePOV , '_AlphaX'
		series: (series collect: [:data | (data at: 1) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaY'
		series: (series collect: [:data | (data at: 2) radiansToDegrees]).
	aStream storePOVTitle: fullNamePOV , '_AlphaZ'
		series: (series collect: [:data | (data at: 3) radiansToDegrees])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>rendering</category>

<body package="xGeo" selector="basicRenderOn:">basicRenderOn: aRenderingContext 
	super renderOn: aRenderingContext</body>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	rFfFSurface renderOn: aRenderingContext withSurfaceMarker: self</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOSurfaceMarker</class-id> <category>testing</category>

<body package="xGeo" selector="isCutable">isCutable
	^false</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOomeIJ class</class-id> <category>accessing</category>

<body package="xGeo" selector="functionSymbol">functionSymbol
	^'omeIJ'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOomeIJ</class-id> <category>accessing</category>

<body package="xGeo" selector="dataSeries">dataSeries
	^geoIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ omeIJ]</body>

<body package="xGeo" selector="dimension">dimension
	^'omega'</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOomeIJ</class-id> <category>DYN</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDOmeMagIecJec</body>

<body package="xGeo" selector="mbdUnit">mbdUnit
	^self mbdUnits omega</body>
</methods>


<methods>
<class-id>StCAD.StGeo.RefPoint</class-id> <category>initialize-release</category>

<body package="xGeo" selector="initialize">initialize
	super initialize.
	markers := IdentitySet new</body>
</methods>

<methods>
<class-id>StCAD.StGeo.RefPoint</class-id> <category>accessing</category>

<body package="xGeo" selector="addMarker:">addMarker: geoMarker 
	geoMarker refFrame refFrame: refFrame.
	markers add: geoMarker</body>

<body package="xGeo" selector="addMarkers:">addMarkers: array 
	array do: [:marker | self addMarker: marker]</body>

<body package="xGeo" selector="markers">markers
	^markers</body>
</methods>


<methods>
<class-id>StCAD.StGeo.RefCurve</class-id> <category>accessing</category>

<body package="xGeo" selector="addCurveMarkers:">addCurveMarkers: array 
	array do: [:marker | self addMarker: marker]</body>

<body package="xGeo" selector="rfCurvef">rfCurvef
	^rfCurvef</body>

<body package="xGeo" selector="rfCurvef:">rfCurvef: spline 
	rfCurvef := spline</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOLine class</class-id> <category>instance creation</category>

<body package="xGeo" selector="start:end:">start: start end: end 
	^self new start: start end: end</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOLine</class-id> <category>accessing</category>

<body package="xGeo" selector="end:">end: bPoint 
	endPoint := bPoint.
	self changed</body>

<body package="xGeo" selector="endPoint">endPoint
	^endPoint</body>

<body package="xGeo" selector="rOendO">rOendO
	^refFrame rOfO + (refFrame aAOf timesFullColumn: endPoint)</body>

<body package="xGeo" selector="rOstartO">rOstartO
	^refFrame rOfO + (refFrame aAOf timesFullColumn: startPoint)</body>

<body package="xGeo" selector="start:">start: bPoint 
	startPoint := bPoint.
	self changed</body>

<body package="xGeo" selector="start:end:">start: aPoint end: bPoint 
	startPoint := aPoint.
	endPoint := bPoint.
	self changed</body>

<body package="xGeo" selector="startPoint">startPoint
	^startPoint</body>

<body package="xGeo" selector="translateSelfBy:">translateSelfBy: delta 
	startPoint := startPoint + delta.
	endPoint := endPoint + delta.
	self changed</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOLine</class-id> <category>calc</category>

<body package="xGeo" selector="dataIntersectLine:tolerance:">dataIntersectLine: geoLine tolerance: tol 
	"
	Find the minimum distance to any axis. 
	General formula: 
	Line is P(t) = P0 + tv. 
	Line is Q(u) = Q0 + uw. 
	Minimize P(t) - Q(u). 
	Therefore 
	t = w*(P0 - Q0) v*w - v*(P0 - Q0) w*w / (v*v w*w - v*w v*w). 
	u = w*(P0 - Q0) v*v - v*(P0 - Q0) w*v / (v*v w*w - v*w v*w). 
	"

	| p0 v q0 w p0mq0 vdotv wdotw vdotw vdotp0mq0 wdotp0mq0 denominator t u px qx rpxqxO rpxqx |
	p0 := self rOstartO.
	v := self rOendO - p0.
	q0 := geoLine rOstartO.
	w := geoLine rOendO - q0.
	p0mq0 := p0 - q0.
	vdotv := v sumOfSquares.
	wdotw := w sumOfSquares.
	vdotw := v dot: w.
	vdotp0mq0 := v dot: p0mq0.
	wdotp0mq0 := w dot: p0mq0.
	denominator := vdotv * wdotw - (vdotw * vdotw).
	denominator &gt; StMMachineAccuracy OfDoubleTimesFour
		ifTrue: 
			[t := wdotp0mq0 * vdotw - (vdotp0mq0 * wdotw) / denominator.
			u := wdotp0mq0 * vdotv - (vdotp0mq0 * vdotw) / denominator.
			px := p0 plus: v times: t.
			qx := q0 plus: w times: u.
			rpxqxO := qx - px.
			rpxqx := rpxqxO length.
			rpxqx &lt;= tol ifTrue: [^Array
					with: true
					with: t
					with: u]].
	^Array with: false</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOLine</class-id> <category>transforming</category>

<body package="xGeo" selector="scaledBy:">scaledBy: aFullColumn 
	startPoint scaleSelfBy: aFullColumn.
	endPoint scaleSelfBy: aFullColumn</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPolyline class</class-id> <category>instance creation</category>

<body package="xGeo" selector="refFrame:rFpointsF:">refFrame: refFrm rFpointsF: pts 
	^super new refFrame: refFrm rFpointsF: pts</body>

<body package="xGeo" selector="start:end:">start: start end: end 
	^self new start: start end: end</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline class</class-id> <category>BOSS</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	| newGEOPolyline rfpointsf |
	oldVersion isNil ifTrue: [^
		[:oldGEOPolyline | 
		newGEOPolyline := self new.
		newGEOPolyline privateSetEventTable: (oldGEOPolyline at: 1).
		newGEOPolyline container: (oldGEOPolyline at: 2).
		newGEOPolyline setrefFrame: (oldGEOPolyline at: 3).
		newGEOPolyline setrfpointsf: (rfpointsf := oldGEOPolyline at: 4).
		newGEOPolyline isClosed: (rfpointsf at: 1)
				= (rfpointsf at: rfpointsf size).
		oldGEOPolyline become: newGEOPolyline]]</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	"rfpointsf replaces points."

	^20</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	super postCopy.
	rfpointsf := rfpointsf collect: [:rfpointf | rfpointf copy]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>ops on self</category>

<body package="xGeo" selector="makeOppositeFacePositive">makeOppositeFacePositive
	"
	For plane loops only. 
	Flip refFrame 180 degrees about x-axis. 
	Reverse order of rfpointsf. 
	Negate all y coordinates of rfpointsf. 
	"

	refFrame rotateAxisf: 1 theta: Double pi.
	rfpointsf := rfpointsf reverse.
	rfpointsf do: [:rfpointf | rfpointf at: 2 put: (rfpointf at: 2) negated]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>testing</category>

<body package="xGeo" selector="isClosed">isClosed
	^isClosed</body>

<body package="xGeo" selector="isClosed:">isClosed: bool 
	isClosed := bool</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>printing</category>

<body package="xGeo" selector="storeOn:level:">storeOn: aStream level: level 
	| block |
	aStream storeLevel: level title: 'Polyline'.
	self refFrame store2DOn: aStream level: level + 1.
	aStream storeLevel: level + 1 title: 'Vertices'.
	block := 
			[:title :array | 
			| collection |
			collection := OrderedCollection new: array size + 1.
			collection add: title.
			collection addAll: array.
			collection storeOn: aStream level: level + 1].
	block value: 'Number' value: (1 to: rfpointsf size by: 1).
	block value: 'x' value: (rfpointsf collect: [:col | col at: 1]).
	block value: 'y' value: (rfpointsf collect: [:col | col at: 2])</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn1:">renderOn1: aRenderingContext 
	aRenderingContext productTransformation: refFrame aMFf
		while: 
			[self hasPaint ifTrue: [aRenderingContext paint: self paint].
			self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
			aRenderingContext lineWidth: self lineWidth.
			self hasStipple 
				ifTrue: 
					[aRenderingContext lineStippleFactor: self stippleFactor
						pattern: self stipplePattern.
					aRenderingContext enableLineStipple].
			aRenderingContext displayLines: self vertexes.
			self hasStipple ifTrue: [aRenderingContext disableLineStipple]]</body>

<body package="xGeo" selector="renderOn3:">renderOn3: aRenderingContext 
	aRenderingContext productTransformation: refFrame aMFf
		while: 
			[self hasPaint ifTrue: [aRenderingContext paint: self paint].
			self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
			aRenderingContext lineWidth: self lineWidth.
			self hasStipple 
				ifTrue: 
					[aRenderingContext lineStippleFactor: self stippleFactor
						pattern: self stipplePattern.
					aRenderingContext enableLineStipple].
			aRenderingContext displayPolygon: self vertexes.
			self hasStipple ifTrue: [aRenderingContext disableLineStipple]]</body>

<body package="xGeo" selector="renderOn4:">renderOn4: aRenderingContext 
	"JunOpenGL3dNonConvexPolygon does not have the last vertex repeated."

	| nonConvexPolygon cVertex |
	aRenderingContext productTransformation: refFrame aMFf
		while: 
			[cVertex := Array new: rfpointsf size - 1.
			1 to: rfpointsf size - 1
				do: [:i | cVertex at: i put: (rfpointsf at: i) asJun3dPoint].
			nonConvexPolygon := JunOpenGL3dNonConvexPolygon 
						vertexes: cVertex
						holes: Array new
						paint: self paint.
			nonConvexPolygon renderOn: aRenderingContext]</body>

<body package="xGeo" selector="renderPolyfaceOn:">renderPolyfaceOn: aRenderingContext 
	self cadObject notNil 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: 
					[self hasPaint ifTrue: [aRenderingContext paint: self paint].
					self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
					aRenderingContext lineWidth: self lineWidth.
					self hasStipple 
						ifTrue: 
							[aRenderingContext lineStippleFactor: self stippleFactor
								pattern: self stipplePattern.
							aRenderingContext enableLineStipple].
					aRenderingContext displayPolyface: self rfpointsf.
					self hasStipple ifTrue: [aRenderingContext disableLineStipple]]]</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>transforming</category>

<body package="xGeo" selector="scaledBy:">scaledBy: aFullColumn 
	self isClosed 
		ifTrue: 
			[| n |
			n := rfpointsf size.
			1 to: n - 1 do: [:i | (rfpointsf at: i) scaleSelfBy: aFullColumn].
			rfpointsf at: n put: rfpointsf first]
		ifFalse: [rfpointsf do: [:rfpointf | rfpointf scaleSelfBy: aFullColumn]].
	self calcBoundingBox</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>calc</category>

<body package="xGeo" selector="calcBoundingBox">calcBoundingBox
	| aBoundingBox |
	aBoundingBox := CADSM.Misc.CADSMMiscBoundingBox new.
	rfpointsf inject: aBoundingBox
		into: [:bbox :rfpf | bbox expandToBound: rfpf].
	self aBoundingBox: aBoundingBox</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>accessing</category>

<body package="xGeo" selector="aBoundingBox">aBoundingBox
	^self triggerEvent: #getBoundingBox</body>

<body package="xGeo" selector="crfpointf">crfpointf
	^rfpointsf</body>

<body package="xGeo" selector="listCopyOfPoints">listCopyOfPoints
	| list |
	list := List new: rfpointsf size.
	rfpointsf do: [:rfpointf | list addLast: rfpointf copy].
	^list</body>

<body package="xGeo" selector="refFrame:rFpointsF:">refFrame: refFrm rFpointsF: rFptsF 
	"If polyline is closed, create a Frame at first point and use right hand rule for z of plane."

	| n area cross rForiginF rfptsF aAFfT newRefFrame |
	n := rFptsF size.
	rForiginF := rFptsF at: 1.
	(rForiginF ~~ (rFptsF at: n) and: [rForiginF ~= (rFptsF at: n)])
		ifTrue: 
			["Open polyline."
			self refFrame refFrame: refFrm.
			self rFpointsF: rFptsF]
		ifFalse: 
			["Closed polyline."
			rfptsF := rFptsF collect: [:rFpF | rFpF - rForiginF].
			area := (StMFullColumn zero: 3).
			2 to: n - 2
				do: 
					[:i | 
					cross := (rfptsF at: i)
								cross: (rfptsF at: i + 1).
					area equalSelfPlus: cross].
			newRefFrame := GEOCartesianFrame2
						refFrame: refFrm
						rFfF: (rFptsF at: 1)
						xPoint: (rFptsF at: 2)
						zPoint: (rFptsF at: 1)
								+ area.
			self refFrame: newRefFrame.
			aAFfT := refFrame aAFf transpose.
			self rfpointsf: (rfptsF collect: [:rfpF | aAFfT timesFullColumn: rfpF])]</body>

<body package="xGeo" selector="rfpointfAt:put:">rfpointfAt: i put: col 
	(isClosed and: [i == 1 or: [i == rfpointsf size]]) 
		ifTrue: 
			[rfpointsf at: 1 put: col.
			rfpointsf at: rfpointsf size put: col]
		ifFalse: [rfpointsf at: i put: col].
	self calcBoundingBox.
	self changed</body>

<body package="xGeo" selector="rfpointsf">rfpointsf
	^rfpointsf</body>

<body package="xGeo" selector="rFpointsF:">rFpointsF: array 
	"
	rFpF := rFfF + aAFf * rfpf. 
	rfpf := aAFfT * (rFpF - rFfF). 
	"

	| rFfF aAFfT |
	rFfF := array at: 1.
	refFrame rFfF: rFfF.
	aAFfT := refFrame aAFf transpose.
	self rfpointsf: (array collect: [:rFpF | aAFfT timesFullColumn: rFpF - rFfF])</body>

<body package="xGeo" selector="rfpointsf:">rfpointsf: array 
	rfpointsf := array.
	isClosed := rfpointsf first = rfpointsf last.
	self calcBoundingBox.
	self changed</body>

<body package="xGeo" selector="setrfpointsf:">setrfpointsf: array 
	rfpointsf := array</body>

<body package="xGeo" selector="start:end:">start: start end: end 
	rfpointsf := Array with: start with: end.
	isClosed := false.
	self calcBoundingBox.
	self changed</body>

<body package="xGeo" selector="vertexes">vertexes
	^rfpointsf</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOPolyline</class-id> <category>As yet unclassified</category>

<body package="xGeo" selector="magnifySelf:">magnifySelf: aDouble 
	self aBoundingBox ifNotNil: [:a | a magnifySelf: aDouble].
	self aRefFrame magnifySelf: aDouble.
	self crfpointf do: [:rfpointf | rfpointf magnifySelf: aDouble]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.DXFPolyline class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change order from 
	eventTable container refFrame rfpointsf isClosed 
	to
	eventTable container refFrame rfpointsf isClosed cFlag 
	"

	oldVersion == 20 
		ifTrue: 
			[| inst |
			inst := self new.
			^
			[:oldObj | 
			| new |
			new := Array new: 6.
			new 
				replaceFrom: 1
				to: 5
				with: oldObj
				startingAt: 1.
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StGeo.DXFPolyline</class-id> <category>accessing</category>

<body package="xGeo" selector="cFlag">cFlag
	^cFlag</body>

<body package="xGeo" selector="cFlag:">cFlag: anObject
	cFlag := anObject</body>
</methods>

<methods>
<class-id>StCAD.StGeo.DXFPolyline</class-id> <category>rendering</category>

<body package="xGeo" selector="renderOn:">renderOn: aRenderingContext 
	self cadObject notNil 
		ifTrue: 
			[aRenderingContext pushTransformation: refFrame aMFf
				while: 
					[self hasPaint ifTrue: [aRenderingContext paint: self paint].
					self hasAlpha ifTrue: [aRenderingContext alpha: self alpha].
					aRenderingContext lineWidth: self lineWidth.
					self hasStipple 
						ifTrue: 
							[aRenderingContext lineStippleFactor: self stippleFactor
								pattern: self stipplePattern.
							aRenderingContext enableLineStipple].
					cFlag ifNil: [aRenderingContext displayLines: rfpointsf]
						ifNotNil: 
							[(cFlag detect: [:aFlag | aFlag == false] ifNone: nil) 
								ifNil: [aRenderingContext displayLines: rfpointsf]
								ifNotNil: 
									[1 to: cFlag size
										do: 
											[:i | 
											(cFlag at: i) 
												ifTrue: 
													[aRenderingContext 
														displayLines: (Array with: (rfpointsf at: i) with: (rfpointsf at: i + 1))]]]].
					self hasStipple ifTrue: [aRenderingContext disableLineStipple]]]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOConstantVelocityJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDConstantVelocityJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'ConstantVelocityJoint'</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOBoundingBox class</class-id> <category>binary storage</category>

<body package="xGeo" selector="binaryReaderBlockForVersion:format:">binaryReaderBlockForVersion: oldVersion format: oldFormat 
	"
	Change order from 
	minCorner maxCorner
	to
	minCorner maxCorner 
	"

	oldVersion == nil 
		ifTrue: 
			[| inst |
			inst := CADSM.Misc.CADSMMiscBoundingBox basicNew.
			^
			[:oldObj | 
			| new |
			new := Array new: oldObj size.
			new at: 1 put: (oldObj at: 1).
			new at: 2 put: (oldObj at: 2).
			oldObj become: new.
			oldObj changeClassToThatOf: inst]].
	^super binaryReaderBlockForVersion: oldVersion format: oldFormat</body>

<body package="xGeo" selector="binaryRepresentationVersion">binaryRepresentationVersion
	^30</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id> <category>initialize-release</category>

<body package="xGeo" selector="center">center
	^minCorner + maxCorner / 2.0d</body>

<body package="xGeo" selector="expandToBound:">expandToBound: point 
	minCorner := minCorner min: point.
	maxCorner := maxCorner max: point</body>

<body package="xGeo" selector="initialize">initialize
	minCorner := StMFullColumn new: 3.
	maxCorner := StMFullColumn new: 3</body>

<body package="xGeo" selector="zeroSelf">zeroSelf
	minCorner zeroSelf.
	maxCorner zeroSelf</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id> <category>copying</category>

<body package="xGeo" selector="postCopy">postCopy
	minCorner := minCorner copy.
	maxCorner := maxCorner copy</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id> <category>CADSM</category>

<body package="xGeo" selector="inRefFrame:">inRefFrame: aFrame 
	| minCornerF maxCornerF |
	minCornerF := aFrame rFpFfromrfpf: minCorner.
	maxCornerF := aFrame rFpFfromrfpf: maxCorner.
	^Jun3dBoundingBox origin: minCornerF asJun3dPoint
		corner: maxCornerF asJun3dPoint</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id> <category>printing</category>

<body package="xGeo" selector="printOn:">printOn: aStream 
	aStream print: self class.
	aStream nextPut: $(.
	aStream cr.
	aStream print: minCorner.
	aStream cr.
	aStream print: maxCorner.
	aStream cr.
	aStream nextPut: $)</body>
</methods>

<methods>
<class-id>StCAD.StGeo.GEOBoundingBox</class-id> <category>accessing</category>

<body package="xGeo" selector="corner">corner
	^maxCorner</body>

<body package="xGeo" selector="extent">extent
	^maxCorner - minCorner</body>

<body package="xGeo" selector="maxCorner">maxCorner
	^maxCorner</body>

<body package="xGeo" selector="minCorner">minCorner
	^minCorner</body>

<body package="xGeo" selector="origin">origin
	^minCorner</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOParallelAxesJoint class</class-id> <category>accessing</category>

<body package="xGeo" selector="mbdClass">mbdClass
	^MbDParallelAxesJoint</body>

<body package="xGeo" selector="nameString">nameString
	^'ParallelAxesJoint'</body>
</methods>


<initialize>
<variable-id>StCAD.StGeo.GeometryAsTextParser.NameToGEOdict</variable-id>
</initialize>

<initialize>
<class-id>StCAD.StGeo.GeometryAsTextParser</class-id>
</initialize>


</st-source>
