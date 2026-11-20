<?xml version="1.0"?>

<st-source>
<time-stamp>From VisualWorks®, 7.5 of April 16, 2007 on November 17, 2026 at 4:51:58 pm</time-stamp>


<class>
<name>CADFunction</name>
<environment>StCAD</environment>
<super>StCAD.StMath.StMExpressionX</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>container </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDrawingPane</name>
<environment>StCAD</environment>
<super>Polymorphic.GFDrawingPane</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADDrawingPane</class-id>
<body>CADDrawingPane uses pixel coordinates consistently, unlike GFDrawingPane which uses a mix.

Instance Variables:
</body>
</comment>

<class>
<name>CADPolylineGO</name>
<environment>StCAD</environment>
<super>Polymorphic.GFPolylineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDependentLineGO</name>
<environment>StCAD</environment>
<super>Polymorphic.GFDependentLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMotionGO</name>
<environment>StCAD</environment>
<super>StCAD.CADDependentLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDoubleBufferingGraphicsDisplaySystem</name>
<environment>StCAD</environment>
<super>Polymorphic.GFDoubleBufferingGraphicsDisplaySystem</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>isOpenGL aOpenGLMedium aOpenGLContext aOpenGLSemaphore </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADLineGO</name>
<environment>StCAD</environment>
<super>Polymorphic.GFLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>Parser</name>
<environment>StCAD.POVRay</environment>
<super>Kernel.ExternalLanguageParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>prevMark geoRootItem template expressions </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Parser</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRectangleGO</name>
<environment>StCAD</environment>
<super>StCAD.CADPolylineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMotionOnJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMotionGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADTranslationalMotionGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMotionOnJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>Exception</name>
<environment>StCAD</environment>
<super>Core.Exception</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Exception</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>DXFPolylineGO</name>
<environment>StCAD</environment>
<super>StCAD.CADPolylineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>Parser</name>
<environment>StCAD.MOSES</environment>
<super>Kernel.ExternalLanguageParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoRootItem index </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Parser</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCreationTool</name>
<environment>StCAD</environment>
<super>Polymorphic.GFTool</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>className creationSelector </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADCreationTool</class-id>
<body>
	Description: 

	CADCreationTool is used to create CADGraphicObjects.

	Instance Variables:

	className - &lt;Symbol&gt; The symbol of the class to create
	creationSelector - &lt;Symbol&gt; The selector to send to the class</body>
</comment>

<class>
<name>BinaryObjectStorage</name>
<environment>StCAD</environment>
<super>Kernel.BinaryObjectStorage</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Binary Storage</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>StCAD_XYChartView</name>
<environment>UI</environment>
<super>UI.BG_XYChartView</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>controller isEqualScale </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StCAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADApp</name>
<environment>StCAD</environment>
<super>UI.ApplicationModel</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>adButton </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADEditor</name>
<environment>StCAD</environment>
<super>StCAD.CADApp</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>textCollector interface fileName isDirty cadView handle rDcursorPx selection treeView </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>Editor</name>
<environment>StCAD</environment>
<super>StCAD.CADEditor</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADEquationCurveGO</name>
<environment>StCAD</environment>
<super>StCAD.CADPolylineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSMEditor</name>
<environment>StCAD</environment>
<super>StCAD.CADEditor</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADSMEditor</class-id>
<body>This is a transition from freeCAD to CADSM. It is not a rewrite.
Subsequent version of CADSM will consist of a rewrite in Pollock.

The focus is to have OpenGL display and animation only. Solid Modeling will be in future versions of CADSM.</body>
</comment>

<class>
<name>CADGeneralMotionGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMotionGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>BOSSReader</name>
<environment>StCAD</environment>
<super>Kernel.BOSSReader</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Binary Storage</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADKineIJGO</name>
<environment>StCAD</environment>
<super>StCAD.CADDependentLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRobotAxisGO</name>
<environment>StCAD</environment>
<super>StCAD.CADKineIJGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPlot</name>
<environment>StCAD</environment>
<super>StCAD.CADApp</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoItem dataSeries plotView plotTypes </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFourierPlot</name>
<environment>StCAD</environment>
<super>StCAD.CADPlot</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>yType </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>StCAD_XYChartController</name>
<environment>UI</environment>
<super>UI.ControllerWithMenu</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>StCAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ForceTorqueItemGO</name>
<environment>StCAD</environment>
<super>StCAD.CADDependentLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ForceTorqueInLineGO</name>
<environment>StCAD</environment>
<super>StCAD.ForceTorqueItemGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADDependentLineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADConstantVelocityJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRevCylJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFixedJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADTranslationalJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADParallelGearJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCylSphJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRackPinJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPerpendicularJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADParallelAxesJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADAngleJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADNoRotationJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRotationalMotionGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMotionOnJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCVCVJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDialog</name>
<environment>StCAD</environment>
<super>UI.SimpleDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>bufferTrigger adButton </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADGravityDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>gXYZ gX gY gZ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSimulationDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>systemSolver errorTolPosKine errorTolAccKine iterMaxPosKine iterMaxAccKine tstart hmin hmax tend hout corAbsTol corRelTol intAbsTol intRelTol iterMaxDyn orderMax </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRotateMarkerDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>array axis theta </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADGearDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aGearJoint radiusI radiusJ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADExtrudedFeatureDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>feature zStart zEnd </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADScrewDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>screw pitch </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMarkerVelocityDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoItem vOfOx vOfOy vOfOz omeOfOx omeOfOy omeOfOz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>UserFunctionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cadItem eqnText units </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADXYZDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xyz x y z </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDistanceIJDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>distanceIJ aJoint </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCylSphDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDistanceIJDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRevCylDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDistanceIJDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartVelocityDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADMarkerVelocityDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>TranslationZDialog</name>
<environment>StCAD</environment>
<super>StCAD.UserFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADOffsetDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aInPlaneJoint offset </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADColorDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aJunColor color </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRackPinDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rackPin pitchRadius </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADLightingDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aLighting isOn aJunColorChoiceHSB </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADEllipseGO</name>
<environment>StCAD</environment>
<super>StCAD.CADPolylineGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADZoomInTool</name>
<environment>StCAD</environment>
<super>Polymorphic.GFTool</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>Parser</name>
<environment>StCAD.Sebert</environment>
<super>Kernel.ExternalLanguageParser</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoRootItem </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>Parser</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCartesianFrameDialog2</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>geoItem refFrame guideFrame rGfGx rGfGy rGfGz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFrameDirectionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADCartesianFrameDialog2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rfzptGx rfzptGy rfzptGz rfxptGx rfxptGy rfxptGz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartViaMarkerDirectionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameDirectionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartDirectionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameDirectionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFrameBryantAnglesDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADCartesianFrameDialog2</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>the1fx the2fy the3fz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRectangleDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xLength yLength </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPolylineDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>points selectedRow rowIndex </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADEllipseDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>xRadius yRadius </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMassMarkerBryantAnglesDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>mass aJppx aJppy aJppz density inputType </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartViaMarkerBryantAnglesDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMassMarkerDirectionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameDirectionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>mass aJppx aJppy aJppz density inputType </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSelectionTool</name>
<environment>StCAD</environment>
<super>Polymorphic.GFTool</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADSelectionTool</class-id>
<body>
	Description:

	CADSelectionTool is used to select, and manipulate graphic objects

</body>
</comment>

<class>
<name>CADInLineJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCylindricalJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADInLineJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPointInLineJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADInLineJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDrawing</name>
<environment>StCAD</environment>
<super>Polymorphic.GFDrawing</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartBryantAnglesDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCoordinateControl</name>
<environment>StCAD</environment>
<super>Polymorphic.GFCoordinateControl</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>drawing </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>JunMesaInterface</name>
<environment>Jun</environment>
<super>External.ExternalInterface</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports>
			Jun.JunMesaInterfaceDictionary.*
			</imports>
<category>Jun-OpenGL-Support</category>
<attributes>
<includeFiles></includeFiles>
<includeDirectories></includeDirectories>
<libraryFiles><item>libX11.so</item> <item>libXext.so</item> <item>libGL.so</item> <item>libGLU.so</item> <item>libX11.so.6</item> <item>libXext.so.6</item> <item>libGL.so.1</item> <item>libGLU.so.1</item></libraryFiles>
<libraryDirectories><item>.</item> <item>/usr/lib</item> <item>/usr/local/lib</item> <item>/usr/X11R6/lib</item></libraryDirectories>
<beVirtual type="eval">false</beVirtual>
<optimizationLevel type="sym">full</optimizationLevel>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADTextCollector</name>
<environment>StCAD</environment>
<super>StCAD.CADApp</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>textCollectorView </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADAnimation</name>
<environment>StCAD</environment>
<super>StCAD.CADApp</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cadInterface timeSeries animationData icurrent istart iend tcurrent tstart tend speed animationProcess </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADTrackHandle</name>
<environment>StCAD</environment>
<super>Polymorphic.GFTrackHandle</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>hotSpot </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADTrackHandle</class-id>
<body>Modified for 3D rotation and tilting.

Instance Variables:
change	&lt;Action&gt;	(change evaluateWithArguments: #(owner frozenOwner radialVector)) defines the action of the tracking the mouse.

hotSpot	&lt;Action&gt;	(hotSpot value: self) defines the hot spot for the handle interaction.</body>
</comment>

<class>
<name>CADSelectionTrackHandle</name>
<environment>StCAD</environment>
<super>StCAD.CADTrackHandle</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADIndexedTrackHandle</name>
<environment>StCAD</environment>
<super>StCAD.CADTrackHandle</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>index </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPaneController</name>
<environment>StCAD</environment>
<super>Polymorphic.GFPaneController</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADApp</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADRevoluteJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADAllowZRotationGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMotionOnJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPlotDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cadPlot xList yList </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>RotationZDialog</name>
<environment>StCAD</environment>
<super>StCAD.UserFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADAmbientLightingDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADLightingDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFourierTransformDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>istart iend limitOfStart limitOfEnd istartend </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMarkerDirectionDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameDirectionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADScrewJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDrawingInterface</name>
<environment>StCAD</environment>
<super>Polymorphic.GFDrawingInterface</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cadApp depthSortedGOsUnderCursor geoRootItem selectedGEOs worldFrame projectionFrame activeSketch mbdProcess </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<shared-variable>
<name>GEOtoCADdict</name>
<environment>StCAD.CADDrawingInterface</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<attributes>
<package>xCAD</package>
</attributes>
</shared-variable>

<shared-variable>
<name>YLabels</name>
<environment>StCAD.CADFourierPlot</environment>
<private>false</private>
<constant>false</constant>
<category>class data</category>
<initializer>CADFourierPlot initYLabels</initializer>
<attributes>
<package>xCAD</package>
</attributes>
</shared-variable>

<class>
<name>CADAngleDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aAngleJoint theIzJz </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADGearJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCVCVDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cvcv coeffRestitution </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADUniversalJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSphSphDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDistanceIJDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ForceTorqueGeneralGO</name>
<environment>StCAD</environment>
<super>StCAD.ForceTorqueItemGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ArrayedFunctionDialog</name>
<environment>StCAD</environment>
<super>StCAD.UserFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>editFunction function1 function2 function3 function4 function5 function6 markerk </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ForceTorqueInLineDialog</name>
<environment>StCAD</environment>
<super>StCAD.ArrayedFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>ForceTorqueGeneralDialog</name>
<environment>StCAD</environment>
<super>StCAD.ArrayedFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>GeneralMotionDialog</name>
<environment>StCAD</environment>
<super>StCAD.ArrayedFunctionDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>rot1 rot2 rot3 </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADInPlaneJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPlanarJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADInPlaneJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADLineInPlaneJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADInPlaneJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPointInPlaneJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADInPlaneJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADConnectionHandle</name>
<environment>StCAD</environment>
<super>Polymorphic.GFConnectionHandle</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>cadConnection </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CAD</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<comment>
<class-id>StCAD.CADConnectionHandle</class-id>
<body>My clarification

	locationGenerationAction - &lt;Action&gt; The action to be evaluated that produces a locator
		for the stop location of the connectionGO created by connectAction.  The action accepts two arguments, the graphic object, and the
		target point under the mouse point
</body>
</comment>

<class>
<name>CADSphSphJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSphericalJointGO</name>
<environment>StCAD</environment>
<super>StCAD.CADJointGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMarkerBryantAnglesDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameBryantAnglesDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADParallelGearDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>aParallelGearJoint ratio </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADGraphicObject</name>
<environment>StCAD</environment>
<super>Polymorphic.GFCompositeGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADLightingGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFaceGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADFrameGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>axisLength lineWidth </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<shared-variable>
<name>AxisLength</name>
<environment>StCAD.CADFrameGO</environment>
<private>false</private>
<constant>false</constant>
<category>As yet unclassified</category>
<initializer>0.2d</initializer>
<attributes>
<package>xCAD</package>
</attributes>
</shared-variable>

<class>
<name>CADWorldFrameGO</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADAssemblyGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSketchGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADNMTGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADSolidModelGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCurveMarkerGO</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADVectorGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPartGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMarkerGO</name>
<environment>StCAD</environment>
<super>StCAD.CADFrameGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>FrameGO</name>
<environment>StCAD.MOSES</environment>
<super>StCAD.CADMarkerGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>UI</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADGravityGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>FrameGO</name>
<environment>StCAD.PDMS</environment>
<super>StCAD.CADMarkerGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>UI</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>FrameGO</name>
<environment>StCAD.POVRay</environment>
<super>StCAD.CADMarkerGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>UI</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADPlaneGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADDXFBLOCKGO</name>
<environment>StCAD</environment>
<super>StCAD.CADGraphicObject</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADParallelLightingDialog</name>
<environment>StCAD</environment>
<super>StCAD.CADLightingDialog</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars>zDirX zDirY zDirZ </inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADDialog</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADMassMarkerGO</name>
<environment>StCAD</environment>
<super>StCAD.CADMarkerGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<class>
<name>CADCircleGO</name>
<environment>StCAD</environment>
<super>StCAD.CADEllipseGO</super>
<private>false</private>
<indexed-type>none</indexed-type>
<inst-vars></inst-vars>
<class-inst-vars></class-inst-vars>
<imports></imports>
<category>CADGraphicObject</category>
<attributes>
<package>xCAD</package>
</attributes>
</class>

<methods>
<class-id>Graphics.GraphicsContext</class-id> <category>CAD</category>

<body package="xCAD" selector="centerHandleAt:sizeInPixel:">centerHandleAt: location sizeInPixel: sizeInPixel 
	"location is in Drawing coordinates."

	self setFill ifTrue: [self basicDisplayRectangleOrigin: (self scalePoint: location)
				- (sizeInPixel // 2) extent: sizeInPixel].
	self setFore ifTrue: [self basicDisplayRectangularBorderOrigin: (self scalePoint: location)
				- (sizeInPixel // 2) extent: sizeInPixel]</body>
</methods>


<methods>
<class-id>Graphics.Rectangle</class-id> <category>CAD</category>

<body package="xCAD" selector="enlargeLowerLeft">enlargeLowerLeft
	| extent |
	extent := self extent.
	origin := origin - (extent x @ 0).
	corner := corner + (0 @ extent y)</body>

<body package="xCAD" selector="enlargeLowerRight">enlargeLowerRight
	| extent |
	extent := self extent.
	origin := origin copy.
	corner := corner + extent</body>

<body package="xCAD" selector="enlargeUpperLeft">enlargeUpperLeft
	| extent |
	extent := self extent.
	origin := origin - extent.
	corner := corner copy</body>

<body package="xCAD" selector="enlargeUpperRight">enlargeUpperRight
	| extent |
	extent := self extent.
	origin := origin - (0 @ extent y).
	corner := corner + (extent x @ 0)</body>

<body package="xCAD" selector="expandToBound:">expandToBound: aPointOrRect 
	aPointOrRect fitSelfInRect: self</body>

<body package="xCAD" selector="fitSelfInRect:">fitSelfInRect: aBoundingRect 
	self isDefined 
		ifTrue: 
			[aBoundingRect isDefined 
				ifTrue: 
					[aBoundingRect origin: (origin min: aBoundingRect origin)
						corner: (corner max: aBoundingRect corner)]
				ifFalse: [aBoundingRect origin: origin copy corner: corner copy]]</body>

<body package="xCAD" selector="isDefined">isDefined
	^origin x isReal</body>

<body package="xCAD" selector="quadrupleToContain:">quadrupleToContain: aRectangle 
	"Quadruple, if necessary, repeatedly, to contain aRectangle."

	| selfCenter rectCenter |
	(self contains: aRectangle)
		ifFalse: 
			[selfCenter := self center.
			rectCenter := aRectangle center.
			rectCenter x &lt;= selfCenter x
				ifTrue: [rectCenter y &lt;= selfCenter y
						ifTrue: [self enlargeUpperLeft]
						ifFalse: [self enlargeLowerLeft]]
				ifFalse: [rectCenter y &lt;= selfCenter y
						ifTrue: [self enlargeUpperRight]
						ifFalse: [self enlargeLowerRight]].
			self quadrupleToContain: aRectangle]</body>
</methods>


<methods>
<class-id>StCAD.CADFunction</class-id> <category>accessing</category>

<body package="xCAD" selector="aSup:">aSup: aaSup 
	container := aaSup.
	^aaSup</body>

<body package="xCAD" selector="dimension">dimension
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.CADFunction</class-id> <category>comparing</category>

<body package="xCAD" selector="=">= anObject 
	^self == anObject</body>
</methods>

<methods>
<class-id>StCAD.CADFunction</class-id> <category>copying</category>

<body package="xCAD" selector="copy">copy
	"A CADFunction is immutable so it is ok to reuse."
	"Do nothing."
</body>
</methods>

<methods>
<class-id>StCAD.CADFunction</class-id> <category>evaluating</category>

<body package="xCAD" selector="expandUntil:">expandUntil: set 
	"Do nothing."
</body>

<body package="xCAD" selector="simplifyUntil:">simplifyUntil: set 
	"Do nothing."
</body>
</methods>


<methods>
<class-id>StCAD.CADDrawingPane</class-id> <category>accessing</category>

<body package="xCAD" selector="aParallelCameraWithBounds:">aParallelCameraWithBounds: aRect 
	^model aParallelCameraWithBounds: aRect</body>

<body package="xCAD" selector="aPerspectiveCameraWithBounds:">aPerspectiveCameraWithBounds: aRect 
	^model aPerspectiveCameraWithBounds: aRect</body>

<body package="xCAD" selector="appWindowToOriginOffset">appWindowToOriginOffset
	^self localPointToGlobal: self bounds origin</body>

<body package="xCAD" selector="backColor">backColor
	^SymbolicPaint inactiveBackground</body>

<body package="xCAD" selector="button1DoubleClick:">button1DoubleClick: rSpPx 
	displaySystem interface button1DoubleClick: rSpPx</body>

<body package="xCAD" selector="button1Down:">button1Down: rSpPx 
	displaySystem button1Down: rSpPx</body>

<body package="xCAD" selector="button2Down:">button2Down: rSpPx 
	displaySystem button2Down: rSpPx</body>

<body package="xCAD" selector="cachedBitmap">cachedBitmap
	displaySystem isNil ifTrue: [self createBitmap].
	^displaySystem</body>

<body package="xCAD" selector="defaultControllerClass">defaultControllerClass
	^CADPaneController</body>

<body package="xCAD" selector="display:">display: invalidRectangle 
	"Rectangle is converted from Pixel coordinates to Drawing coordinates."
	"	Transcript cr; show: 'CADDrawingPane&gt;display:'."

	displaySystem displayViewRectangle: (self unscaleRectangle: invalidRectangle)</body>

<body package="xCAD" selector="displayOn1:">displayOn1: aGraphicsContext 
	"Modified to accept arbitrary location of drawing coordinates 
	origin."
	"	Transcript cr; show: 'CADDrawingPane&gt;displayOn:'."

	aGraphicsContext translateBy: displaySystem interface drawing cornerToOriginOffset.
	self display: aGraphicsContext clippingBounds</body>

<body package="xCAD" selector="displaySystem:">displaySystem: aDisplaySystem 
	displaySystem := aDisplaySystem</body>

<body package="xCAD" selector="drawingRect">drawingRect
	^model drawingRect</body>

<body package="xCAD" selector="initialize">initialize
	scrollPoint := 8 @ 8.
	pagePoint := 64 @ 64</body>

<body package="xCAD" selector="preferredBounds">preferredBounds
	displaySystem isNil ifTrue: [^super preferredBounds].
	^self drawingRect</body>

<body package="xCAD" selector="rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels">rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels
	"ScrollWrapper origin is the same as the Drawing origin."

	| scrollWrapper |
	scrollWrapper := self container.
	^scrollWrapper translation</body>

<body package="xCAD" selector="rSsliderPx">rSsliderPx
	"Container of DrawingPane is aScrollingWrapper."
	"Displacement from ScrollArea origin to current position of slider 
	in pixel coordinates."

	^self container scrollOffset</body>

<body package="xCAD" selector="rSsliderPx1">rSsliderPx1
	"Container of DrawingPane is aScrollingWrapper."
	"Displacement from ScrollArea origin to current position of slider in pixel coordinates."

	^self container translation negated</body>

<body package="xCAD" selector="scaleRectangle:">scaleRectangle: rect 
	"Modified to account for flipping of y axis."

	| scale |
	self scaling ifFalse: [^rect].
	scale := self scale.
	^Rectangle vertex: rect origin * scale vertex: rect extent * scale</body>

<body package="xCAD" selector="scaling">scaling
	^false</body>

<body package="xCAD" selector="scrollTopCorner:">scrollTopCorner: aPoint 
	self container scrollBy: aPoint</body>

<body package="xCAD" selector="sliderTranslation">sliderTranslation
	"Container of DrawingPane is aScrollingWrapper."
	"Slider translation is the displacement from origin to current position of slider in pixel coordinates."

	^self container translation negated</body>

<body package="xCAD" selector="unscaleRectangle:">unscaleRectangle: rect 
	"Copyright (C) 1993-1996 Polymorphic Software, Inc. All Rights Reserved"
	"Modified to account for flipping of y axis."

	| scale |
	self scaling ifFalse: [^rect].
	scale := self scale.
	^Rectangle vertex: rect origin / scale vertex: rect corner / scale</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingPane</class-id> <category>evaluating</category>

<body package="xCAD" selector="assert:do:ensure:">assert: assertBlock do: doBlock ensure: ensureBlock 
	assertBlock value.
	[doBlock value] ensure: [ensureBlock value]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingPane</class-id> <category>As yet unclassified</category>

<body package="xCAD" selector="createBitmap">createBitmap
	displaySystem := CADSM.UI.OpenGLRetainedMedium extent: self bounds extent.
	displaySystem setBackground: self lookPreferences backgroundColor.
	^displaySystem</body>

<body package="xCAD" selector="renderOn:">renderOn: aRenderingContext 
	self model renderOn: aRenderingContext</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingPane</class-id> <category>displaying</category>

<body package="xCAD" selector="displayOn:">displayOn: aGraphicsContext 
	"Modified to accept arbitrary location of drawing coordinates 
	origin."

	self display: aGraphicsContext clippingBounds</body>

<body package="xCAD" selector="useOpenGL">useOpenGL
	displaySystem := nil</body>

<body package="xCAD" selector="useOpenGL1">useOpenGL1
	displaySystem := CADSM.UI.OpenGLRetainedMedium extent: self bounds extent.
	displaySystem setBackground: self lookPreferences backgroundColor</body>
</methods>


<methods>
<class-id>StCAD.CADDoubleBufferingGraphicsDisplaySystem</class-id> <category>calc</category>

<body package="xCAD" selector="cursorPointSnapped:limit:">cursorPointSnapped: snap limit: limit 
	^interface
		snaprDpPx: mousePoint
		if: snap
		limit: limit</body>

<body package="xCAD" selector="display1:">display1: clipRect 
	"Modified to accept arbitrary location of drawing coordinates origin."
	"clipRect is in Drawing coordinates."

	| sPen origin extent adRect |
	displayPane topComponent == nil ifTrue: [^self].
	(sPen := scratch pen) nonScaledTranslation: interface drawing rSDPx - displayPane rSsliderPx.
	origin := clipRect origin.
	extent := clipRect extent.
	sPen clippingRectangle: (adRect := origin extent: extent).
	sPen
		gfFillOrigin: origin
		extent: extent
		color: displayPane backColor.
	interface drawing display: adRect with: sPen.
	self updateDisplayPaneOrigin: origin extent: extent.
	interface showHandles</body>

<body package="xCAD" selector="displayAll">displayAll
	"	Transcript cr; show: 'CADDoubleBufferingGraphicsDisplaySystem&gt;displayAll'."

	self display: self drawingRect</body>

<body package="xCAD" selector="displayHandles1:">displayHandles1: handles 
	"Modified to accept arbitrary location of drawing coordinates origin."
	"	Transcript cr; show: 'CADDoubleBufferingGraphicsDisplaySystem&gt;displayHandles:'."

	pen == nil ifTrue: [^self].
	pen nonScaledTranslation: displayPane appWindowToOriginOffset + interface drawing rSDPx - displayPane rSsliderPx.
	pen nonScalingClippingRectangle: (displayPane bounds translatedBy: interface drawing rSDPx negated).
	handles do: [:each | each displayWith: pen]</body>

<body package="xCAD" selector="displayHandles:">displayHandles: handles 
	"Modified to accept arbitrary location of drawing coordinates 
	origin."
	"	Transcript cr; show: 
	'CADDoubleBufferingGraphicsDisplaySystem&gt;displayHandles:'."

	| rAppWindowToTopLeftOfPanePixel |
	pen == nil ifTrue: [^self].
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel + self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: displayPane bounds.
	handles do: [:each | each displayWith: pen]</body>

<body package="xCAD" selector="displayViewRectangle:">displayViewRectangle: aRect 
	| hHandles adjustedRect |
	pen == nil
		ifTrue: 
			[displayPane initGraphics.
			self newScratchBitmap: displayPane clippingBox extent].
	adjustedRect := aRect.
	hHandles := interface handlesToDisplayInRect: adjustedRect.
	self damageRegion: (displayPane pen unscaleRectangle: adjustedRect).
	self repairDamage.
	self displayHandles: hHandles</body>

<body package="xCAD" selector="drawingRect">drawingRect
	^interface drawingRect</body>

<body package="xCAD" selector="projectAndAnimateFrame">projectAndAnimateFrame
	isOpenGL 
		ifTrue: [self displayOpenGLRectangle: displayPane bounds]
		ifFalse: [self projectAndAnimateFrameBasic]</body>

<body package="xCAD" selector="projectAndAnimateFrame1">projectAndAnimateFrame1
	"Modified to accept arbitrary location of drawing coordinates origin."

	| sPen origin extent |
	displayPane topComponent == nil ifTrue: [^self].
	(sPen := scratch pen) nonScaledTranslation: interface drawing rSDPx - displayPane rSsliderPx.
	origin := displayPane rSsliderPx - interface drawing rSDPx.
	extent := displayPane clippingBox extent.
	sPen clippingRectangle: (origin extent: extent).
	sPen
		gfFillOrigin: origin
		extent: extent
		color: displayPane backColor.
	interface drawing projectOn: interface projectionFrame animateWith: sPen.
	self updateDisplayPaneOrigin: origin extent: extent.
	interface showHandles</body>

<body package="xCAD" selector="projectAndAnimateFrameBasic">projectAndAnimateFrameBasic
	"Modified to accept arbitrary location of drawing coordinates 
	origin."

	| sPen clippingBox origin extent |
	displayPane topComponent == nil ifTrue: [^self].
	(sPen := scratch pen) nonScaledTranslation: self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	clippingBox := displayPane clippingBox.
	origin := clippingBox origin.
	extent := clippingBox extent.
	sPen clippingRectangle: displayPane clippingBox.
	sPen
		gfFillOrigin: origin
		extent: extent
		color: displayPane backColor.
	interface drawing projectOn: interface projectionFrame animateWith: sPen.
	self updateDisplayPaneOrigin: origin extent: extent.
	interface showHandles</body>

<body package="xCAD" selector="repairDamage">repairDamage
	"	Transcript show: thisContext printStack."

"	Transcript cr; show: Time millisecondClockValue printString."
	damagedRegion valid ifFalse: [^self].
"	Transcript show: damagedRegion printString."
	self display: damagedRegion.
	damagedRegion invalidate</body>

<body package="xCAD" selector="sizingFrom:to:">sizingFrom: oldPoint to: newPoint 
	"Points are in Screen coordinates."

	| scrollX scrollY y x maxPoint |
	self updateVisibleArea.
	((visibleArea containsPoint: newPoint)
		or: [self drawingRect extent &lt; newPoint])
		ifTrue: [^self].
	maxPoint := newPoint min: self drawingRect extent.
	scrollX := scrollY := 0.
	maxPoint y &lt; (y := visibleArea top)
		ifTrue: [scrollY := maxPoint y - y]
		ifFalse: [maxPoint y &gt; (y := visibleArea bottom) ifTrue: [scrollY := maxPoint y - y]].
	maxPoint x &lt; (x := visibleArea left)
		ifTrue: [scrollX := maxPoint x - x]
		ifFalse: [maxPoint x &gt; (x := visibleArea right) ifTrue: [scrollX := maxPoint x - x]].
	self scrollTopCorner: scrollX @ scrollY</body>

<body package="xCAD" selector="trackMouse:uponRelease:until:scroll:preScrollDo:snapToGrid:limit1:">trackMouse: trackBlock uponRelease: releaseBlock until: stopBlock scroll: scroll preScrollDo: preScrollBlock snapToGrid: snap limit1: limit 
	"The central mouse tracking routine. 
	
	Track the mouse point, evaluating the trackBlock for every point. 
	The mouse is tracked until the stopBlock evaluates true. Upon 
	release of the mouse button, the releaseBlock is evaluated. 
	The display is scrolled to accomidate the tracking if scroll is true. 
	If scrolling is enabled, the preScrollBlock is evaluated before 
	scrolling 
	the display with the previous point tracked as the argument. 
	The mouse point is snapped to the drawing grid if snap is true. 
	The mouse points tracked are limited to the extent of the drawing 
	if limit is true. 
	"

	| oldPoint redButtonWasDown |
	oldPoint := nil.
	redButtonWasDown := false.
	(displayPane controller) checkAndResetDoubleClick; deactivateControlLoop.
	interface hideHandlesWhile: [
		[| sensor pt |
		sensor := displayPane controller sensor.
		(pt := sensor mousePoint) ~= oldPoint
			ifTrue: 
				[scroll
					ifTrue: 
						[oldPoint == nil ifFalse: [preScrollBlock == nil ifFalse: [preScrollBlock value: oldPoint]].
						self sizingFrom: oldPoint to: pt].
				self
					transformPoint: pt
					snapToGrid: snap
					limit: limit.
				trackBlock value: mousePoint].
		(redButtonWasDown and: [sensor redButtonPressed not])
			ifTrue: [releaseBlock == nil ifFalse: [releaseBlock value]].
		oldPoint := mousePoint.
		redButtonWasDown := sensor redButtonPressed.
		stopBlock value] whileFalse].
	displayPane controller activateControlLoop</body>

<body package="xCAD" selector="trackMouse:uponRelease:until:scroll:preScrollDo:snapToGrid:limit:">trackMouse: trackBlock uponRelease: releaseBlock until: stopBlock scroll: scroll preScrollDo: preScrollBlock snapToGrid: snap limit: limit 
	"The central mouse tracking routine. 
	
	Track the mouse point, evaluating the trackBlock for every point. 
	The mouse is tracked until the stopBlock evaluates true. Upon 
	release of the mouse button, the releaseBlock is evaluated. 
	The display is scrolled to accomidate the tracking if scroll is true. 
	If scrolling is enabled, the preScrollBlock is evaluated before 
	scrolling 
	the display with the previous point tracked as the argument. 
	The mouse point is snapped to the drawing grid if snap is true. 
	The mouse points tracked are limited to the extent of the drawing 
	if limit is true. 
	"

	| oldPoint redButtonWasDown |
	oldPoint := nil.
	redButtonWasDown := false.
	(displayPane controller) checkAndResetDoubleClick; deactivateControlLoop.
	interface repairDamage.	"
	This prevents moving some thing during selection."
	(Delay forMilliseconds: 400) wait.
	interface hideHandlesWhile: [[stopBlock value]
			whileFalse: 
				[| sensor pt |
				sensor := displayPane controller sensor.
				(pt := sensor mousePoint) ~= oldPoint
					ifTrue: 
						[scroll
							ifTrue: 
								[oldPoint == nil ifFalse: [preScrollBlock == nil ifFalse: [preScrollBlock value: oldPoint]].
								self sizingFrom: oldPoint to: pt].
						self
							transformPoint: pt
							snapToGrid: snap
							limit: limit.
						trackBlock value: mousePoint].
				(redButtonWasDown and: [sensor redButtonPressed not])
					ifTrue: [releaseBlock == nil ifFalse: [releaseBlock value]].
				oldPoint := mousePoint.
				redButtonWasDown := sensor redButtonPressed]].
	displayPane controller activateControlLoop</body>

<body package="xCAD" selector="transformPoint:snapToGrid:limit:">transformPoint: rDpPx snapToGrid: snap limit: limit 
	^interface
		snaprDpPx: rDpPx
		if: snap
		limit: limit</body>

<body package="xCAD" selector="updateDisplayPaneOrigin2:extent:">updateDisplayPaneOrigin2: origin extent: extent 
	"Modified to accept arbitrary location of drawing coordinates 
	origin."
	""

	| sPen damagedRect paneRect intersectRect |
	sPen := scratch pen.
	pen nonScaledTranslation: displayPane appWindowToOriginOffset + interface drawing rSDPx - displayPane rSsliderPx.
	paneRect := displayPane rSsliderPx - interface drawing rSDPx extent: displayPane clippingBox extent.
	pen nonScalingClippingRectangle: paneRect.
	damagedRect := origin extent: extent.
	intersectRect := damagedRect intersect: paneRect.
	pen
		fastCopyRectangularAreaOrigin: (sPen scalePoint: intersectRect origin)
		extent: (sPen scalePointFloor: intersectRect extent)
		from: sPen</body>

<body package="xCAD" selector="updateDisplayPaneOrigin:extent1:">updateDisplayPaneOrigin: origin extent1: extent 
	"Modified to accept arbitrary location of drawing coordinates origin."
	""

	| sPen damagedRect paneRect intersectRect |
	sPen := scratch pen.
	pen nonScaledTranslation: displayPane appWindowToOriginOffset + interface drawing rSDPx - displayPane rSsliderPx.
	pen nonScalingClippingRectangle: (displayPane bounds translatedBy: interface drawing rSDPx negated).
	damagedRect := origin extent: extent.
	paneRect := displayPane rSsliderPx - interface drawing rSDPx extent: displayPane clippingBox extent.
	intersectRect := damagedRect intersect: paneRect.
	pen
		fastCopyRectangularAreaOrigin: (sPen scalePoint: intersectRect origin)
		extent: (sPen scalePointFloor: intersectRect extent)
		from: sPen</body>

<body package="xCAD" selector="updateDisplayPaneOrigin:extent:">updateDisplayPaneOrigin: origin extent: extent 
	"intersectRect should not be needed. But Linux does not clip 
	properly. So we do it ourselves."

	| damagedRect paneRect sPen rAppWindowToTopLeftOfPanePixel intersectRect |
	damagedRect := origin extent: extent.
	paneRect := displayPane bounds.
	sPen := scratch pen.
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel + self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: paneRect.
	intersectRect := damagedRect intersect: paneRect.
	pen
		fastCopyRectangularAreaOrigin: (sPen scalePoint: intersectRect origin)
		extent: (sPen scalePointFloor: intersectRect extent)
		from: sPen</body>

<body package="xCAD" selector="workPen">workPen
	scratch isNil ifTrue: [self newScratchBitmap: 100 @ 100].
	^scratch pen</body>
</methods>

<methods>
<class-id>StCAD.CADDoubleBufferingGraphicsDisplaySystem</class-id> <category>accessing</category>

<body package="xCAD" selector="aOpenGLContext">aOpenGLContext
	^aOpenGLContext</body>

<body package="xCAD" selector="aOpenGLContext:">aOpenGLContext: anObject
	^aOpenGLContext := anObject</body>

<body package="xCAD" selector="button1Down:">button1Down: rSpPx 
	interface button1Down: rSpPx</body>

<body package="xCAD" selector="button2Down:">button2Down: rSpPx 
	interface button2Down: rSpPx</body>

<body package="xCAD" selector="damageRegion:">damageRegion: aRectangle 
	| limitRect damagedRect |
	limitRect := -32768 @ -32768 corner: 32767 @ 32767.
	damagedRect := aRectangle intersect: limitRect.
	damagedRegion valid ifFalse: [damagedRegion initializeFrom: damagedRect]
		ifTrue: [damagedRegion mergeWith: damagedRect]</body>

<body package="xCAD" selector="interface:">interface: aInterface 
	interface := aInterface</body>

<body package="xCAD" selector="isOpenGL">isOpenGL
	^isOpenGL</body>

<body package="xCAD" selector="isOpenGL:">isOpenGL: anObject
	isOpenGL := anObject</body>

<body package="xCAD" selector="mousePoint:">mousePoint: rDpPx 
	mousePoint := rDpPx</body>

<body package="xCAD" selector="rDcursorPx">rDcursorPx
	^mousePoint</body>

<body package="xCAD" selector="rDcursorPx:">rDcursorPx: rDpPx 
	mousePoint := rDpPx</body>

<body package="xCAD" selector="rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels">rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels
	"Displacement from Drawing origin to the top left corner of visible 
	window of drawing, in the usual pixel coordinates."

	^displayPane rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels</body>

<body package="xCAD" selector="rTopLeftOfDrawingToDrawingOriginInPixels">rTopLeftOfDrawingToDrawingOriginInPixels
	^interface rTopLeftOfDrawingToDrawingOriginInPixels</body>
</methods>

<methods>
<class-id>StCAD.CADDoubleBufferingGraphicsDisplaySystem</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	displayPane := CADDrawingPane new.
	displayPane displaySystem: self.
	damagedRegion := GFDamagedRegion origin: 0 @ 0 corner: 0 @ 0.
	mousePoint := 0 @ 0.
	hostActions := OrderedCollection new.
	minFactor := 1 @ 1.
	self newScratchBitmap: 100 @ 100.
	isOpenGL := true.
	aOpenGLSemaphore := Semaphore forMutualExclusion</body>
</methods>

<methods>
<class-id>StCAD.CADDoubleBufferingGraphicsDisplaySystem</class-id> <category>evaluating</category>

<body package="xCAD" selector="assert:do:ensure:">assert: assertBlock do: doBlock ensure: ensureBlock 
	assertBlock value.
	[doBlock value] ensure: [ensureBlock value]</body>
</methods>

<methods>
<class-id>StCAD.CADDoubleBufferingGraphicsDisplaySystem</class-id> <category>displaying</category>

<body package="xCAD" selector="display:">display: clipRect 
	isOpenGL 
		ifTrue: [self displayOpenGLRectangle: clipRect]
		ifFalse: [self displayBasic: clipRect]</body>

<body package="xCAD" selector="displayBasic:">displayBasic: clipRect 
	"Modified to accept arbitrary location of drawing coordinates 
	origin."
	"clipRect is in Drawing coordinates."

	| sPen origin extent adRect |
	displayPane topComponent == nil ifTrue: [^self].
	(sPen := scratch pen) nonScaledTranslation: self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	origin := clipRect origin.
	extent := clipRect extent.
	sPen clippingRectangle: (adRect := origin extent: extent).
	sPen
		gfFillOrigin: origin
		extent: extent
		color: displayPane backColor.
	interface drawing display: adRect with: sPen.
	self updateDisplayPaneOrigin: origin extent: extent.
	interface showHandles</body>

<body package="xCAD" selector="displayOpenGLRectangle1:">displayOpenGLRectangle1: aRect 
	| rAppWindowToTopLeftOfPanePixel clippingBounds newMediumBlock aCamera aOpenGLBounds |
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel 
				+ self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: (aRect intersect: displayPane bounds).
	clippingBounds := pen clippingBounds.
	clippingBounds extent &gt; 0 
		ifTrue: 
			[newMediumBlock := 
					[aOpenGLMedium := CADSM.UI.OpenGLRetainedMedium 
								extent: clippingBounds extent.
					aOpenGLMedium setBackground: displayPane lookPreferences backgroundColor].
			aOpenGLMedium ifNil: newMediumBlock.
			aOpenGLSemaphore critical: 
					[self 
						assert: 
							[clippingBounds extent ~= aOpenGLMedium extent ifTrue: newMediumBlock.
							aCamera := interface aParallelCameraWithBounds: clippingBounds.
							aCamera smoothShading.
							aOpenGLContext := aCamera aRenderingContextOn: aOpenGLMedium]
						do: 
							[interface renderOn: aOpenGLContext.
							aOpenGLContext flush]
						ensure: [aOpenGLContext release].
					pen translateBy: clippingBounds origin.
					aOpenGLBounds := pen clippingBounds.
					aOpenGLMedium 
						displayOn: pen
						at: aOpenGLBounds origin
						bounds: aOpenGLBounds.
					pen translateBy: clippingBounds origin negated].
			interface showHandles]</body>

<body package="xCAD" selector="displayOpenGLRectangle2:">displayOpenGLRectangle2: aRect 
	| rAppWindowToTopLeftOfPanePixel clippingBounds newMediumBlock aCamera listID aOpenGLBounds |
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel 
				+ self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: (aRect intersect: displayPane bounds).
	clippingBounds := pen clippingBounds.
	clippingBounds extent &gt; 0 
		ifTrue: 
			[newMediumBlock := 
					[aOpenGLMedium := CADSM.UI.OpenGLRetainedMedium 
								extent: clippingBounds extent.
					aOpenGLMedium setBackground: displayPane lookPreferences backgroundColor].
			aOpenGLMedium ifNil: newMediumBlock.
			aOpenGLSemaphore critical: 
					[self 
						assert: 
							[clippingBounds extent ~= aOpenGLMedium extent ifTrue: newMediumBlock.
							aCamera := interface aParallelCameraWithBounds: clippingBounds.
							aCamera smoothShading.
							aOpenGLContext := aCamera aRenderingContextOn: aOpenGLMedium]
						do: 
							["Use display List to overcome bug in OpenGL on Win2k and WinXP."

							listID := aOpenGLContext 
										createDisplayList: [interface renderOn: aOpenGLContext]
										displayImmediately: false.
							aOpenGLContext callDisplayList: listID.
							aOpenGLContext removeDisplayList: listID.
							aOpenGLContext flush]
						ensure: [aOpenGLContext release].
					pen translateBy: clippingBounds origin.
					aOpenGLBounds := pen clippingBounds.
					aOpenGLMedium 
						displayOn: pen
						at: aOpenGLBounds origin
						bounds: aOpenGLBounds.
					pen translateBy: clippingBounds origin negated].
			interface showHandles]</body>

<body package="xCAD" selector="displayOpenGLRectangle3:">displayOpenGLRectangle3: aRect 
	| rAppWindowToTopLeftOfPanePixel clippingBounds newMediumBlock aCamera aOpenGLBounds |
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel 
				+ self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: (aRect intersect: displayPane bounds).
	clippingBounds := pen clippingBounds.
	clippingBounds extent &gt; 0 
		ifTrue: 
			[newMediumBlock := 
					[aOpenGLMedium := CADSM.UI.OpenGLRetainedMedium extent: 800 @ 800.
					aOpenGLMedium setBackground: displayPane lookPreferences backgroundColor].
			aOpenGLMedium ifNil: newMediumBlock.
			aOpenGLSemaphore critical: 
					[self 
						assert: 
							[clippingBounds extent ~= aOpenGLMedium extent ifTrue: newMediumBlock.
							aCamera := interface aParallelCameraWithBounds: clippingBounds.
							aCamera smoothShading.
							aOpenGLContext := aCamera aRenderingContextOn: aOpenGLMedium.
							aOpenGLContext viewport: (0 @ 0 extent: clippingBounds extent)]
						do: 
							[interface renderOn: aOpenGLContext.
							aOpenGLContext flush]
						ensure: [aOpenGLContext release].
					pen translateBy: clippingBounds origin.
					aOpenGLBounds := pen clippingBounds.
					aOpenGLMedium 
						displayOn: pen
						at: aOpenGLBounds origin
						bounds: aOpenGLBounds.
					pen translateBy: clippingBounds origin negated].
			interface showHandles]</body>

<body package="xCAD" selector="displayOpenGLRectangle4:">displayOpenGLRectangle4: aRect 
	| rAppWindowToTopLeftOfPanePixel clippingBounds clipExtent block aCamera newExtent mediumExtent aOpenGLBounds |
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel 
				+ self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: (aRect intersect: displayPane bounds).
	clippingBounds := pen clippingBounds.
	clipExtent := clippingBounds extent.
	clipExtent &gt; 0 
		ifTrue: 
			[aOpenGLSemaphore critical: 
					[self 
						assert: 
							[block := 
									[:extent | 
									aOpenGLMedium := CADSM.UI.OpenGLRetainedMedium extent: extent.
									aOpenGLMedium setBackground: displayPane lookPreferences backgroundColor.
									aCamera := interface aParallelCameraWithBounds: clippingBounds.
									aOpenGLContext := aCamera aRenderingContextOn: aOpenGLMedium].
							aOpenGLMedium ifNil: 
									[newExtent := 800 @ 600.
									block value: newExtent].
							mediumExtent := aOpenGLMedium extent.
							clipExtent &gt; mediumExtent 
								ifTrue: 
									[aOpenGLMedium releaseMedium.
									aOpenGLContext release.
									newExtent := (clipExtent x max: mediumExtent x) 
												@ (clipExtent y max: mediumExtent y).
									block value: newExtent].
							aOpenGLContext initializeContext.
							aOpenGLContext clear.
							aCamera := interface aParallelCameraWithBounds: clippingBounds.
							aCamera smoothShading.
							aOpenGLContext obeyParallelCamera: aCamera.
							aOpenGLContext viewport: (0 @ 0 extent: clipExtent)]
						do: 
							[interface renderOn: aOpenGLContext.
							aOpenGLContext flush]
						ensure: [aOpenGLContext deactivate].
					pen translateBy: clippingBounds origin.
					aOpenGLBounds := pen clippingBounds.
					aOpenGLMedium 
						displayOn: pen
						at: aOpenGLBounds origin
						bounds: aOpenGLBounds.
					pen translateBy: clippingBounds origin negated].
			interface showHandles]</body>

<body package="xCAD" selector="displayOpenGLRectangle:">displayOpenGLRectangle: aRect 
	| rAppWindowToTopLeftOfPanePixel clippingBounds clipExtent block aCamera newExtent mediumExtent aOpenGLBounds |
	rAppWindowToTopLeftOfPanePixel := displayPane appWindowToOriginOffset.
	pen nonScaledTranslation: rAppWindowToTopLeftOfPanePixel 
				+ self rDrawingOriginToTopLeftOfDisplayedAreaOfDrawingInPixels.
	pen nonScalingClippingRectangle: (aRect intersect: displayPane bounds).
	clippingBounds := pen clippingBounds.
	clipExtent := clippingBounds extent.
	clipExtent &gt; 0 
		ifTrue: 
			[aOpenGLSemaphore critical: 
					[self 
						assert: 
							[block := 
									[:extent | 
									aOpenGLMedium := CADSM.UI.OpenGLRetainedMedium extent: extent.
									aOpenGLMedium setBackground: displayPane lookPreferences backgroundColor.
									aCamera := interface aParallelCameraWithBounds: clippingBounds.
									aOpenGLContext := aCamera aRenderingContextOn: aOpenGLMedium].
							aOpenGLMedium ifNil: 
									[newExtent := 800 @ 600.
									block value: newExtent].
							mediumExtent := aOpenGLMedium extent.
							(clipExtent x &gt; mediumExtent x or: [clipExtent y &gt; mediumExtent y]) 
								ifTrue: 
									[aOpenGLMedium releaseMedium.
									aOpenGLContext release.
									interface removeDisplayList.
									newExtent := (clipExtent x max: mediumExtent x) 
												@ (clipExtent y max: mediumExtent y).
									block value: newExtent].
							aOpenGLContext initializeContext.
							aOpenGLContext clear.
							aCamera := interface aParallelCameraWithBounds: clippingBounds.
							aCamera smoothShading.
							aOpenGLContext obeyParallelCamera: aCamera.
							aOpenGLContext viewport: (0 @ 0 extent: clipExtent)]
						do: 
							[interface renderOn: aOpenGLContext.
							aOpenGLContext flush]
						ensure: [aOpenGLContext deactivate].
					pen translateBy: clippingBounds origin.
					aOpenGLBounds := pen clippingBounds.
					aOpenGLMedium 
						displayOn: pen
						at: aOpenGLBounds origin
						bounds: aOpenGLBounds.
					pen translateBy: clippingBounds origin negated].
			interface showHandles]</body>
</methods>


<methods>
<class-id>Jun.JunWglInterface class</class-id> <category>CAD</category>

<body package="xCAD" selector="libraryFilesSearchSignals">libraryFilesSearchSignals
	"Answer a SignalCollection used to handle exceptions raised when scanning for library
	 files. The signals answered by this method will result in those signals being ignored by
	 the library search machinery. Clients should not answer signals they wish to receive."

	^ExternalLibraryHolder libraryNotFoundSignal</body>
</methods>


<methods>
<class-id>StCAD.POVRay.Parser</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initScanner">initScanner
	super initScanner.
	typeTable at: $" asInteger put: #DoubleQuote.
	typeTable at: $$ asInteger put: #Dollar.	"dollar sign"
	typeTable at: $' asInteger put: #SingleQuote.
	template := WriteStream on: (String new: 1000).
	expressions := OrderedCollection new</body>
</methods>

<methods>
<class-id>StCAD.POVRay.Parser</class-id> <category>accessing</category>

<body package="xCAD" selector="geoRootItem:">geoRootItem: geoItem 
	geoRootItem := geoItem</body>
</methods>

<methods>
<class-id>StCAD.POVRay.Parser</class-id> <category>scanning</category>

<body package="xCAD" selector="fc">fc =
	word=#fc
	$(  [	self scanFormula].
	$) </body>

<body package="xCAD" selector="langle">langle =
	$&lt;  [template nextPutAll: (self stringJustScanned copyReplaceAll: '&lt;' with: '%&lt;')].</body>

<body package="xCAD" selector="outputPOVseriesName:in:">outputPOVseriesName: name in: dir 
	| dirName batFile batStream commandLine times geoTime index name000001 name1s povFilename |
	template := template contents.
	expressions := expressions collect: [:exp | exp simplified createPOVRay].
	dirName := dir asFilename.
	batFile := dirName construct: name , '.batt'.
	[batStream := batFile readStream] 
		on: Filename errorReporter inaccessibleSignal
		do: 
			[Dialog warn: ('&lt;1s&gt; cannot be found' expandMacrosWith: batFile asString).
			^self].
	[commandLine := batStream throughAll: (Array with: Character cr)] 
		ensure: [batStream close].
	commandLine last = Character cr 
		ifFalse: [commandLine := commandLine copyWith: Character cr].
	name000001 := name , '000001.pov'.
	name1s := name , '&lt;1s&gt;.pov'.
	(commandLine findString: name000001 startingAt: 1) = 0 
		ifTrue: 
			[Dialog warn: ('The first line of &lt;1s&gt; must contain the filename &lt;2s&gt;.' 
						expandMacrosWith: batFile asString
						with: name000001).
			^self].
	commandLine := commandLine copyReplaceAll: name000001 with: name1s.
	povFilename := (dirName construct: name000001) asString.
	povFilename := povFilename copyReplaceAll: name000001 with: name1s.
	batFile := dirName construct: name , '.bat'.
	batStream := batFile writeStream.
	
	[times := geoRootItem timeSeries.
	geoTime := geoRootItem geoTime.
	1 to: times size
		do: 
			[:i | 
			| time writeStream values |
			time := times at: i.
			geoTime x: time expression: time.
			index := (PrintConverter print: i formattedBy: '######') 
						copyReplaceAll: ' '
						with: '0'.
			batStream nextPutAll: (commandLine expandMacrosWith: index).
			writeStream := (povFilename expandMacrosWith: index) asFilename 
						writeStream.
			
			[values := expressions collect: [:exp | exp value printForExport].
			writeStream nextPutAll: (template expandMacrosWithArguments: values)] 
					ensure: [writeStream close]]] 
			ensure: [batStream close]</body>

<body package="xCAD" selector="partName">partName =
	word
</body>

<body package="xCAD" selector="povt">povt =
	[self writeToTemplate].
	(
		langle
		| rangle
		| fc 
		| rotate 
		| translate 
		| unknownToken
	)+</body>

<body package="xCAD" selector="rangle">rangle =
	$&gt;  [template nextPutAll: (self stringJustScanned copyReplaceAll: '&gt;' with: '%&gt;')].</body>

<body package="xCAD" selector="rotate">rotate =
	word=#rotate [self writeToTemplate].
	langle
	( 
		partName [self rotatePart].
	|
		signedNumber  [self writeToTemplate].
		$,  [self writeToTemplate].
		signedNumber  [self writeToTemplate].
		$,  [self writeToTemplate].
		signedNumber  [self writeToTemplate].
	)
	rangle</body>

<body package="xCAD" selector="rotatePart">rotatePart
	"
	POVRay uses left hand rule. Rotates about the ground XYZ axes. 
	"

	| partName part partPOVRayFrame povrayFrame geoKineIJ eulerAngleszyxIJSeries times nsize rotXs rotYs rotZs eulerAngleszyxIJi geoTime |
	partName := stack removeLast asSymbol.
	part := [geoRootItem partList detect: [:prt | prt name = partName]]
				on: Object notFoundSignal do: [:ex | ex return: nil].
	part isNil
		ifTrue: [self notify: ('The part ''&lt;1s&gt;'' is not found.' expandMacrosWith: partName)]
		ifFalse: 
			[partPOVRayFrame := [part povrayFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			part isNil
				ifTrue: [self notify: ('The part ''&lt;1s&gt;'' needs a POVRayFrame.' expandMacrosWith: partName)]
				ifFalse: 
					[povrayFrame := geoRootItem povrayFrame.
					geoKineIJ := GEOKineIJ markerI: povrayFrame markerJ: partPOVRayFrame.
					geoKineIJ name: part name.
					eulerAngleszyxIJSeries := geoKineIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ eulerAngleszyxIJ].
					GEOEulerAngles conditionSeries: eulerAngleszyxIJSeries.
					times := geoRootItem timeSeries.
					nsize := times size.
					rotXs := Array new: nsize.
					rotYs := Array new: nsize.
					rotZs := Array new: nsize.
					1 to: nsize
						do: 
							[:i | 
							eulerAngleszyxIJi := eulerAngleszyxIJSeries at: i.
							rotXs at: i put: (eulerAngleszyxIJi at: 3) radiansToDegrees negated.
							rotYs at: i put: (eulerAngleszyxIJi at: 2) radiansToDegrees negated.
							rotZs at: i put: (eulerAngleszyxIJi at: 1) radiansToDegrees].
					geoTime := geoRootItem geoTime.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: rotXs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;,'.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: rotYs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;,'.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: rotZs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;']]</body>

<body package="xCAD" selector="scanFormula">scanFormula
	| parser func |
	parser := geoRootItem functionParser.
	source position: prevEnd.
	stack := parser
				parsePOVRay: source
				as: #expression
				notifying: nil
				ifFail: nil.
	func := stack last.
	expressions add: func.
	template nextPutAll: '&lt;' , expressions size printString , 's&gt;'.
	hereChar := source next.
	self scanToken</body>

<body package="xCAD" selector="scanToken">scanToken
	prevMark := mark.
	^super scanToken</body>

<body package="xCAD" selector="stringJustScanned">stringJustScanned
	prevMark := prevMark isNil
				ifTrue: [1]
				ifFalse: [prevMark].
	^source collection copyFrom: prevMark to: mark - 1</body>

<body package="xCAD" selector="translate">translate =
	word=#translate [self writeToTemplate].
	langle
	( 
		partName [self translatePart].
	|
		signedNumber  [self writeToTemplate].
		$,  [self writeToTemplate].
		signedNumber  [self writeToTemplate].
		$,  [self writeToTemplate].
		signedNumber  [self writeToTemplate].
	)
	rangle</body>

<body package="xCAD" selector="translatePart">translatePart
	"
	POVRay uses left hand rule. Rotates about the ground XYZ axes. 
	"

	| partName part partPOVRayFrame povrayFrame geoKineIJ rIJISeries times nsize aXs aYs aZs rIJIi geoTime |
	partName := stack removeLast asSymbol.
	part := [geoRootItem partList detect: [:prt | prt name = partName]]
				on: Object notFoundSignal do: [:ex | ex return: nil].
	part isNil
		ifTrue: [self notify: ('The part ''&lt;1s&gt;'' is not found.' expandMacrosWith: partName)]
		ifFalse: 
			[partPOVRayFrame := [part povrayFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			part isNil
				ifTrue: [self notify: ('The part ''&lt;1s&gt;'' needs a POVRayFrame.' expandMacrosWith: partName)]
				ifFalse: 
					[povrayFrame := geoRootItem povrayFrame.
					geoKineIJ := GEOKineIJ markerI: povrayFrame markerJ: partPOVRayFrame.
					geoKineIJ name: part name.
					rIJISeries := geoKineIJ dataSeriesForChart collect: [:kineIkineJ | kineIkineJ rIJI].
					times := geoRootItem timeSeries.
					nsize := times size.
					aXs := Array new: nsize.
					aYs := Array new: nsize.
					aZs := Array new: nsize.
					1 to: nsize
						do: 
							[:i | 
							rIJIi := rIJISeries at: i.
							aXs at: i put: (rIJIi at: 1).
							aYs at: i put: (rIJIi at: 2).
							aZs at: i put: (rIJIi at: 3) negated].
					geoTime := geoRootItem geoTime.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: aXs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;,'.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: aYs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;,'.
					expressions add: (StMGeneralSpline
							with: geoTime
							order: 0
							xs: times
							ys: aZs).
					template nextPutAll: '&lt;' , expressions size printString , 's&gt;']]</body>

<body package="xCAD" selector="unknownToken">unknownToken
	self scanToken.
	self writeToTemplate.
	^source atEnd not</body>

<body package="xCAD" selector="writeToTemplate">writeToTemplate
	template nextPutAll: self stringJustScanned</body>

<body package="xCAD" selector="xDigit">xDigit
	"form a number"

	tokenType := #number.
	hereChar == nil ifFalse: [source skip: -1].
	token := Number importFrom: source.
	hereChar := source next</body>
</methods>


<methods>
<class-id>UI.ChartViewSpec class</class-id> <category>CAD</category>

<body package="xCAD" selector="chartTypeMenu">chartTypeMenu
	"MenuEditor new openOnClass: self andSelector: #chartTypeMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Bar' 
				#value: #BG_BarChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Pareto' 
				#value: #BG_ParatoChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Picture' 
				#value: #BG_PictureChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'StackedBar' 
				#value: #BG_StackedBarChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Band' 
				#value: #BG_BandChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Layer' 
				#value: #BG_LayerChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Line' 
				#value: #BG_LineChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'StackedLine' 
				#value: #BG_StackedLineChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Step' 
				#value: #BG_StepChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'XY' 
				#value: #BG_XYChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'XYzoom' 
				#value: #StCAD_XYChartView ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Pie' 
				#value: #BG_PieChartView ) ) #(6 5 1 ) nil ) decodeAsLiteralArray</body>

<body package="xCAD" selector="initialize">initialize
	"Initialize the class."
	"Create a dictionary, use chart types as keys and put arrays describing 
	properties of charts as values. Each array has the following 
	structure: 
	1st element describes the type of data axis appropriate for the given 
	chart type. Choice are xitem meaning that x axis is item axis so it 
	can only be automatically labeled. The only exception is XY chart which 
	has the x axis as full blown data axis. 

	2nd element of the array describes the y axis. Restricted axis are 
	used for Pareto and band charts. 

	3th element describes if the chart uses fill patterns or line widths 
	as options.

	4th element says what kind of options dialog should be used.

	Also: Install ChartViewSpec into the UIPalette activeSpecsList"
	"self initalize"

	ChartTypes := IdentityDictionary new.
	ChartTypes at: #BG_BarChartView put: #(#xitem #ynormal  #regions #bar).
	ChartTypes at: #BG_ParatoChartView put: #(#xitem #yrestricted  #regions  #bar).
	ChartTypes at: #BG_PictureChartView put: #(#xitem #ynormal  #regions  #bar).
	ChartTypes at: #BG_StackedBarChartView put: #(#xitem #ynormal  #regions  #bar).
	ChartTypes at: #BG_BandChartView put: #(#xitem #yrestricted  #regions  #bar).
	ChartTypes at: #BG_LayerChartView put: #(#xitem #ynormal  #regions  #bar).
	ChartTypes at: #BG_LineChartView put: #(#xitem #ynormal  #lines #line).
	ChartTypes at: #BG_StackedLineChartView put: #(#xitem #ynormal  #lines #line).
	ChartTypes at: #BG_StepChartView put: #(#xitem #ynormal  #lines #line).
	ChartTypes at: #BG_XYChartView put: #(#xdata #ynormal  #lines #line).
	ChartTypes at: #StCAD_XYChartView put: #(#xdata #ynormal  #lines #line).
	ChartTypes at: #BG_PieChartView put: #(#xitem #yrestricted  #regions #pie).

	#{UIPalette} ifDefinedDo: [:uip |
		(uip activeSpecsList includes: #ChartViewSpec) 
			ifFalse: [uip activeSpecsList add: #ChartViewSpec]]</body>
</methods>


<methods>
<class-id>Graphics.ScreenGraphicsContext</class-id> <category>CAD</category>

<body package="xCAD" selector="basicDisplayRectangleOrigin:extent:">basicDisplayRectangleOrigin: originPoint extent: extentPoint 
	"Display the rectangle with the top left corner extent. Use the current paint."
	"Do not override."

	&lt;primitive: 988&gt;
	self roundedPrimDisplayRectangleOrigin: originPoint rounded extent: extentPoint rounded</body>

<body package="xCAD" selector="basicDisplayRectangularBorderOrigin:extent:">basicDisplayRectangularBorderOrigin: originPoint extent: extentPoint 
	"Display the rectangular border with the specified top left corner 
	and extent. Use the current line width, cap style, join style, and paint."
	"Do not override."

	&lt;primitive: 989&gt;
	self roundedPrimDisplayRectangularBorderOrigin: originPoint rounded extent: extentPoint rounded</body>
</methods>


<methods>
<class-id>StCAD.MOSES.Parser</class-id> <category>accessing</category>

<body package="xCAD" selector="geoRootItem:">geoRootItem: geoItem 
	geoRootItem := geoItem</body>
</methods>

<methods>
<class-id>StCAD.MOSES.Parser</class-id> <category>error handling</category>

<body package="xCAD" selector="expected:">expected: aString 
	"Notify a problem at token 'here'"

	^self notify: aString , ' expected -&gt;' at: mark</body>

<body package="xCAD" selector="notify:">notify: aString 
	"Notify problem at token starting 'here'"

	^self notify: aString at: mark</body>
</methods>

<methods>
<class-id>StCAD.MOSES.Parser</class-id> <category>scanning</category>

<body package="xCAD" selector="acceleration">acceleration =
	word=#A $- word=#X $: [self checkName].
	word=#A $- word=#Y $: [self checkName].
	word=#A $- word=#Z $: [self checkName].
	word=#A $- word=#RX $: [self checkName].
	word=#A $- word=#RY $: [self checkName].
	word=#A $- word=#RZ $: [self checkName].</body>

<body package="xCAD" selector="body">body =
	word=#Bot $. word=#Clear $: word [self findGeoPart]
	word=#Displ $: [self checkName].
	displacement
	velocity
	acceleration</body>

<body package="xCAD" selector="checkName">checkName
	(self peekForType: #word value: stack last name asString)
		ifFalse: [self expected: stack last name asString]</body>

<body package="xCAD" selector="convertMOSESdata">convertMOSESdata
	"
	rOMO := position of MOSES origin. 
	aAOM := orientation of MOSES origin. 
	rOfO := rOMO + aAOM*rMfM. 
	aAOf := aAOM*aAMf. 
	
	rOfO := rOpO + aAOp*rpfp. 
	aAOf := aAOp*aApf. 
	
	aAOp := aAOf*aApfT. 
	rOpO := rOfO - aAOp*rpfp. 
	"

	| mosesOriginRefFrame rOMO aAOM mosesParts timeSeries nonMOSESparts |
	mosesOriginRefFrame := geoRootItem mosesFrame refFrame.
	rOMO := mosesOriginRefFrame rOfO.
	aAOM := mosesOriginRefFrame aAOf.
	mosesParts := stack removeLast.
	mosesParts
		do: 
			[:part | 
			| dataSeries mosesRefFrame rpfp aApfT |
			dataSeries := part dataSeries.
			mosesRefFrame := part mosesFrame refFrame.
			rpfp := mosesRefFrame rFfF.
			aApfT := mosesRefFrame aAFf transpose.
			dataSeries
				do: 
					[:data | 
					| rMfM eulerAnglexyz aAMf rOfO aAOf aAOp rOpO |
					rMfM := data rOfO.
					eulerAnglexyz := data aAOf.
					eulerAnglexyz magnifySelf: 1.0d degreesToRadians.
					aAMf := eulerAnglexyz aA.
					rOfO := rOMO + (aAOM timesFullColumn: rMfM).
					aAOf := aAOM timesFullMatrix: aAMf.
					aAOp := aAOf timesFullMatrix: aApfT.
					rOpO := rOfO - (aAOp timesFullColumn: rpfp).
					data rOfO: rOpO.
					data aAOf: aAOp]].
	timeSeries := geoRootItem timeSeries.
	nonMOSESparts := geoRootItem partList select: [:part | (mosesParts includes: part) not].
	timeSeries
		do: 
			[:time | 
			geoRootItem addCurrentStateToDataSeries.
			nonMOSESparts do: [:part | part addCurrentStateToDataSeries].
			geoRootItem constraintSets do: [:constraintSet | constraintSet addCurrentStateToDataSeries].
			geoRootItem forcesTorques do: [:forceTorque | forceTorque addCurrentStateToDataSeries]]</body>

<body package="xCAD" selector="displacement">displacement =
	word=#X $: [self checkName].
	word=#Y $: [self checkName].
	word=#Z $: [self checkName].
	word=#RX $: [self checkName].
	word=#RY $: [self checkName].
	word=#RZ $: [self checkName].</body>

<body package="xCAD" selector="dummy">dummy =
	word=#ddd $\ signedNumber</body>

<body package="xCAD" selector="dummy2">dummy2
	| answer |
	answer := 1 = 1
				ifTrue: [nil]
				ifFalse: [''].
	^1 = 1
		ifTrue: 
			[answer := 1.
			answer := answer + 1]
		ifFalse: 
			[answer := 1.
			answer := answer + 1]</body>

<body package="xCAD" selector="fillColumn:">fillColumn: array 
	1 to: array size
		do: 
			[:i | 
			(index rem: 6) isZero ifTrue: [(self peekForTypeNoPush: #ascii134)
					ifFalse: [^self expected: '\']].
			self signedNumber
				ifTrue: 
					[index := index + 1.
					array at: i put: stack removeLast]
				ifFalse: [self expected: 'signedNumber']].
	^array</body>

<body package="xCAD" selector="findGeoPart">findGeoPart
	| name |
	name := stack removeLast.
	^geoRootItem partList detect: [:part | part name asString = name]
		ifNone: [self notify: 'Name not found in assembly']</body>

<body package="xCAD" selector="firstLine">firstLine =
	$&amp; word=#buildg $- word=#brief word=#TRAJ</body>

<body package="xCAD" selector="null">null =</body>

<body package="xCAD" selector="ppo">ppo =
	null firstLine secondLine thirdLine
	body + [geoRootItem newDataSeries].
	record +! [self convertMOSESdata].</body>

<body package="xCAD" selector="record">record =
	signedNumber [
		| time |
		index := 1.
		time := stack removeLast.
		geoRootItem timeSeries add: time].
	signedNumber [
		| parts |
		index := 2.
		stack removeLast. "Skip Max. Const. Force."
		parts := stack removeLast.
		parts do: [:part | 
			| data block |
			data := GEOPosVelAccData new.
			2 timesRepeat: ["Skip Bot. Clear. and Displ."
				self skipNumber].
			data rOfO: (self fillColumn: (StMFullColumn new: 3)).
			data aAOf: (self fillColumn: (GEOEulerAnglesxyz new)).
			data vOfO: (self fillColumn: (StMFullColumn new: 3)).
			data omeOfO: (self fillColumn: (StMFullColumn new: 3)).
			data aOfO: (self fillColumn: (StMFullColumn new: 3)).
			data alpOfO: (self fillColumn: (StMFullColumn new: 3)).
			part dataSeries add: data].
		parts]</body>

<body package="xCAD" selector="secondLine">secondLine =
	word=#Event</body>

<body package="xCAD" selector="signedNumber">signedNumber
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

<body package="xCAD" selector="skipNumber">skipNumber
	(index rem: 6) isZero ifTrue: [(self peekForTypeNoPush: #ascii134)
			ifFalse: [^self expected: '\']].
	self signedNumber
		ifTrue: 
			[index := index + 1.
			stack removeLast]
		ifFalse: [self expected: 'signedNumber']</body>

<body package="xCAD" selector="thirdLine">thirdLine =
	word=#Max $. word=#Const $. word=#Force</body>

<body package="xCAD" selector="velocity">velocity =
	word=#V $- word=#X $: [self checkName].
	word=#V $- word=#Y $: [self checkName].
	word=#V $- word=#Z $: [self checkName].
	word=#V $- word=#RX $: [self checkName].
	word=#V $- word=#RY $: [self checkName].
	word=#V $- word=#RZ $: [self checkName].</body>

<body package="xCAD" selector="xDigit">xDigit
	"form a number"

	tokenType := #number.
	hereChar == nil ifFalse: [source skip: -1].
	token := Number importFrom: source.
	hereChar := source next</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPolynomial</class-id> <category>CAD</category>

<body package="xCAD" selector="cadStringOn:">cadStringOn: aStream 
	| coeffSize |
	coeffSize := coeffs size.
	coeffSize &gt; 1 ifTrue: [aStream nextPut: $(].
	1 to: coeffSize
		do: 
			[:i | 
			i &gt; 1 ifTrue: [aStream nextPutAll: ' + '].
			(coeffs at: i)
				cadStringOn: aStream.
			i &gt; 1
				ifTrue: 
					[aStream nextPut: $*.
					x cadStringOn: aStream].
			i &gt; 2
				ifTrue: 
					[aStream nextPut: $^.
					aStream nextPutAll: (i - 1) asString]].
	coeffSize &gt; 1 ifTrue: [aStream nextPut: $)]</body>
</methods>


<methods>
<class-id>StCAD.CADCreationTool class</class-id> <category>cursors</category>

<body package="xCAD" selector="cursor:class:">cursor: aCursor class: aClass 
	^(self cursor: aCursor)
		setClassName: aClass name</body>

<body package="xCAD" selector="icon:cursor:class:">icon: anImage cursor: aCursor class: aClass 
	^(self
		icon: anImage
		cursor: aCursor
		name: '')
		setClassName: aClass name</body>

<body package="xCAD" selector="icon:cursor:class:name:">icon: anImage cursor: aCursor class: aClass name: aString 
	^(self
		icon: anImage
		cursor: aCursor
		name: aString)
		setClassName: aClass name</body>
</methods>


<methods>
<class-id>StCAD.CADCreationTool</class-id> <category>all</category>

<body package="xCAD" selector="button1DownBackground">button1DownBackground
	| createdGO |
	(createdGO := self createGO) isNil ifTrue: [^self].
	self isSticky ifFalse: [interface setDefaultTool selection: createdGO]</body>

<body package="xCAD" selector="button1DownGO:">button1DownGO: aGO 
	"Private - Just create a GO on top of the existing GO - a reasonable 
	default behavior."

	^self button1DownBackground</body>

<body package="xCAD" selector="createGO">createGO
	| aGO |
	interface cursorPointSnapped: true limit: true.
	aGO := self creationClass perform: self creationSelector with: interface.
	^aGO</body>

<body package="xCAD" selector="creationClass">creationClass
	^StCAD at: className asSymbol</body>

<body package="xCAD" selector="creationSelector">creationSelector
	^creationSelector isNil
		ifTrue: [#createNotifying:]
		ifFalse: [creationSelector]</body>

<body package="xCAD" selector="graphicObjectAtPoint:">graphicObjectAtPoint: aPoint 
	^(self handleAt: aPoint) ifNil: [super graphicObjectAtPoint: aPoint]</body>

<body package="xCAD" selector="isSticky">isSticky
	| painterController |
	painterController := Smalltalk at: #UIPainterController ifAbsent: [nil].
	^interface shiftDown or: [painterController notNil and: [painterController modeIsSticky]]</body>

<body package="xCAD" selector="selectGO:">selectGO: aGO 
	interface shiftDown
		ifTrue: [interface toggleSelection: aGO]
		ifFalse: [interface selection: aGO]</body>

<body package="xCAD" selector="setClassName:">setClassName: aSymbol 
	className := aSymbol</body>

<body package="xCAD" selector="setCreationSelector:">setCreationSelector: aSymbol 
	creationSelector := aSymbol</body>
</methods>


<methods>
<class-id>UI.BG_ChartGrid</class-id> <category>CAD</category>

<body package="xCAD" selector="beEqualScale">beEqualScale
	x scale beEqualScaleTo: y scale</body>

<body package="xCAD" selector="composeWithXs:andYs:">composeWithXs: xs andYs: ys 
	x isAutoScaled &amp; x isAutoLabeled ifTrue: [x scale autoWith: xs].
	y isAutoScaled &amp; y isAutoLabeled ifTrue: [y scale autoWith: ys]</body>

<body package="xCAD" selector="displayVLabelsOn:">displayVLabelsOn: aGraphicsContext 
	"Modified by askoh.com to make the numbers appear above the 
	grid lines."

	| gc v hs vs marks px images sizeOfLabels |
	vs := (v := self v) scale.
	hs := self h scale.	"Display axis labels"
	marks := vs applyToValues: v labelsMarks.
	px := ((hs includesZero and: [v isAutoLabeled])
				ifTrue: [hs applyTo: hs zero]
				ifFalse: [hs incrementalScaled
						ifTrue: [hs destMin]
						ifFalse: [hs destMax]]) rounded.
	gc := aGraphicsContext copy.
	images := v labelsStyle individualImages.
	sizeOfLabels := marks size min: images size.
	1 to: sizeOfLabels
		do: 
			[:i | 
			| image |
			image := images at: i.
			image displayOn: gc at: (hs incrementalScaled
					ifTrue: [px - 5 - image width]
					ifFalse: [px + 5])
					@ ((marks at: i) rounded - image height + 5)].
	(v unit notNil and: [sizeOfLabels &gt; 0])
		ifTrue: ["Display axis unit"
			v unitStyle displayOn: aGraphicsContext at: (hs incrementalScaled
					ifTrue: [px - 5 - v unitStyle extent x]
					ifFalse: [px + 5])
					@ ((marks at: sizeOfLabels) rounded + (vs incrementalScaled
								ifTrue: [(images at: sizeOfLabels) bounds extent y // 2 + 5]
								ifFalse: [0 - ((images at: sizeOfLabels) bounds extent y // 2 + 5 + v unitStyle extent y)]))].
	v title notNil
		ifTrue: 
			["Display axis title"
			| lw |
			v titleStyle rotation ~= 3 ifTrue: [v titleStyle rotation: 3].
			v titleStyle scale ~= (1 @ 1) ifTrue: [v titleStyle scale: 1 @ 1].
			lw := v labelsStyle individualExtent x.
			v titleStyle displayOn: aGraphicsContext at: (hs incrementalScaled
					ifTrue: [px - (lw + 5 + v titleStyle extent x)]
					ifFalse: [px + (lw + 5)])
					@ (self insetBounds center y - (v titleStyle extent y // 2))]</body>
</methods>


<methods>
<class-id>Core.OrderedCollection</class-id> <category>CAD</category>

<body package="xCAD" selector="conflict:">conflict: aRectangle 
	"Replaces the one in GF/ST."

	^self select: [:each | each intersects: aRectangle]</body>
</methods>


<methods>
<class-id>StCAD.BinaryObjectStorage</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	readerClass := BOSSReader</body>
</methods>


<methods>
<class-id>UI.StCAD_XYChartView</class-id> <category>accessing</category>

<body package="xCAD" selector="controller">controller
	"Answer the receiver`s current controller. If the receiver's controller 
	is nil (the default case), an initialized instance of the receiver's 
	default controller is installed and returned."

	^self getController</body>

<body package="xCAD" selector="controller:">controller: aController 
	"Set the receiver's controller to aController.  An instance of NoController can be
	specified to indicate that the receiver will not have a controller.  The model of
	aController is set to the receiver's model."

	self setController: aController</body>

<body package="xCAD" selector="defaultController">defaultController
	"Answer an initialized instance of the receiver's default controller.
	Subclasses should redefine this message only if the default controller 
	instances need to be initialized in a nonstandard way."

	^self defaultControllerClass new</body>

<body package="xCAD" selector="defaultControllerClass">defaultControllerClass
	^StCAD_XYChartController</body>

<body package="xCAD" selector="isEqualScale">isEqualScale
	^isEqualScale</body>

<body package="xCAD" selector="isEqualScale:">isEqualScale: boolean 
	isEqualScale := boolean</body>
</methods>

<methods>
<class-id>UI.StCAD_XYChartView</class-id> <category>private</category>

<body package="xCAD" selector="composeGrid">composeGrid
	| gridx xscale gridy yscale matrix |
	gridx := grid x.
	xscale := gridx scale.
	gridy := grid y.
	yscale := gridy scale.
	gridx isAutoScaled &amp; gridx isAutoLabeled
		ifTrue: 
			[matrix := self dataRangeMatrixX.
			xscale autoMin: (self min: matrix)
				max: (self max: matrix)].
	gridy isAutoScaled &amp; gridy isAutoLabeled
		ifTrue: 
			[matrix := self dataRangeMatrix.
			yscale autoMin: (self min: matrix)
				max: (self max: matrix)].
	isEqualScale ifTrue: [xscale beEqualScaleTo: yscale].
	grid bounds: self plotArea</body>

<body package="xCAD" selector="getController">getController
	"Answer the receiver`s current controller. If the receiver's controller 
	is nil (the default case), an initialized instance of the receiver's 
	default controller is installed and returned."

	controller == nil ifTrue: [self setController: self defaultController].
	^controller</body>

<body package="xCAD" selector="setController:">setController: aController 
	"Set the receiver's controller to aController. If aController is not nil, its view is set to the receiver 
	and its model is set to aModel."

	aController == nil
		ifFalse: 
			[aController view: self.
			aController model: model].
	controller := aController</body>

<body package="xCAD" selector="setModel:">setModel: aModel 
	"Set the receiver's model to be aModel. Also set the receiver's 
	controllers model."

	super setModel: aModel.
	controller == nil ifFalse: [controller model: aModel]</body>
</methods>

<methods>
<class-id>UI.StCAD_XYChartView</class-id> <category>displaying</category>

<body package="xCAD" selector="displayOn:">displayOn: aGraphicsContext 
	| gc fgColor |
	self compose.
	gc := aGraphicsContext copy.
	(fgColor := self lookPreferences foregroundColor) isNil ifFalse: ["fgColor might not be defined"
		gc paint: fgColor].
	gc intersectClip: self bounds.
	self displayGridLinesOn: gc.
	self displayAxisOn: gc.
	self data isNil
		ifFalse: 
			[self isDataVisible ifTrue: [self displayDataOn: gc].
			self isLegendVisible ifTrue: [self displayLegendOn: gc]].
	self displayOptionsOn: gc.
	(self data isNil or: [self data isEmpty])
		ifFalse: 
			[gc intersectClip: grid insetBounds.
			self displayPlotOn: gc]</body>
</methods>

<methods>
<class-id>UI.StCAD_XYChartView</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	isEqualScale := false</body>
</methods>


<methods>
<class-id>StCAD.CADApp class</class-id> <category>documentation</category>

<body package="xCAD" selector="docCADCoordinateSystems">docCADCoordinateSystems
	"
	GEOItem is always in SI units (Double). 
	CADDrawing is always in pixel units (Integer). 
	Drawing origin and axes coincides with projection frame origin and axes. 
	x axis is to right. y axis is down. 
	Projection frame converts world coordinates to drawing coordinates with scale (pixelPerMetre) change 
	only. 
	ScrollArea uses positive x and y only (Integers). Therefore Drawing origin is offset from ScrollArea 
	origin. 
	Pixmap is the visible pane area. It uses positive x and y only (Integers). Therefore Drawing 
	origin is offset from Pixmap origin. 
	But Pixmap and Drawing axes coincide. 
	Drawing and pixmap use integer math only. 
	
	Transform: 
	(O) World &gt; (P)rojectionFrame &gt; (D)rawing &gt; (S)crollArea 
	(O) World &gt; (P)rojectionFrame &gt; (D)rawing &gt; Pixmap 
	rOpO (Double) &gt; rPpP (Double) &gt; rDpPx (Integer) &gt; rSpPx (Integer). 
	rOpO is oriented and translated to rPpP. 
	rPpP is scaled only to rDpPx. 
	rDpPx is translated only to rSpPx. 
	rPpP := aAOPT*(rOpO - rOPO). 
	rDpPx := (rPpP - rPDP) / sPD := rDPD + sDP*rPpP := rPpP / sPD := sDP*rPpP. 
	rSpPx := (rDpPx - rDSPx) / sDS := rSDPx + sSD*rDpPx := (rDpPx - rDSPx) := (rSDPx + rDpPx). 
	
	Transform: 
	(S)crollArea &gt; (D)rawing &gt; (P)rojectionFrame &gt; (O) World. 
	rSpPx &gt; rDpPx &gt; rPpP &gt; rOpO. 
	rSpPx := displacement from ScrollArea origin to point p in ScrollArea (pixel) coordinates. 
	rSDPx := displacement from ScrollArea origin to Drawing origin in ScrollArea (pixel) coordinates. 
	rDpPx := (rSpPx - rSDPx) / sSD := rDSPx + sDS*rSpPx := rSpPx - rSDPx := rDSPx + rSpPx. 
	rPpP := (rDpPx - rDPD) / sDP := rPDP + sPD*rDpPx := rDpPx / sDP := sPD*rDpPx. 
	With an arbitrary zPpP: 
	rOpO := rOPO + aAOP*rPpP 
	"

	self commentOnly</body>

<body package="xCAD" selector="docCADCoordinateSystems1">docCADCoordinateSystems1
	"
	GEOItem is always in SI units (Double). 
	CADDrawing is always in pixel units (Integer). 
	Drawing origin and axes coincides with projection frame origin and axes. 
	x axis is to right. y axis is down. 
	Projection frame converts world coordinates to drawing coordinates with scale (pixelPerMetre) change 
	only. 
	CADPixmap uses positive x and y only (Integers). Therefore Drawing origin is offset from Pixmap 
	origin. 
	But Pixmap and Drawing axes coincide. 
	Drawing and pixmap use integer math only. 
	
	Transform: 
	(O) World &gt; (P)rojectionFrame &gt; (D)rawing &gt; (S)creen 
	rOpO (Double) &gt; rPpP (Double) &gt; rDpD (Integer) &gt; rSpS (Integer). 
	rOpO is oriented and translated to rPpP. 
	rPpP is scaled only to rDpD. 
	rDpD is translated only to rSpS. 
	rPpP := aAOPT*(rOpO - rOPO). 
	rDpD := (rPpP - rPDP) / sPD := rDPD + sDP*rPpP := rPpP / sPD := sDP*rPpP. 
	rSpS := (rDpD - rDSD) / sDS := rSDS + sSD*rDpD := (rDpD - rDSD) := (rSDS + rDpD). 
	
	Transform: 
	(S)creen &gt; (D)rawing &gt; (P)rojectionFrame &gt; (O) World. 
	rSpS &gt; rDpD &gt; rPpP &gt; rOpO. 
	rSpS := displacement from Screen origin to point p in Screen (pixel) coordinates. 
	rSDS := displacement from Screen origin to Drawing origin in Screen (pixel) coordinates. 
	rDpD := (rSpS - rSDS) / sSD := rDSD + sDS*rSpS := rSpS - rSDS := rDSD + rSpS. 
	rPpP := (rDpD - rDPD) / sDP := rPDP + sPD*rDpD := rDpD / sDP := sPD*rDpD. 
	With an arbitrary zPpP: 
	rOpO := rOPO + aAOP*rPpP 
	"

	self commentOnly</body>

<body package="xCAD" selector="docGEOCoordinateSystems">docGEOCoordinateSystems
	"
	GEOItem is always in SI units (Double). 
	
	Transform: 
	(O) World &gt; (A) Assembly &gt; (P) Part &gt; (Sk) Sketch &gt; (G) Graphics &gt; (E) GraphicElement 
	(O) World &gt; (A) Assembly &gt; (P) Part &gt; (Sk) Sketch &gt; GEOLine 

	(O) World &gt; (A) Assembly &gt; (P) Part &gt; (G) Graphics &gt; (E) GraphicElement 
	(O) World &gt; (A) Assembly &gt; (P) Part &gt; GEOLine 
	
	"

	self commentOnly</body>

<body package="xCAD" selector="docPrinciples">docPrinciples
	"
	Create part. 
	_ Insert sketch. 
	_ _ Line, polyline, circle. 
	_ _ Variational constraints on graphic elements. 
	_ Extrude or revolve. 
	"
	"
	Create assembly. 
	_ Insert parts and/or assemblys. 
	_ Create additional parts and/or assemblys. 
	_ Assembly constraints on parts. 
	_ Do dynamics. 
	_ _ Add masses, moment of inertias, motions, forces. 
	_ _ Add integration parameters. 
	_ _ Simulate, animate, plot. 
	"

	self commentOnly</body>

<body package="xCAD" selector="docTiltAndRotate">docTiltAndRotate
	"
	Tilt is the angle away from the normal to the screen. 
	Rotate is the spin about the normal to the screen. 
	Where to select the pivot point? 
	_ Origin of world frame, assembly frame, part frame, sketch frame or element frame. 
	_ Center of 3D object. 
	_ User selected corner. 
	When pivot point is selected: 
	_ Pan screen to so that pivot point is at center of screen. 
	_ For tilt: 
	_ _ Initialize a handle over pivot point. 
	_ _ Draw concentric circles for 90deg and 180deg. 
	_ _ Tilt away from pivot point in direction of cursor. 
	_ For rotate: 
	_ _ Draw reference line from pivot and parallel to x axis. 
	_ _ Initialize a handle at a point on the reference line. 
	_ _ Counter clockwise is positive. 
	
	Rotate frame f to f'. Let 
	rFpvF := pivot point in reference frame (F) of f. 
	n := direction of rotation axis. 
	theta := right rotation about n. 
	Define euler parameters: 
	E1 := nx*sin(theta/2). 
	E2 := ny*sin(theta/2). 
	E3 := nz*sin(theta/2). 
	E4 := cos(theta/2). 
	Form transformation matrix aAff' from euler parameters. 
	rFfF := origin of f before rotation. 
	rFf'F := origin of f after rotation. 
	rFf'F := rFfvF + aAff'T*(rFfF - rFpvF). 
	aAOf' := aAOf*aAff' 
	"

	self commentOnly</body>

<body package="xCAD" selector="readMe">readMe
	"
	CADApp is an attempt to bring 3D CAD capabilities to Smalltalk. It can then be the front end of 
	many engineering/scientific applications. 
	
	I will enhance and document based on user feedback. Please email your comments and 
	improvements to me. 
	
	Sincerely, 
	Aik-Siong Koh 
	askoh@alumni.princeton.edu 
	"

	self commentOnly</body>
</methods>


<methods>
<class-id>StCAD.CADApp</class-id> <category>initialize-release</category>

<body package="xCAD" selector="adaptorFor:">adaptorFor: aspect 
	^(AspectAdaptor subjectChannel: self subject)
		forAspect: aspect</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	adButton := StCAD.StDoc.AdButton new</body>
</methods>

<methods>
<class-id>StCAD.CADApp</class-id> <category>validation</category>

<body package="xCAD" selector="validateDouble:">validateDouble: aController 
	| array |
	array := #(-1.0d100 #&lt; #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateDoubleGreaterThanZero:">validateDoubleGreaterThanZero: aController 
	| array |
	array := #(0.0d #&lt; #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateDoubleWithArguments:">validateDoubleWithArguments: array 
	| lowerLimit lowerOp aController upperOp upperLimit entry |
	lowerLimit := array at: 1.
	lowerOp := array at: 2.
	aController := array at: 3.
	upperOp := array at: 4.
	upperLimit := array at: 5.
	(aController hasEditValue
		and: 
			[entry := aController editValue.
			entry isKindOf: Number])
		ifTrue: 
			[entry := entry asPrettyDouble.
			aController selectEntireText; deselect; replaceSelectionWith: entry printString; select]
		ifFalse: 
			[aController selectEntireText.
			Dialog warn: 'Enter a number like -5 or -5.5 or -55.555d-55.'.
			^false].
	(lowerLimit perform: lowerOp with: entry)
		&amp; (entry perform: upperOp with: upperLimit)
		ifFalse: 
			[aController selectEntireText.
			Dialog warn: ('Enter a number such that &lt;n&gt;&lt;1p&gt; &lt;2s&gt; number &lt;4s&gt; &lt;5p&gt; ' expandMacrosWithArguments: array).
			^false].
	^true</body>

<body package="xCAD" selector="validateDoubleZeroAndGreater:">validateDoubleZeroAndGreater: aController 
	| array |
	array := #(0.0d #&lt;= #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateIntegerWithArguments:">validateIntegerWithArguments: array 
	| lowerLimit lowerOp aController upperOp upperLimit entry |
	lowerLimit := array at: 1.
	lowerOp := array at: 2.
	aController := array at: 3.
	upperOp := array at: 4.
	upperLimit := array at: 5.
	(aController hasEditValue
		and: 
			[entry := aController editValue.
			entry isInteger])
		ifFalse: 
			[Dialog warn: 'Enter an integer.'.
			^false].
	(lowerLimit perform: lowerOp with: entry)
		&amp; (entry perform: upperOp with: upperLimit)
		ifFalse: 
			[Dialog warn: 'Enter an integer such that ' , lowerLimit printString , ' ' , lowerOp , ' integer ' , upperOp , ' ' , upperLimit printString , '.'.
			^false].
	^true</body>
</methods>

<methods>
<class-id>StCAD.CADApp</class-id> <category>binding</category>

<body package="xCAD" selector="labelFor:">labelFor: aKey 
	"Return an instance of a non-abstract subclass of CharacterArray, 
	that will be used as a label for a widget. Check the label registry 
	if no implementation has been provided."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application labelFor: aKey)]
				ifFalse: [ex pass]]</body>

<body package="xCAD" selector="visualFor:">visualFor: aKey 
	"Return an instance of any non-abstract subclass of 
	VisualComponent (in practice usually either ComposedText or 
	Image) for use as a label for a widget."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application visualFor: aKey)]
				ifFalse: [ex pass]]</body>
</methods>

<methods>
<class-id>StCAD.CADApp</class-id> <category>ad</category>

<body package="xCAD" selector="adButton">adButton
	^adButton</body>

<body package="xCAD" selector="adOpportunity">adOpportunity
	self changeAdxxxBy32.
	self changeAdTitle</body>

<body package="xCAD" selector="adTitle">adTitle
	^StCAD.StDoc.AdData adTitle title</body>

<body package="xCAD" selector="changeAdTitle">changeAdTitle
	"Do nothing."
</body>

<body package="xCAD" selector="changeAdxxxBy32">changeAdxxxBy32
	adButton changeAdxxxBy32</body>
</methods>


<methods>
<class-id>StCAD.CADEditor class</class-id> <category>resources</category>

<body package="xCAD" selector="menuTreeView">menuTreeView
	"MenuEditor new openOnClass: self andSelector: #menuTreeView"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Rename' 
				#value: #inplaceEdit ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADEditor</class-id> <category>initialize-release</category>

<body package="xCAD" selector="changeRequest">changeRequest
	| appWindow |
	appWindow := self dependents detect: [:dependent | (dependent isMemberOf: ApplicationWindow)
					and: [dependent model isMemberOf: CADAnimation]]
				ifNone: nil.
	^((appWindow isNil
		ifTrue: [true]
		ifFalse: [appWindow model changeRequest])
		and: [interface updateRequest])
		and: [isDirty
				ifTrue: [Dialog confirm: 'Do you wish to discard the changes?' for: builder window]
				ifFalse: [true]]</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	textCollector := TextCollector new.
	interface := self interfaceClass new.
	interface cadApp: self.
	cadView := interface displayPane.
	cadView model: self.
	isDirty := false.
	treeView := SelectionInTree new</body>

<body package="xCAD" selector="openStartUpDialog">openStartUpDialog
	| changeFilename changeFileStream changeContents string openDialog stop interval start |
	changeFilename := ObjectMemory imageFilePrefixWithoutPath 
				, Filename changeExtension.
	SourceFileManager default changesFileName: changeFilename.
	changeFileStream := changeFilename asFilename readWriteStream.
	[changeContents := changeFileStream contents] 
		ensure: [changeFileStream close].
	string := self pclString.
	openDialog := false.
	stop := 1.
	5 timesRepeat: 
			[interval := changeContents 
						findString: string
						startingAt: stop
						ignoreCase: true
						useWildcards: true.
			start := interval first.
			start = 0 
				ifTrue: [openDialog := true]
				ifFalse: [stop := start + interval size - 1]].
	openDialog 
		ifTrue: 
			[Dialog 
				warn: 'Click Explain at Top Left for &lt;n&gt;Quick Test and Quick Start' 
						expandMacros]</body>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	builder window application: self.
	self interface when: #select
		do: [self selectionValue: interface selections asArray].
	self interface when: #deselect
		do: [self selectionValue: interface selections asArray].
	self interface 
		when: #mousePointChanged
		ask: self
		perform: #rDcursorPxValue:.
	self interface 
		when: #handleInvoked
		ask: self
		perform: #handleValue:.
	self interface 
		when: #noHandleInvoked
		ask: self
		perform: #clearHandleValue.
	self treeView list root: StCAD.StGeo.GEOTreeNode new displayIt: true.
	(self widgetAt: #treeViewID) 
		when: #selectionChanged
		ask: self
		perform: #updateCadViewFromTreeView.
	self interface 
		when: #select
		ask: self
		perform: #updateTreeViewFromCadView</body>

<body package="xCAD" selector="postOpenWith1:">postOpenWith1: aBuilder 
	"Use a brand new readStream for the change file to get the entire 
	contents."

	| changeFileStream string changeContents |
	interface projectWorldFrame.
	interface centerPaneAtDrawingPoint: 0 @ 0.
	changeFileStream := SourceFileManager default targetFile name asFilename readStream.
	string := '*Parcel loadParcelFrom: ''freecad*.pcl''!*'.
	[(changeFileStream size &lt; (4 * string size) and: [(changeContents := changeFileStream contents) size &lt; string size or: [string match: changeContents]])
		ifTrue: [Dialog warn: 'Click Explain at Top Left for &lt;n&gt;Quick Test and Quick Start' expandMacros]]
		ensure: [changeFileStream close]</body>

<body package="xCAD" selector="postOpenWith:">postOpenWith: aBuilder 
	"Open the start up dialog for the first five launches only."

	interface centerPaneAtDrawingPoint: 0 @ 0.
	JunColorChoiceHSB installColorBarsAndPlates.
	#{RuntimePackager.RuntimeManager} 
		ifDefinedDo: [:rtmgr | rtmgr isRuntime ifTrue: [self openStartUpDialog]]</body>

<body package="xCAD" selector="updateCadViewFromTreeView">updateCadViewFromTreeView
	| geoSelection |
	self interface removeActionsWithReceiver: self forEvent: #select.
	(self treeView selection notNil and: 
			[(geoSelection := self treeView selection geoItem) notNil 
				and: [geoSelection class canUnderstand: #cadObject]]) 
		ifTrue: 
			[geoSelection isSketch 
				ifTrue: [self interface selectActiveSketch: geoSelection]
				ifFalse: 
					[geoSelection cadObject notNil 
						ifTrue: [self interface soleSelection: geoSelection]
						ifFalse: [self interface noSelections]]]
		ifFalse: [self interface noSelections].
	self interface 
		when: #select
		ask: self
		perform: #updateTreeViewFromCadView.
	self updateTreeViewMenu</body>

<body package="xCAD" selector="updateTreeViewFromCadView">updateTreeViewFromCadView
	| geoSelection index |
	self 
		updateTreeModel: (self builder componentAt: #treeViewID) widget controller.
	geoSelection := self interface soleSelection.
	index := self treeView list 
				findFirst: [:elem | elem value geoItem == geoSelection]
				startingAt: 1.
	(self widgetAt: #treeViewID) removeActionsWithReceiver: self
		forEvent: #selectionChanged.
	self treeView selectionIndex: index.
	(self widgetAt: #treeViewID) 
		when: #selectionChanged
		ask: self
		perform: #updateCadViewFromTreeView.
	self updateTreeViewMenu</body>

<body package="xCAD" selector="updateTreeViewFromCadView1">updateTreeViewFromCadView1
	| geoSelection index |
	self updateTreeModel: (self builder componentAt: #treeViewID) widget controller.
	geoSelection := self interface soleSelection.
	index := self treeView list findFirst: [:elem | elem value geoItem == geoSelection]
				startingAt: 1.
	self treeView selectionIndexHolder retractInterestsFor: self.
	self treeView selectionIndex: index.
	self treeView selectionIndexHolder onChangeSend: #updateCadViewFromTreeView to: self</body>

<body package="xCAD" selector="updateTreeViewFromCadView2">updateTreeViewFromCadView2
	| geoSelection index |
	self 
		updateTreeModel: (self builder componentAt: #treeViewID) widget controller.
	geoSelection := self interface soleSelection.
	index := self treeView list 
				findFirst: [:elem | elem value geoItem == geoSelection]
				startingAt: 1.
	(self widgetAt: #treeViewID) removeActionsWithReceiver: self
		forEvent: #selectionChanged.
	self treeView selectionIndex: index.
	(self widgetAt: #treeViewID) 
		when: #selectionChanged
		ask: self
		perform: #updateCadViewFromTreeView</body>

<body package="xCAD" selector="updateTreeViewMenu">updateTreeViewMenu
	| treeViewController geoSelection cadObject cadObjectMenu |
	treeViewController := (self widgetAt: #treeViewID) controller.
	(self treeView selection notNil and: 
			[(geoSelection := self treeView selection geoItem) notNil and: 
					[(geoSelection class canUnderstand: #cadObject) and: 
							[(cadObject := geoSelection cadObject) notNil 
								and: [(cadObjectMenu := cadObject aTreeViewPopupMenu) notNil]]]]) 
		ifTrue: 
			[treeViewController menuHolder: cadObjectMenu.
			treeViewController performer: cadObject]
		ifFalse: 
			[treeViewController menuHolder: nil.
			treeViewController performer: nil]</body>

<body package="xCAD" selector="updateTreeViewMenu1">updateTreeViewMenu1
	| treeViewController geoSelection cadObject popupMenu drawingMenu |
	treeViewController := (self widgetAt: #treeViewID) controller.
	(self treeView selection notNil and: 
			[(geoSelection := self treeView selection geoItem) notNil and: 
					[(geoSelection class canUnderstand: #cadObject) and: 
							[(cadObject := geoSelection cadObject) notNil 
								and: [(popupMenu := cadObject menu) notNil]]]]) 
		ifTrue: 
			[drawingMenu := Menu new.
			drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
			drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
			popupMenu addItemGroup: (Array 
						with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
			popupMenu addItemLabel: 'Rename' value: [treeViewController inplaceEdit].
			treeViewController menuHolder: popupMenu.
			treeViewController performer: cadObject]
		ifFalse: 
			[treeViewController menuHolder: nil.
			treeViewController performer: nil]</body>

<body package="xCAD" selector="updateTreeViewMenu2">updateTreeViewMenu2
	| treeViewController geoSelection cadObject cadObjectMenu popupMenu drawingMenu |
	treeViewController := (self widgetAt: #treeViewID) controller.
	(self treeView selection notNil and: 
			[(geoSelection := self treeView selection geoItem) notNil and: 
					[(geoSelection class canUnderstand: #cadObject) and: 
							[(cadObject := geoSelection cadObject) notNil 
								and: [(cadObjectMenu := cadObject menu) notNil]]]]) 
		ifTrue: 
			[popupMenu := Menu new.
			popupMenu addItemLabel: 'Rename' value: [treeViewController inplaceEdit].
			popupMenu addLine.
			popupMenu addPart: cadObjectMenu.
			drawingMenu := Menu new.
			drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
			drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
			popupMenu addItemGroup: (Array 
						with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
			treeViewController menuHolder: popupMenu.
			treeViewController performer: cadObject]
		ifFalse: 
			[treeViewController menuHolder: nil.
			treeViewController performer: nil]</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>aspects</category>

<body package="xCAD" selector="clearHandleValue">clearHandleValue
	self handle value: String new</body>

<body package="xCAD" selector="doubleClick:">doubleClick: aTreeController 
	"Let the tree toggle the state of expandation of the selected node."

	aTreeController toggleExpand</body>

<body package="xCAD" selector="exitTreeView:">exitTreeView: controller 

	Transcript cr.
	Transcript show: 'exiting tree view.'</body>

<body package="xCAD" selector="handle">handle
	"This method was generated by UIDefiner.  Any edits made here
	may be lost whenever methods are automatically defined.  The
	initialization provided below may have been preempted by an
	initialize method."

	^handle isNil
		ifTrue:
			[handle := String new asValue]
		ifFalse:
			[handle]</body>

<body package="xCAD" selector="handleValue:">handleValue: aHandle 
	self handle value: aHandle description</body>

<body package="xCAD" selector="rDcursorPx">rDcursorPx
	"This method was generated by UIDefiner. Any edits made here 
	may be lost whenever methods are automatically defined. The 
	initialization provided below may have been preempted by an 
	initialize method."

	^rDcursorPx isNil
		ifTrue: [rDcursorPx := String new asValue]
		ifFalse: [rDcursorPx]</body>

<body package="xCAD" selector="rDcursorPxValue:">rDcursorPxValue: aPoint 
	self rDcursorPx value: aPoint printString</body>

<body package="xCAD" selector="selection">selection
	"This method was generated by UIDefiner.  Any edits made here
	may be lost whenever methods are automatically defined.  The
	initialization provided below may have been preempted by an
	initialize method."

	^selection isNil
		ifTrue:
			[selection := String new asValue]
		ifFalse:
			[selection]</body>

<body package="xCAD" selector="selectionValue:">selectionValue: cadGO 
	self selection value: cadGO printString</body>

<body package="xCAD" selector="treeView">treeView
	^treeView</body>

<body package="xCAD" selector="updateTreeModel1:">updateTreeModel1: controller 
	| newRoot treeModel originalRoot |
	newRoot := interface geoRootItem isNil
				ifTrue: [StCAD.StGeo.GEOTreeNode new]
				ifFalse: [interface geoRootItem asTreeNode].
	treeModel := self treeView list.
	originalRoot := treeModel at: 1.
	originalRoot copyFrom: newRoot.
	treeModel refreshRoot.
	treeModel expand: 1</body>

<body package="xCAD" selector="updateTreeModel2:">updateTreeModel2: controller 
	| newRoot treeModel |
	newRoot := interface geoRootItem isNil 
				ifTrue: [StCAD.StGeo.GEOTreeNode new]
				ifFalse: [interface geoRootItem asTreeNode].
	treeModel := self treeView list.
	treeModel root: newRoot displayIt: true.
	treeModel refreshRoot.
	treeModel expand: 1</body>

<body package="xCAD" selector="updateTreeModel3:">updateTreeModel3: controller 
	| newRoot treeModel originalRoot |
	newRoot := interface geoRootItem isNil 
				ifTrue: [StCAD.StGeo.GEOTreeNode new]
				ifFalse: [interface geoRootItem asTreeNode].
	treeModel := self treeView list.
	originalRoot := treeModel at: 1.
	originalRoot geoItem == newRoot geoItem 
		ifTrue: 
			[originalRoot copyFrom: newRoot.
			treeModel refreshRoot]
		ifFalse: [treeModel root: newRoot displayIt: true].
	treeModel expand: 1.
	treeModel refreshNodeAt: 1</body>

<body package="xCAD" selector="updateTreeModel:">updateTreeModel: controller 
	| newRoot treeModel originalRoot |
	newRoot := interface geoRootItem isNil
				ifTrue: [StCAD.StGeo.GEOTreeNode new]
				ifFalse: [interface geoRootItem asTreeNode].
	treeModel := self treeView list.
	originalRoot := treeModel at: 1.
	originalRoot copyFrom: newRoot.
	treeModel refreshRoot.
	treeModel expand: 1</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>menubar items</category>

<body package="xCAD" selector="animationWindowRaise">animationWindowRaise
	| selfWindow animationWindow animationBuilder |
	animationWindow := self animationWindow.
	animationWindow isNil
		ifTrue: 
			[animationBuilder := CADAnimation openOn: interface.
			animationBuilder notNil
				ifTrue: 
					[selfWindow := builder window.
					animationWindow := animationBuilder window.
					selfWindow application: self.
					animationWindow application: self.
					selfWindow beMaster.
					animationWindow beSlave]]
		ifFalse: [animationWindow expand; raise]</body>

<body package="xCAD" selector="createMenuFor:actionBlock:">createMenuFor: col actionBlock: block 
	| array |
	array := col asArray.
	(SequenceableCollectionSorter on: array using: [:geoItem1 :geoItem2 | geoItem1 fullName &lt;= geoItem2 fullName]) sort.
	^Menu
		labelArray: (array collect: [:geoItem | geoItem fullName])
		lines: Array new
		values: (array collect: block)</body>

<body package="xCAD" selector="createMenuOfPlotsFor:">createMenuOfPlotsFor: col 
	| block |
	block := [:geoItem | MessageSend
				receiver: self
				selector: #openPlotOn:withSpec:
				arguments: (Array with: geoItem with: #windowSpec)].
	^self createMenuFor: col actionBlock: block</body>

<body package="xCAD" selector="dialogTitle:directory:prompt:directoryB:">dialogTitle: title directory: directory prompt: prompt directoryB: directoryB 
	"Returns nil or a directory name string."

	^interface geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil]
		ifFalse: [(('win32*' match: OSHandle currentPlatformID)
				or: ['unix*linux*' match: OSHandle currentPlatformID])
				ifTrue: [CommonDirectorySelectionDialog openTitle: title directoryName: directory]
				ifFalse: [Dialog requestDirectoryName: prompt default: directoryB]]</body>

<body package="xCAD" selector="dialogType:Title:fileExt:description:prompt:">dialogType: string Title: title fileExt: fileExt description: description prompt: prompt 
	| dotExt wildcard filterArray filenameString initName originalDir newDir |
	dotExt := '.' , fileExt.
	wildcard := '*' , dotExt.
	^interface geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			nil]
		ifFalse: [(('win32*' match: OSHandle currentPlatformID)
				or: ['unix*linux*' match: OSHandle currentPlatformID])
				ifTrue: 
					[filterArray := OrderedCollection new.
					filterArray add: (CommonFileFilter filter: wildcard description: wildcard , ' (' , description , ')').
					filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
					filenameString := self fileName.
					filenameString := filenameString isNil
								ifTrue: ['']
								ifFalse: [filenameString asFilename moniker , dotExt].
					string = 'open'
						ifTrue: [CommonFileSelectionDialog
								openTitle: title
								filters: filterArray
								filename: filenameString
								mustExist: true]
						ifFalse: [CommonFileSelectionDialog
								saveTitle: title
								filters: filterArray
								filename: filenameString
								promptOverwrite: true]]
				ifFalse: 
					[initName := (fileName notNil and: [fileName isEmpty not])
								ifTrue: [fileName asFilename moniker]
								ifFalse: ['*'].
					initName := initName , dotExt.
					originalDir := Filename currentDirectory directory.
					newDir := fileName asFilename directory.
					newDir beCurrentDirectory.
					[Dialog requestFileName: prompt expandMacros default: initName]
						ensure: [originalDir beCurrentDirectory]]]</body>

<body package="xCAD" selector="inputFileDialog">inputFileDialog
	| filenameString prompt originalDir titleString filterArray newName newDir |
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Open an Assembly'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.asm*' description: '*.asm*  (Assembly)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							openTitle: titleString
							filters: filterArray
							filename: filenameString
							mustExist: true]
			ifFalse: 
				[prompt := 'Enter filename to read a Assembly.  Use wildcards (*.asm) to get list of relevant Assembly files.'.
				newName := self fileName.
				newName := newName isNil 
							ifTrue: [Dialog requestFileName: prompt default: '*.asm*']
							ifFalse: 
								[originalDir := Filename currentDirectory directory.
								newDir := newName asFilename directory.
								newDir beCurrentDirectory.
								[Dialog requestFileName: prompt default: '*.asm*'] 
									ensure: [originalDir beCurrentDirectory]]].
	^newName</body>

<body package="xCAD" selector="inputFileDialog:filter:">inputFileDialog: objectString filter: filterString 
	| titleString filterArray filenameString newName prompt originalDir newDir |
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := #'Open &lt;1s&gt; File' &lt;&lt; #'CADSM.UI' 
							expandMacrosWith: objectString.
				filterArray := OrderedCollection new.
				filterArray add: (CommonFileFilter filter: filterString
							description: (#'&lt;2s&gt;  (&lt;1s&gt;)' &lt;&lt; #'CADSM.UI' expandMacrosWith: objectString
									with: filterString)).
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							openTitle: titleString
							filters: filterArray
							filename: filenameString
							mustExist: true]
			ifFalse: 
				[prompt := #'Enter filename to read a &lt;1s&gt;.  Use wildcards (&lt;2s&gt;) to get list of relevant &lt;1s&gt; files.' 
							&lt;&lt; #'CADSM.UI' expandMacrosWith: objectString with: filterString.
				newName := self fileName.
				newName := newName isNil 
							ifTrue: [Dialog requestFileName: prompt default: filterString]
							ifFalse: 
								[originalDir := Filename currentDirectory directory.
								newDir := newName asFilename directory.
								newDir beCurrentDirectory.
								[Dialog requestFileName: prompt default: filterString] 
									ensure: [originalDir beCurrentDirectory]]].
	^newName</body>

<body package="xCAD" selector="menuAllowZRotation">menuAllowZRotation
	interface createAllowZRotation</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	^menu</body>

<body package="xCAD" selector="menuDrawCircle">menuDrawCircle
	interface drawCircle</body>

<body package="xCAD" selector="menuDrawEllipse">menuDrawEllipse
	interface drawEllipse</body>

<body package="xCAD" selector="menuDrawLine">menuDrawLine
	interface drawLine</body>

<body package="xCAD" selector="menuDrawPolyline">menuDrawPolyline
	interface drawPolyline</body>

<body package="xCAD" selector="menuDrawRectangle">menuDrawRectangle
	interface drawRectangle</body>

<body package="xCAD" selector="menuDynamicForceTorqueGeneral">menuDynamicForceTorqueGeneral
	interface createDynamicForceTorqueGeneral</body>

<body package="xCAD" selector="menuDynamicForceTorqueInLine">menuDynamicForceTorqueInLine
	interface createDynamicsForceTorqueInLine</body>

<body package="xCAD" selector="menuDynamicGravity">menuDynamicGravity
	interface insertGravity</body>

<body package="xCAD" selector="menuEditAssemblySize">menuEditAssemblySize
	| magnification |
	magnification := Dialog prompt: 'Magnify Assembly by'
				defaultExpression: 1.0d printString.
	magnification isNil ifTrue: [^self].
	(magnification isReal and: [magnification positive]) 
		ifTrue: 
			[magnification ~= 1 
				ifTrue: 
					[(interface geoRootItem)
						magnifySelf: magnification asDouble;
						changed.
					interface projectWorld.
					self menuViewRegen]]
		ifFalse: [Dialog warn: 'Magnification must be a positive number.']</body>

<body package="xCAD" selector="menuEditCut">menuEditCut
	interface cut</body>

<body package="xCAD" selector="menuEditMarkerSize">menuEditMarkerSize
	interface editMarkerSize</body>

<body package="xCAD" selector="menuEditNotes">menuEditNotes
	self menuOpenNotesReadOnly: false</body>

<body package="xCAD" selector="menuEditPartSize">menuEditPartSize
	| geoPart |
	geoPart := interface soleSelection.
	(geoPart isNil or: [geoPart isPart not]) 
		ifTrue: 
			[Dialog warn: 'Select a part to change size.'.
			^nil].
	geoPart cadObject aSizeDialog</body>

<body package="xCAD" selector="menuEditUndo">menuEditUndo
	interface undo</body>

<body package="xCAD" selector="menuFileExit">menuFileExit
	self closeRequest</body>

<body package="xCAD" selector="menuFileNewAssembly">menuFileNewAssembly
	self changeRequest ifFalse: [^self].
	interface newAssemblyRoot</body>

<body package="xCAD" selector="menuFileNewPart">menuFileNewPart
	self changeRequest ifFalse: [^self].
	interface newPartRoot</body>

<body package="xCAD" selector="menuFileOpenAssembly">menuFileOpenAssembly
	| titleString filterArray filenameString newName readStream bos geoAssembly stack prompt originalDir newDir |
	self changeRequest ifFalse: [^self].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Open an Assembly'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.asm*' description: '*.asm*  (Assembly)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							openTitle: titleString
							filters: filterArray
							filename: filenameString
							mustExist: true]
			ifFalse: 
				[prompt := 'Enter filename to read a Assembly.  Use wildcards (*.asm) to get list of relevant Assembly files.'.
				newName := self fileName.
				newName := newName isNil 
							ifTrue: [Dialog requestFileName: prompt default: '*.asm*']
							ifFalse: 
								[originalDir := Filename currentDirectory directory.
								newDir := newName asFilename directory.
								newDir beCurrentDirectory.
								[Dialog requestFileName: prompt default: '*.asm*'] 
									ensure: [originalDir beCurrentDirectory]]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			readStream := newName asFilename readStream.
			
			[geoAssembly := 
					[bos := BinaryObjectStorage onOldNoScan: readStream.
					bos contents at: 1] 
							on: Error
							do: 
								[:ex | 
								ex localErrorString value = 'Invalid BOSS file' 
									ifTrue: [ex return: nil]
									ifFalse: [ex pass]]] 
					ensure: [readStream close].
			geoAssembly isNil 
				ifTrue: 
					[readStream := newName asFilename readStream.
					
					[stack := GeometryAsTextParser 
								parse: readStream contents cleanSourceFromSelf
								as: #asmt.
					geoAssembly := stack last] 
							valueNowOrOnUnwindDo: [readStream close]].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[interface deleteGEORootItem.
					interface geoRootItem: geoAssembly.
					interface createUpdateSelectGOfor: geoAssembly.
					interface fitAssemblyInPane.
					cadView invalidate.
					self isDirty: false]
				ifFalse: [Dialog warn: 'Error reading an assembly from file.']]</body>

<body package="xCAD" selector="menuFileOpenAssembly1">menuFileOpenAssembly1
	| titleString filterArray filenameString newName bos geoAssembly |
	self changeRequest ifFalse: [^self].
	titleString := 'Open an Assembly'.
	filterArray := OrderedCollection new.
	filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm  (Assembly)').
	filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
	filenameString := self fileName.
	filenameString := filenameString isNil
				ifTrue: ['']
				ifFalse: [filenameString asFilename tail].
	newName := CommonFileSelectionDialog
				openTitle: titleString
				filters: filterArray
				filename: filenameString
				mustExist: true.
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[self fileName: newName.
			bos := BinaryObjectStorage onOldNoScan: newName asFilename readStream.
			[geoAssembly := bos contents at: 1]
				valueNowOrOnUnwindDo: [bos close].
			(geoAssembly notNil and: [geoAssembly isAssembly])
				ifTrue: 
					[interface deleteGEORootItem.
					interface geoRootItem: geoAssembly.
					interface createUpdateSelectGOfor: geoAssembly.
					interface repairDamage.
					interface fitAssemblyInPane.
					self isDirty: false]
				ifFalse: [Dialog warn: 'Error reading an assembly from file.']]</body>

<body package="xCAD" selector="menuFileOpenAssembly2">menuFileOpenAssembly2
	| titleString filterArray filenameString newName readStream bos geoAssembly stack prompt originalDir newDir |
	self changeRequest ifFalse: [^self].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Open an Assembly'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.asm*' description: '*.asm*  (Assembly)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							openTitle: titleString
							filters: filterArray
							filename: filenameString
							mustExist: true]
			ifFalse: 
				[prompt := 'Enter filename to read a Assembly.  Use wildcards (*.asm) to get list of relevant Assembly files.'.
				newName := self fileName.
				newName := newName isNil 
							ifTrue: [Dialog requestFileName: prompt default: '*.asm*']
							ifFalse: 
								[originalDir := Filename currentDirectory directory.
								newDir := newName asFilename directory.
								newDir beCurrentDirectory.
								[Dialog requestFileName: prompt default: '*.asm*'] 
									ensure: [originalDir beCurrentDirectory]]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			readStream := newName asFilename readStream.
			
			[bos := BinaryObjectStorage onOldNoScan: readStream.
			geoAssembly := bos contents at: 1] 
					ensure: [readStream close].
			geoAssembly isNil 
				ifTrue: 
					[readStream := newName asFilename readStream.
					
					[stack := GeometryAsTextParser 
								parse: readStream contents cleanSourceFromSelf
								as: #asmt.
					geoAssembly := stack last] 
							valueNowOrOnUnwindDo: [readStream close]].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[interface deleteGEORootItem.
					interface geoRootItem: geoAssembly.
					interface createUpdateSelectGOfor: geoAssembly.
					interface fitAssemblyInPane.
					cadView invalidate.
					self isDirty: false]
				ifFalse: [Dialog warn: 'Error reading an assembly from file.']]</body>

<body package="xCAD" selector="menuFileOpenDXFNew">menuFileOpenDXFNew
	| newName geoAssembly |
	self changeRequest ifFalse: [^self].
	newName := self inputFileDialog: 'DXF' filter: '*.dxf'.
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			[geoAssembly := (CADSM.UI.DXF.DXFParser parse: newName) aAssembly] 
				on: Error
				do: [:ex | ex pass].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[interface deleteGEORootItem.
					interface geoRootItem: geoAssembly.
					interface createUpdateSelectGOfor: geoAssembly.
					interface fitAssemblyInPane.
					"					interface display isOpenGL: false."
					cadView invalidate.
					self isDirty: true]
				ifFalse: 
					[Dialog 
						warn: (#'Error reading DXF file. &lt;n&gt;If possible, please send the DXF file to askoh@cadsm.com for debugging.' 
								&lt;&lt; #'CADSM.UI') expandMacros]]</body>

<body package="xCAD" selector="menuFileOpenDXFUpdate">menuFileOpenDXFUpdate
	| newName geoAssembly |
	self changeRequest ifFalse: [^self].
	newName := self inputFileDialog: 'DXF' filter: '*.dxf'.
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			[geoAssembly := (CADSM.UI.DXF.DXFParser parse: newName) aAssembly] on: Error
				do: [:ex | ex pass].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[| geoRootItem |
					geoRootItem := interface geoRootItem.
					geoRootItem ifNil: 
							[interface geoRootItem: geoAssembly.
							interface createUpdateSelectGOfor: geoAssembly]
						ifNotNil: 
							[interface noSelections.
							geoRootItem cadObject release.
							geoRootItem preSave.
							geoAssembly anyParts copy do: 
									[:anyPart | 
									| oldPart |
									oldPart := geoRootItem anyParts 
												detect: [:aPart | anyPart name = aPart name]
												ifNone: [nil].
									oldPart ifNil: [geoRootItem addAnyPart: anyPart]
										ifNotNil: [oldPart aDXFBLOCK: anyPart aDXFBLOCK]].
							interface createUpdateSelectGOfor: geoRootItem].
					interface fitAssemblyInPane.
"					interface display isOpenGL: false."
					cadView invalidate.
					self isDirty: true]
				ifFalse: 
					[Dialog 
						warn: (#'Error reading DXF file. &lt;n&gt;If possible, please send the DXF file to askoh@cadsm.com for debugging.' 
								&lt;&lt; #'CADSM.UI') expandMacros]]</body>

<body package="xCAD" selector="menuFileOpenMOSESppo">menuFileOpenMOSESppo
	| geoRootItem titleString newName prompt mosesFrame readStream parser filterArray filenameString originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Open a MOSES output file'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.ppo' description: '*.ppo  (Assembly)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := self fileName.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename moniker , '.ppo'].
			newName := CommonFileSelectionDialog
						openTitle: titleString
						filters: filterArray
						filename: filenameString
						mustExist: true]
		ifFalse: 
			[prompt := 'Enter filename to read MOSES output.  Use wildcards (*.ppo) to get list of relevant Assembly files.'.
			newName := self fileName.
			newName := newName isNil
						ifTrue: [Dialog requestFileName: prompt default: '*.ppo']
						ifFalse: 
							[originalDir := Filename currentDirectory directory.
							newDir := newName asFilename directory.
							newDir beCurrentDirectory.
							[Dialog requestFileName: prompt default: '*.ppo']
								ensure: [originalDir beCurrentDirectory]]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[mosesFrame := [geoRootItem mosesFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			mosesFrame isNil
				ifTrue: [Dialog warn: 'The assembly (ground) needs a MOSESFrame. &lt;n&gt;No further processing.' expandMacros]
				ifFalse: 
					[readStream := newName asFilename readStream.
					
					[parser := StCAD.MOSES.Parser new.
					parser geoRootItem: geoRootItem.
					parser parse: readStream contents as: #ppo]
						valueNowOrOnUnwindDo: [readStream close]]]</body>

<body package="xCAD" selector="menuFileOpenPart">menuFileOpenPart
	self changeRequest ifFalse: [^self].
	interface fromFilePartRoot</body>

<body package="xCAD" selector="menuFileOpenSebertdat">menuFileOpenSebertdat
	| geoRootItem newName readStream parser filename |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[interface newAssemblyRoot.
			geoRootItem := interface geoRootItem].
	newName := self
				openTitle: 'Open a Sebert DAT file'
				fileExt: 'dat'
				description: 'Sebert'
				prompt: 'Enter filename to read Sebert template file. &lt;n&gt;Use wildcards (*.dat) to get list of relevant Sebert template files.'.
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[filename := newName asFilename.
			readStream := filename readStream.
			
			[parser := StCAD.Sebert.Parser new.
			parser geoRootItem: geoRootItem.
			parser parse: readStream contents as: #dat]
				valueNowOrOnUnwindDo: [readStream close].
			readStream := (filename directory construct: filename moniker , '.fkt') asFilename readStream.
			[parser parse: readStream contents as: #fkt]
				valueNowOrOnUnwindDo: [readStream close]]</body>

<body package="xCAD" selector="menuFileOpenSTEPNew">menuFileOpenSTEPNew
	| newName geoAssembly |
	self changeRequest ifFalse: [^self].
	newName := self inputFileDialog: 'STEP' filter: '*.ST*P'.
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			[geoAssembly := (CADSM.UI.STEP.STEPParser parse: newName) aAssembly] 
				on: Error
				do: [:ex | ex pass].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[interface deleteGEORootItem.
					interface geoRootItem: geoAssembly.
					interface createUpdateSelectGOfor: geoAssembly.
					interface fitAssemblyInPane.
					cadView invalidate.
					self isDirty: true]
				ifFalse: 
					[Dialog 
						warn: (#'Error reading STEP file. &lt;n&gt;If possible, please send the STEP file to askoh@cadsm.com for debugging.' 
								&lt;&lt; #'CADSM.UI') expandMacros]]</body>

<body package="xCAD" selector="menuFileOpenSTEPUpdate">menuFileOpenSTEPUpdate
	| newName geoAssembly |
	self changeRequest ifFalse: [^self].
	newName := self inputFileDialog: 'STEP' filter: '*.st*p'.
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			[geoAssembly := (CADSM.UI.STEP.STEPParser parse: newName) aAssembly] 
				on: Error
				do: [:ex | ex pass].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[| geoRootItem |
					geoRootItem := interface geoRootItem.
					geoRootItem ifNil: 
							[interface geoRootItem: geoAssembly.
							interface createUpdateSelectGOfor: geoAssembly]
						ifNotNil: 
							[interface noSelections.
							geoRootItem cadObject release.
							geoRootItem preSave.
							geoAssembly anyParts copy do: 
									[:anyPart | 
									| oldPart |
									oldPart := geoRootItem anyParts 
												detect: [:aPart | anyPart name = aPart name]
												ifNone: [nil].
									oldPart ifNil: [geoRootItem addAnyPart: anyPart]
										ifNotNil: [oldPart aNMT: anyPart aNMT]].
							interface createUpdateSelectGOfor: geoRootItem].
					interface fitAssemblyInPane.
					interface removeDisplayList.
					cadView invalidate.
					self isDirty: true]
				ifFalse: 
					[Dialog 
						warn: (#'Error reading STEP file. &lt;n&gt;If possible, please send the STEP file to askoh@cadsm.com for debugging.' 
								&lt;&lt; #'CADSM.UI') expandMacros]]</body>

<body package="xCAD" selector="menuFileSaveAsAssembly">menuFileSaveAsAssembly
	| geoRootItem titleString filterArray filenameString newName bos prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save an Assembly'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm  (Assembly)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := self fileName.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename moniker , '.asm'].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameString
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to save Assembly.&lt;n&gt;Use wildcards (*.asm) to get list of relevant Assembly files.' expandMacros.
			initName := (fileName notNil and: [fileName isEmpty not])
						ifTrue: [fileName asFilename moniker]
						ifFalse: ['*'].
			initName := initName , '.asm'.
			originalDir := Filename currentDirectory directory.
			newDir := fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: initName]
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[self fileName: newName.
			bos := BinaryObjectStorage onNew: fileName asFilename writeStream.
			
			[interface noSelections.
			geoRootItem cadObject release.
			geoRootItem preSave.
			geoRootItem container: nil.
			geoRootItem refFrame refFrame removeDependentFrame: geoRootItem refFrame.
			geoRootItem refFrame refFrame: nil.
			bos nextPut: geoRootItem.
			self isDirty: false]
				valueNowOrOnUnwindDo: [bos close].
			interface geoRootItem: geoRootItem.
			interface createUpdateSelectGOfor: geoRootItem]</body>

<body package="xCAD" selector="menuFileSaveAsAssembly1">menuFileSaveAsAssembly1
	| geoRootItem titleString filterArray filenameString newName bos prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save an Assembly'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.asm' description: '*.asm  (Assembly)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := self fileName.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename moniker , '.asm'].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameString
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to save Assembly.&lt;n&gt;Use wildcards (*.asm) to get list of relevant Assembly files.' expandMacros.
			initName := (fileName notNil and: [fileName isEmpty not])
						ifTrue: [fileName asFilename moniker]
						ifFalse: ['*'].
			initName := initName , '.asm'.
			originalDir := Filename currentDirectory directory.
			newDir := fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: initName]
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[self fileName: newName.
			bos := BinaryObjectStorage onNew: fileName asFilename writeStream.
			
			[interface noSelections.
			geoRootItem cadObject release.
			geoRootItem preSave.
			geoRootItem container: nil.
			geoRootItem refFrame refFrame removeDependentFrame: geoRootItem refFrame.
			geoRootItem refFrame refFrame: nil.
			bos nextPut: geoRootItem.
			self isDirty: false]
				valueNowOrOnUnwindDo: [bos close].
			interface geoRootItem: geoRootItem.
			interface createUpdateSelectGOfor: geoRootItem]</body>

<body package="xCAD" selector="menuFileSaveAsPart">menuFileSaveAsPart
	"geoPart cadObject release is not good because CADMarkers can 
	still be held on by CADJoints."
	"Use geoRootItem cadObject release to clear all cad objects."

	| geoRootItem geoPart titleString filterArray filenameString newName bos assembly prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoPart := interface soleSelection.
	(geoPart isNil or: [geoPart isPart not])
		ifTrue: 
			[Dialog warn: 'Select a part to be saved to file.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save a Part'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.prt' description: '*.prt  (Part)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := '&lt;1s&gt;.prt' expandMacrosWith: geoPart name.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename tail].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameString
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to save Part.&lt;n&gt;Use wildcards (*.prt) to get list of relevant Part files.' expandMacros.
			initName := '&lt;1s&gt;.prt' expandMacrosWith: geoPart name.
			originalDir := Filename currentDirectory directory.
			newDir := fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: initName]
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[bos := BinaryObjectStorage onNew: newName asFilename writeStream.
			
			[interface noSelections.
			geoRootItem cadObject release.
			geoRootItem preSave.
			assembly := geoPart container.
			geoPart container: nil.
			geoPart refFrame refFrame removeDependentFrame: geoPart refFrame.
			geoPart refFrame refFrame: nil.
			bos nextPut: geoPart]
				valueNowOrOnUnwindDo: [bos close].
			assembly addAnyPart: geoPart.
			interface createUpdateSelectGOfor: geoRootItem]</body>

<body package="xCAD" selector="menuFileSaveAsPart1">menuFileSaveAsPart1
	| geoPart prompt initName originalDir newDir newName bos assembly |
	geoPart := interface soleSelection.
	(geoPart isNil or: [geoPart isPart not])
		ifTrue: 
			[Dialog warn: 'Select a part to be saved to file.'.
			^nil].
	prompt := 'Enter filename to save Part.&lt;n&gt;Use wildcards (*.prt) to get list of relevant Part files.' expandMacros.
	initName := '&lt;1s&gt;.prt' expandMacrosWith: geoPart name.
	originalDir := Filename currentDirectory directory.
	newDir := fileName asFilename directory.
	newDir beCurrentDirectory.
	newName := [Dialog requestFileName: prompt default: initName]
				ensure: [originalDir beCurrentDirectory].
	newName = '' ifTrue: [^nil].	"	 
	self fileName: newName."
	bos := BinaryObjectStorage onNew: fileName asFilename writeStream.
	
	[interface noSelections.
	assembly := geoPart container.
	geoPart cadObject release.
	geoPart preSave.
	geoPart container: nil.
	geoPart refFrame refFrame removeDependentFrame: geoPart refFrame.
	geoPart refFrame refFrame: nil.
	bos nextPut: geoPart]
		valueNowOrOnUnwindDo: [bos close].
	assembly addAnyPart: geoPart.
	interface createUpdateSelectGOfor: geoPart</body>

<body package="xCAD" selector="menuFileSaveAsTextAssembly">menuFileSaveAsTextAssembly
	| geoRootItem titleString filterArray filenameString newName writeStream prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save an Assembly as Text'.
				filterArray := OrderedCollection new.
				filterArray add: (CommonFileFilter filter: '*.asmt'
							description: '*.asmt  (Assembly Text)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.asmt'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.asmt) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.asmt'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self fileName: newName.
			writeStream := newName asFilename writeStream.
			
			[writeStream 
				storeLevel: 0
				title: self longTitle
				object: geoRootItem.
			geoRootItem storeTimeSeriesOn: writeStream] 
					valueNowOrOnUnwindDo: [writeStream close]]</body>

<body package="xCAD" selector="menuFileSaveAsTextLMUPath">menuFileSaveAsTextLMUPath
	| geoRootItem titleString directoryNameString newName prompt initName northEastDownFrame geoKineIJ dataSeries eulerAngleszyxIJSeries series writeStream deck deckPDMSFrame up |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save Review Animation Path as Text'.
			directoryNameString := ''.
			newName := CommonDirectorySelectionDialog openTitle: titleString directoryName: directoryNameString]
		ifFalse: 
			[prompt := 'Enter directoryName to save Review Animation Path as text.&lt;n&gt;Use wildcards (*) to get list of directories.' expandMacros.
			initName := '*'.
			newName := Dialog requestDirectoryName: prompt default: initName].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[northEastDownFrame := [geoRootItem pdmsFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			northEastDownFrame isNil
				ifTrue: [Dialog warn: 'The assembly (ground) needs a PDMSFrame. &lt;n&gt;No path files are generated.' expandMacros]
				ifFalse: 
					[deck := interface partList detect: [:part | part name = #DECK].
					deckPDMSFrame := [deck pdmsFrame]
								on: Object notFoundSignal do: [:ex | ex return: nil].
					deckPDMSFrame notNil
						ifTrue: 
							[geoKineIJ := GEOKineIJ markerI: northEastDownFrame markerJ: deckPDMSFrame.
							geoKineIJ name: 'LMUA2'.
							dataSeries := geoKineIJ dataSeriesForChart.
							eulerAngleszyxIJSeries := dataSeries collect: [:kineIkineJ | kineIkineJ eulerAngleszyxIJ].
							GEOEulerAngles conditionSeries: eulerAngleszyxIJSeries.
							series := Array new: dataSeries size.
							1 to: series size
								do: 
									[:i | 
									| row data rIJI |
									row := OrderedCollection new: 7.
									data := dataSeries at: i.
									row add: data time.
									rIJI := data rIJI.
									row add: 0.0d.	"East"
									row add: 0.0d.	"North"
									up := -1000.0d * (rIJI at: 3).
									up := up &gt; 450.0d
												ifTrue: [0.0d]
												ifFalse: [up - 450.0d].
									row add: up.	"Up"
									row add: 0.0d.	"Bearing"
									row add: 0.0d.	"Elevation"
									row add: 0.0d.	"Roll"
									series at: i put: row].
							writeStream := (newName , geoKineIJ name , '.path') asFilename writeStream.
							
							[writeStream nextPutAll: '#rr animation path'; cr.
							writeStream nextPutAll: 'name'; space; nextPutAll: geoKineIJ name; cr.
							writeStream nextPutAll: 'points'; space; print: series size; cr.
							writeStream nextPutAll: 'units metric'; cr.
							writeStream nextPutAll: 'mode direction'; cr.
							writeStream nextPutAll: 'begin'; cr.
							series
								do: 
									[:row | 
									writeStream nextPutAll: (PrintConverter print: (row at: 1)
											formattedBy: '####.###'); space.
									2 to: 4 do: [:j | writeStream nextPutAll: (PrintConverter print: (row at: j)
												formattedBy: '##########.###'); space].
									writeStream nextPutAll: 'spline'; space.
									5 to: 7 do: [:j | writeStream nextPutAll: (PrintConverter print: (row at: j)
												formattedBy: '#######.######'); space].
									writeStream nextPutAll: 'spline'; space.
									writeStream nextPutAll: (PrintConverter print: 1000.0 formattedBy: '##########.###'); cr].
							writeStream nextPutAll: 'end'; cr]
								valueNowOrOnUnwindDo: [writeStream close]]]]</body>

<body package="xCAD" selector="menuFileSaveAsTextPDMSReview">menuFileSaveAsTextPDMSReview
	| geoRootItem titleString directoryNameString newName prompt initName writeStream northEastDownFrame partList geoKineIJ series dataSeries eulerAngleszyxIJSeries eulerAngleszyxIJi partPDMSFrame |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Save Review Animation Path as Text'.
			directoryNameString := ''.
			newName := CommonDirectorySelectionDialog openTitle: titleString directoryName: directoryNameString]
		ifFalse: 
			[prompt := 'Enter directoryName to save Review Animation Path as text.&lt;n&gt;Use wildcards (*) to get list of directories.' expandMacros.
			initName := '*'.
			newName := Dialog requestDirectoryName: prompt default: initName].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[northEastDownFrame := [geoRootItem pdmsFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			northEastDownFrame isNil
				ifTrue: [Dialog warn: 'The assembly (ground) needs a PDMSFrame. &lt;n&gt;No path files are generated.' expandMacros]
				ifFalse: 
					[partList := interface partList.
					partList
						do: 
							[:part | 
							partPDMSFrame := [part pdmsFrame]
										on: Object notFoundSignal do: [:ex | ex return: nil].
							partPDMSFrame notNil
								ifTrue: 
									[geoKineIJ := GEOKineIJ markerI: northEastDownFrame markerJ: partPDMSFrame.
									geoKineIJ name: part name.
									dataSeries := geoKineIJ dataSeriesForChart.
									eulerAngleszyxIJSeries := dataSeries collect: [:kineIkineJ | kineIkineJ eulerAngleszyxIJ].
									GEOEulerAngles conditionSeries: eulerAngleszyxIJSeries.
									series := Array new: dataSeries size.
									1 to: series size
										do: 
											[:i | 
											| row data rIJI |
											row := OrderedCollection new: 7.
											data := dataSeries at: i.
											row add: data time.
											rIJI := data rIJI.
											row add: 1000.0d * (rIJI at: 2).	"East"
											row add: 1000.0d * (rIJI at: 1).	"North"
											row add: -1000.0d * (rIJI at: 3).	"Up"
											eulerAngleszyxIJi := eulerAngleszyxIJSeries at: i.
											row add: (eulerAngleszyxIJi at: 1) radiansToDegrees.	"Bearing"
											row add: (eulerAngleszyxIJi at: 2) radiansToDegrees.	"Elevation"
											row add: (eulerAngleszyxIJi at: 3) radiansToDegrees.	"Roll"
											series at: i put: row].
									writeStream := (newName , geoKineIJ name , '.path') asFilename writeStream.
									
									[writeStream nextPutAll: '#rr animation path'; cr.
									writeStream nextPutAll: 'name'; space; nextPutAll: geoKineIJ name; cr.
									writeStream nextPutAll: 'points'; space; print: series size; cr.
									writeStream nextPutAll: 'units metric'; cr.
									writeStream nextPutAll: 'mode direction'; cr.
									writeStream nextPutAll: 'begin'; cr.
									series
										do: 
											[:row | 
											writeStream nextPutAll: (PrintConverter print: (row at: 1)
													formattedBy: '####.###'); space.
											2 to: 4 do: [:j | writeStream nextPutAll: (PrintConverter print: (row at: j)
														formattedBy: '##########.###'); space].
											writeStream nextPutAll: 'spline'; space.
											5 to: 7 do: [:j | writeStream nextPutAll: (PrintConverter print: (row at: j)
														formattedBy: '#######.######'); space].
											writeStream nextPutAll: 'spline'; space.
											writeStream nextPutAll: (PrintConverter print: 1000.0 formattedBy: '##########.###'); cr].
									writeStream nextPutAll: 'end'; cr]
										valueNowOrOnUnwindDo: [writeStream close]]]]]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRay">menuFileSaveAsTextPOVRay
	| geoRootItem titleString filterArray filenameString newName prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save an Assembly as POVRay'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.pov' description: '*.pov  (POVRay)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.pov'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.pov) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.pov'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self outputPOViniOn: newName.
			self outputPOVcamOn: newName.
			self outputPOVpovOn: newName.
			self outputPOVTimeSeriesOn: newName]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRay1">menuFileSaveAsTextPOVRay1
	| newName geoRootItem povrayFrame readStream parser dirName |
	newName := self
				openTitle: 'Open a POV-Ray template file'
				fileExt: 'povt'
				description: 'POV-Ray'
				prompt: 'Enter filename to read POV-Ray template file. &lt;n&gt;Use wildcards (*.povt) to get list of relevant POV-Ray template files.'.
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[geoRootItem := interface geoRootItem.
			povrayFrame := [geoRootItem povrayFrame]
						on: Object notFoundSignal do: [:ex | ex return: nil].
			povrayFrame isNil
				ifTrue: [Dialog warn: 'The assembly (ground) needs a POV-Ray Frame. &lt;n&gt;No further processing.' expandMacros]
				ifFalse: 
					[readStream := newName asFilename readStream.
					
					[parser := StCAD.POVRay.Parser new.
					parser geoRootItem: geoRootItem.
					parser parse: readStream contents as: #povt]
						valueNowOrOnUnwindDo: [readStream close].
					dirName := self
								dialogTitle: 'Select directory to save POV-Ray files'
								directory: ''
								prompt: 'Enter directoryName to save POV-Ray files.&lt;n&gt;Use wildcards (*) to get list of directories.'
								directoryB: '*'.
					(dirName notNil and: [dirName isEmpty not])
						ifTrue: [parser outputPOVseriesName: newName asFilename moniker in: dirName]]]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRay2">menuFileSaveAsTextPOVRay2
	| geoRootItem titleString filterArray filenameString newName writeStream prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save an Assembly as POVRay'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.pov' description: '*.pov  (POVRay)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.pov'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.pov) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.pov'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[writeStream := newName asFilename writeStream.
			
			[writeStream storePOVLevel: 0
				title: '//freeCAD: 3D CAD with Motion Simulation  by  askoh.com

#include "colors.inc" 
#include "glass.inc"
#include "finish.inc"
#include "textures.inc" 

camera {
  direction &lt; 0, 0, -1&gt;    //-1 = right hand rule. 1 = left hand rule.
  up    &lt; 0, 1, 0&gt;            //Do not change.
  right   &lt; 4/3, 0, 0&gt;         //Must equal Width/Height ratio of the image.
  location &lt; 10, 10, 10&gt;  //Camera location.
  sky   &lt;0,1,0&gt;              //The sky vector will always be up in the image.
  look_at  &lt;0, 0, 0&gt;         //Focus of camera view.
  angle 15                     //Zoom
}

light_source {
  &lt; 10, 10, 10&gt;
  color red 1.0  green 1.0  blue 1.0
}

'.
			geoRootItem storePOVOn: writeStream level: 1] 
					valueNowOrOnUnwindDo: [writeStream close].
			writeStream := (newName asFilename moniker , '.inc') asFilename 
						writeStream.
			
			[writeStream storePOVLevel: 0
				title: '//freeCAD: 3D CAD with Motion Simulation  by  askoh.com'.
			geoRootItem storePOVTimeSeriesOn: writeStream] 
					valueNowOrOnUnwindDo: [writeStream close]]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRay3">menuFileSaveAsTextPOVRay3
	| geoRootItem titleString filterArray filenameString newName writeStream prompt initName originalDir newDir fullRect viewAngleDeg cameraDist centerOfView cameraVertical cameraLocation |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save an Assembly as POVRay'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.pov' description: '*.pov  (POVRay)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.pov'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.pov) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.pov'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[writeStream := newName asFilename writeStream.
			
			[writeStream storePOVLevel: 1
				title: '//freeCAD: 3D CAD with Motion Simulation  by  askoh.com

#include "colors.inc" 
#include "glass.inc"
#include "finish.inc"
#include "textures.inc" 

camera {
  direction &lt; 0, 0, -1&gt;    //-1 = right hand rule. 1 = left hand rule.
  up    &lt; 0, 1, 0&gt;            //Do not change.
  right   &lt; 4/3, 0, 0&gt;         //Must equal Width/Height ratio of the image.'.
			fullRect := interface fullProjectedRectangle.
			viewAngleDeg := 20.
			cameraDist := fullRect extent r / 2 
						/ (viewAngleDeg degreesToRadians / 2) tan.
			cameraDist := 1.2 * cameraDist.
			centerOfView := interface a3DCenter.
			cameraVertical := interface projectionVertical.
			cameraLocation := centerOfView - (cameraDist * interface projectionAxis).
			cameraLocation := cameraLocation collect: [:coord | coord printForExport].
			cameraVertical := cameraVertical collect: [:coord | coord printForExport].
			centerOfView := centerOfView collect: [:coord | coord printForExport].
			writeStream storePOVLevel: 1
				title: ('  location %&lt;&lt;1s&gt;,&lt;2s&gt;,&lt;3s&gt;&gt;  //Camera location.' 
						expandMacrosWithArguments: cameraLocation).
			writeStream storePOVLevel: 1
				title: ('  sky %&lt;&lt;1s&gt;,&lt;2s&gt;,&lt;3s&gt;&gt;  //The sky vector will always be up in the image.' 
						expandMacrosWithArguments: cameraVertical).
			writeStream storePOVLevel: 1
				title: ('  look_at %&lt;&lt;1s&gt;,&lt;2s&gt;,&lt;3s&gt;&gt;  //Focus of camera view.' 
						expandMacrosWithArguments: centerOfView).
			writeStream storePOVLevel: 1
				title: ('  angle &lt;1s&gt;  //Zoom' expandMacrosWith: viewAngleDeg).
			writeStream storePOVLevel: 1
				title: ('}

light_source {
  %&lt;&lt;1s&gt;,&lt;2s&gt;,&lt;3s&gt;&gt;
  color red 1.0  green 1.0  blue 1.0
}
' 
						expandMacrosWithArguments: cameraLocation).
			geoRootItem storePOVOn: writeStream level: 1] 
					valueNowOrOnUnwindDo: [writeStream close].
			writeStream := (newName asFilename moniker , '.inc') asFilename 
						writeStream.
			
			[writeStream storePOVLevel: 0
				title: '//freeCAD: 3D CAD with Motion Simulation  by  askoh.com'.
			geoRootItem storePOVTimeSeriesOn: writeStream] 
					valueNowOrOnUnwindDo: [writeStream close]]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRayCurrent">menuFileSaveAsTextPOVRayCurrent
	| newName |
	newName := self openFileDialogPOVRay.
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[self outputPOViniCurrentOn: newName.
			self outputPOVcamOn: newName.
			self outputPOVpovOn: newName.
			self outputPOVdatCurrentOn: newName]</body>

<body package="xCAD" selector="menuFileSaveAsTextPOVRaySeries">menuFileSaveAsTextPOVRaySeries
	| newName |
	(interface geoRootItem notNil and: [interface timeSeries notNil]) 
		ifTrue: 
			[newName := self openFileDialogPOVRay.
			(newName notNil and: [newName isEmpty not]) 
				ifTrue: 
					[self outputPOViniOn: newName.
					self outputPOVcamOn: newName.
					self outputPOVpovOn: newName.
					self outputPOVTimeSeriesOn: newName]]
		ifFalse: [Dialog warn: 'Assembly has no simulation data.']</body>

<body package="xCAD" selector="menuFileSaveAsTextRobotAxes">menuFileSaveAsTextRobotAxes
	| geoRootItem titleString filterArray filenameString newName prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save Robot Axes as Text'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.rob' description: '*.rob  (Robot Axes)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.rob'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.rob) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.rob'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: [self outputRobotAxesOn: newName]</body>

<body package="xCAD" selector="menuInsertAssembly">menuInsertAssembly
	| titleString filterArray filenameString newName readStream bos geoAssembly stack prompt originalDir newDir geoRootItem |
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Open an Assembly'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.asm*' description: '*.asm*  (Assembly)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							openTitle: titleString
							filters: filterArray
							filename: filenameString
							mustExist: true]
			ifFalse: 
				[prompt := 'Enter filename to read a Assembly.  Use wildcards (*.asm) to get list of relevant Assembly files.'.
				newName := self fileName.
				newName := newName isNil 
							ifTrue: [Dialog requestFileName: prompt default: '*.asm*']
							ifFalse: 
								[originalDir := Filename currentDirectory directory.
								newDir := newName asFilename directory.
								newDir beCurrentDirectory.
								[Dialog requestFileName: prompt default: '*.asm*'] 
									ensure: [originalDir beCurrentDirectory]]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[
			[readStream := newName asFilename readStream.
			
			[bos := BinaryObjectStorage onOldNoScan: readStream.
			geoAssembly := bos contents at: 1] 
					valueNowOrOnUnwindDo: [readStream close]] 
					on: Error
					do: [:ex | ex return].
			geoAssembly isNil 
				ifTrue: 
					[readStream := newName asFilename readStream.
					
					[stack := GeometryAsTextParser 
								parse: readStream contents cleanSourceFromSelf
								as: #asmt.
					geoAssembly := stack last] 
							valueNowOrOnUnwindDo: [readStream close]].
			(geoAssembly notNil and: [geoAssembly isAssembly]) 
				ifTrue: 
					[geoRootItem := interface geoRootItem.
					geoRootItem insertAssembly: geoAssembly.
					interface createUpdateSelectGOfor: geoRootItem.
					interface fitAssemblyInPane.
					cadView invalidate.
					self isDirty: false]
				ifFalse: [Dialog warn: 'Error reading an assembly from file.']]</body>

<body package="xCAD" selector="menuInsertFeatureExtrusion">menuInsertFeatureExtrusion
	interface createExtrusion</body>

<body package="xCAD" selector="menuInsertFrameOfClass:">menuInsertFrameOfClass: frameClass 
	"Create a marker on a selected plane."

	| selectedGEOs plane name geoMarker |
	selectedGEOs := interface selectedGEOs.
	(selectedGEOs isEmpty not
		and: 
			[plane := selectedGEOs soleSelection.
			plane isPlanar])
		ifTrue: 
			[name := interface promptUserForMarkerNameIn: plane anyPart.
			name isEmpty not
				ifTrue: 
					[geoMarker := frameClass new.
					geoMarker name: name.
					plane addMarker: geoMarker.
					interface createUpdateSelectGOfor: geoMarker.
					plane isFace not ifTrue: [plane release]]]
		ifFalse: [Dialog warn: 'Select a face or a plane. Then insert a new marker.']</body>

<body package="xCAD" selector="menuInsertMarker">menuInsertMarker
	interface insertMarker</body>

<body package="xCAD" selector="menuInsertMOSESFrame">menuInsertMOSESFrame
	self menuInsertFrameOfClass: StCAD.MOSES.Frame</body>

<body package="xCAD" selector="menuInsertPartDXF">menuInsertPartDXF
	| plane aAssembly name newName aDXFAssembly |
	interface := self interface.
	interface hasValidActiveSketch 
		ifTrue: 
			[Dialog 
				warn: 'Complete the part with an active sketch. Then insert a new part.'.
			^interface].
	(interface selectedGEOs isEmpty not and: 
			[plane := interface selectedGEOs soleSelection.
			plane isPlanar and: [plane container isAssembly]]) 
		ifTrue: 
			[aAssembly := plane assembly.
			name := interface promptUserForPartNameIn: aAssembly.
			name isEmpty not 
				ifTrue: 
					[newName := self inputFileDialog: 'DXF' filter: '*.dxf'.
					(newName notNil and: [newName isEmpty not]) 
						ifTrue: 
							[[aDXFAssembly := (CADSM.UI.DXF.DXFParser parse: newName) aAssembly] on: Error
								do: [:ex | ex pass].
							(aDXFAssembly notNil and: [aDXFAssembly isAssembly]) 
								ifTrue: 
									[| aPart aDXFBLOCK aMassMarker |
									aPart := GEOPart new.
									aPart name: name.
									aPart refFrame rFfF: plane refFrame rFfF aAFf: plane refFrame aAFf.
									plane release.
									aDXFBLOCK := CADSM.UI.DXF.DXFBLOCK new.
									aDXFAssembly anyParts copy do: 
											[:anyPart | 
											| aaDXFBLOCK aaRefFrame |
											aaDXFBLOCK := anyPart aDXFBLOCK.
											aaRefFrame := aaDXFBLOCK aRefFrame.
											aaRefFrame rFfF: aaRefFrame rOfO aAFf: aaRefFrame aAOf.
											aDXFBLOCK addGraphic: aaDXFBLOCK].
									aDXFBLOCK calcBoundingBox.
									aPart aDXFBLOCK: aDXFBLOCK.
									aMassMarker := StCAD.StGeo.GEOMassMarker new.
									aMassMarker name: 'MassMarker'.
									aMassMarker refFrame rFfF: aDXFBLOCK aBoundingBox center
										aAFf: (StMFullMatrix identity: 3).
									aPart aMassMarker: aMassMarker.
									aAssembly addAnyPart: aPart.
									interface createUpdateSelectGOfor: aPart.
									self isDirty: true]
								ifFalse: 
									[Dialog 
										warn: (#'Error reading DXF file. &lt;n&gt;If possible, please send the DXF file to askoh@cadsm.com for debugging.' 
												&lt;&lt; #'CADSM.UI') expandMacros]]]]
		ifFalse: 
			[Dialog warn: 'Select an assembly. Select a plane. Then insert a new part']</body>

<body package="xCAD" selector="menuInsertPartFile">menuInsertPartFile
	interface insertPartFile</body>

<body package="xCAD" selector="menuInsertPartNew">menuInsertPartNew
	interface insertPart</body>

<body package="xCAD" selector="menuInsertPartSTEP">menuInsertPartSTEP
	| plane aAssembly name newName aSTEPAssembly |
	interface := self interface.
	interface hasValidActiveSketch 
		ifTrue: 
			[Dialog 
				warn: 'Complete the part with an active sketch. Then insert a new part.'.
			^interface].
	(interface selectedGEOs isEmpty not and: 
			[plane := interface selectedGEOs soleSelection.
			plane isPlanar and: [plane container isAssembly]]) 
		ifTrue: 
			[aAssembly := plane assembly.
			name := interface promptUserForPartNameIn: aAssembly.
			name isEmpty not 
				ifTrue: 
					[newName := self inputFileDialog: 'STEP' filter: '*.st*p'.
					(newName notNil and: [newName isEmpty not]) 
						ifTrue: 
							[[aSTEPAssembly := (CADSM.UI.STEP.STEPParser parse: newName) aAssembly] 
								on: Error
								do: [:ex | ex pass].
							(aSTEPAssembly notNil and: [aSTEPAssembly isAssembly]) 
								ifTrue: 
									[| aPart |
									aPart := aSTEPAssembly anyParts soleItem.
									aAssembly addAnyPart: aPart.
									interface createUpdateSelectGOfor: aPart.
									self isDirty: true]
								ifFalse: 
									[Dialog 
										warn: (#'Error reading STEP file. &lt;n&gt;If possible, please send the STEP file to askoh@cadsm.com for debugging.' 
												&lt;&lt; #'CADSM.UI') expandMacros]]]]
		ifFalse: 
			[Dialog warn: 'Select an assembly. Select a plane. Then insert a new part']</body>

<body package="xCAD" selector="menuInsertPDMSFrame">menuInsertPDMSFrame
	self menuInsertFrameOfClass: StCAD.PDMS.Frame</body>

<body package="xCAD" selector="menuInsertPOVRayFrame">menuInsertPOVRayFrame
	self menuInsertFrameOfClass: StCAD.POVRay.Frame</body>

<body package="xCAD" selector="menuInsertSketch">menuInsertSketch
	interface insertSketch</body>

<body package="xCAD" selector="menuInspect">menuInspect
	self inspect</body>

<body package="xCAD" selector="menuJointAngle">menuJointAngle
	interface createJointAngle</body>

<body package="xCAD" selector="menuJointConstantVelocityZ">menuJointConstantVelocityZ
	interface createJointConstantVelocityZ</body>

<body package="xCAD" selector="menuJointCurveOnCurve">menuJointCurveOnCurve
	interface createJointCurveOnCurve</body>

<body package="xCAD" selector="menuJointCylindricalZ">menuJointCylindricalZ
	interface createJointCylindricalZ</body>

<body package="xCAD" selector="menuJointCylSph">menuJointCylSph
	interface createJointCylSph</body>

<body package="xCAD" selector="menuJointFixed">menuJointFixed
	interface createJointFixed</body>

<body package="xCAD" selector="menuJointGear">menuJointGear
	interface createJointGear</body>

<body package="xCAD" selector="menuJointLineInPlaneXY">menuJointLineInPlaneXY
	interface createJointLineInPlaneXY</body>

<body package="xCAD" selector="menuJointNoRotation">menuJointNoRotation
	interface createJointNoRotation</body>

<body package="xCAD" selector="menuJointParallelGear">menuJointParallelGear
	interface createJointParallelGear</body>

<body package="xCAD" selector="menuJointParallelZ">menuJointParallelZ
	interface createJointParallelZ</body>

<body package="xCAD" selector="menuJointPerpendicularZ">menuJointPerpendicularZ
	interface createJointPerpendicularZ</body>

<body package="xCAD" selector="menuJointPlanarXY">menuJointPlanarXY
	interface createJointPlanarXY</body>

<body package="xCAD" selector="menuJointPointInLineZ">menuJointPointInLineZ
	interface createJointPointInLineZ</body>

<body package="xCAD" selector="menuJointPointInPlaneXY">menuJointPointInPlaneXY
	interface createJointPointInPlaneXY</body>

<body package="xCAD" selector="menuJointRackXAndPinionZ">menuJointRackXAndPinionZ
	interface createJointRackXAndPinionZ</body>

<body package="xCAD" selector="menuJointRevCyl">menuJointRevCyl
	interface createJointRevCyl</body>

<body package="xCAD" selector="menuJointRevoluteZ">menuJointRevoluteZ
	interface createJointRevoluteZ</body>

<body package="xCAD" selector="menuJointScrewZ">menuJointScrewZ
	interface createJointScrewZ</body>

<body package="xCAD" selector="menuJointSpherical">menuJointSpherical
	interface createJointSpherical</body>

<body package="xCAD" selector="menuJointSphSph">menuJointSphSph
	interface createJointSphSph</body>

<body package="xCAD" selector="menuJointTranslationalZ">menuJointTranslationalZ
	interface createJointTranslationalZ</body>

<body package="xCAD" selector="menuJointUniversalZ">menuJointUniversalZ
	interface createJointUniversalZ</body>

<body package="xCAD" selector="menuKinematicCoupler">menuKinematicCoupler
	Dialog warn: 'Not yet implemented.'</body>

<body package="xCAD" selector="menuKinematicICZeroAllVelocities">menuKinematicICZeroAllVelocities
	interface zeroAllVelocities</body>

<body package="xCAD" selector="menuKinematicIJCreate">menuKinematicIJCreate
	interface createKinematicIJ</body>

<body package="xCAD" selector="menuKinematicIJSelectList">menuKinematicIJSelectList
	| col sc |
	col := OrderedCollection new.
	interface kineIJList do: [:kineIJ | col add: kineIJ fullName -&gt; kineIJ].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | [interface soleSelection: a value]])</body>

<body package="xCAD" selector="menuKinematicKineIJCreate">menuKinematicKineIJCreate
	interface createKinematicIJ</body>

<body package="xCAD" selector="menuKinematicKineIJRobotAxis">menuKinematicKineIJRobotAxis
	interface selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADRobotAxisGO
				name: 'RobotAxis')</body>

<body package="xCAD" selector="menuMotionGeneral">menuMotionGeneral
	interface createMotionGeneral</body>

<body package="xCAD" selector="menuMotionGravity">menuMotionGravity
	interface insertGravity</body>

<body package="xCAD" selector="menuMotionJointSelectList">menuMotionJointSelectList
	| col sc |
	col := OrderedCollection new.
	interface jointList do: [:joint | col add: joint fullName -&gt; joint].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | [interface soleSelection: a value]])</body>

<body package="xCAD" selector="menuMotionMassList">menuMotionMassList
	| block |
	block := [:geoItem | MessageSend
				receiver: CADMassMarkerDirectionDialog
				selector: #openOn:withSpec:
				arguments: (Array with: geoItem with: #massMarkerWindowSpec)].
	^self createMenuFor: interface massMarkerList actionBlock: block</body>

<body package="xCAD" selector="menuMotionMassList1">menuMotionMassList1
	| col sc |
	col := OrderedCollection new.
	interface partList do: [:part | col add: part name -&gt; part].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | MessageSend
					receiver: CADMassMarkerDirectionDialog
					selector: #openOn:withSpec:
					arguments: (Array with: a value massMarker with: #massMarkerWindowSpec)])</body>

<body package="xCAD" selector="menuMotionMotionSelectList">menuMotionMotionSelectList
	| col sc |
	col := OrderedCollection new.
	interface motionList do: [:motion | col add: motion fullName -&gt; motion].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | [interface soleSelection: a value]])</body>

<body package="xCAD" selector="menuMotionRotationalZ">menuMotionRotationalZ
	interface createMotionRotationalZ</body>

<body package="xCAD" selector="menuMotionTranslationalZ">menuMotionTranslationalZ
	interface createMotionTranslationalZ</body>

<body package="xCAD" selector="menuOpenNotesReadOnly:">menuOpenNotesReadOnly: readOnly 
	| geoRootItem app appWindow selfWindow |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	app := StCAD.StGeo.NotesEditor new.
	app geoItem: geoRootItem.
	app openInterface: (readOnly
			ifTrue: [#readOnlyWindowSpec]
			ifFalse: [#windowSpec]).
	appWindow := app builder window.
	appWindow label: ('&lt;1s&gt; Notes        &lt;2s&gt;' expandMacrosWith: geoRootItem name with: StCAD.StDoc.AdData adTitle title).
	builder notNil
		ifTrue: 
			[appWindow application: self.
			appWindow beSlave.
			selfWindow := builder window.
			selfWindow application: self.
			selfWindow beMaster]</body>

<body package="xCAD" selector="menuPlotJointList">menuPlotJointList
	^self createMenuOfPlotsFor: interface jointList</body>

<body package="xCAD" selector="menuPlotKineIJList">menuPlotKineIJList
	^self createMenuOfPlotsFor: interface kineIJList</body>

<body package="xCAD" selector="menuPlotMarkerList">menuPlotMarkerList
	^self createMenuOfPlotsFor: interface markerList</body>

<body package="xCAD" selector="menuPlotMotionList">menuPlotMotionList
	^self createMenuOfPlotsFor: interface motionList</body>

<body package="xCAD" selector="menuPlotPartList">menuPlotPartList
	^self createMenuOfPlotsFor: interface massMarkerList</body>

<body package="xCAD" selector="menuSelectAssemblyList">menuSelectAssemblyList
	| col sc |
	col := OrderedCollection new.
	interface assemblyList do: [:assembly | col add: assembly fullName -&gt; assembly].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | [interface soleSelection: a value]])</body>

<body package="xCAD" selector="menuSelectMarkerList">menuSelectMarkerList
	| col sc |
	col := OrderedCollection new.
	interface markerList do: [:marker | col add: marker fullName -&gt; marker].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | [interface soleSelection: a value]])</body>

<body package="xCAD" selector="menuSelectPartList">menuSelectPartList
	| col sc |
	col := OrderedCollection new.
	interface partList do: [:part | col add: part fullName -&gt; part].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:a1 :a2 | a1 key &lt;= a2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:a | a key])
		lines: Array new
		values: (col collect: [:a | MessageSend
					receiver: interface
					selector: #soleSelection:
					argument: a value])</body>

<body package="xCAD" selector="menuSelectPlaneRotatex180">menuSelectPlaneRotatex180
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 180.0d degreesToRadians
				with: 0.0d
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatex270">menuSelectPlaneRotatex270
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 270.0d degreesToRadians
				with: 0.0d
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatex90">menuSelectPlaneRotatex90
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 90.0d degreesToRadians
				with: 0.0d
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatey180">menuSelectPlaneRotatey180
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 180.0d degreesToRadians
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatey270">menuSelectPlaneRotatey270
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 270.0d degreesToRadians
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatey90">menuSelectPlaneRotatey90
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 90.0d degreesToRadians
				with: 0.0d) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatez180">menuSelectPlaneRotatez180
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 0.0d
				with: 180.0d degreesToRadians) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatez270">menuSelectPlaneRotatez270
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 0.0d
				with: 270.0d degreesToRadians) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneRotatez90">menuSelectPlaneRotatez90
	| aA |
	aA := (GEOEulerAnglesxyz
				with: 0.0d
				with: 0.0d
				with: 90.0d degreesToRadians) aA.
	interface selectPlane: aA</body>

<body package="xCAD" selector="menuSelectPlaneXrightYup">menuSelectPlaneXrightYup
	interface selectXrightYupPlane</body>

<body package="xCAD" selector="menuSelectPlaneXrightZdown">menuSelectPlaneXrightZdown
	interface selectXrightZdownPlane</body>

<body package="xCAD" selector="menuSelectPlaneYupZleft">menuSelectPlaneYupZleft
	interface selectYupZleftPlane</body>

<body package="xCAD" selector="menuSelectSketchList">menuSelectSketchList
	| col sc |
	col := OrderedCollection new.
	interface sketchList do: [:sketch | col add: sketch fullName -&gt; sketch].
	col := col asArray.
	sc := SequenceableCollectionSorter on: col using: [:association1 :association2 | association1 key &lt;= association2 key].
	sc sort.
	^Menu
		labelArray: (col collect: [:association | association key])
		lines: Array new
		values: (col collect: [:association | [interface selectActiveSketch: association value]])</body>

<body package="xCAD" selector="menuSimulationAnimation">menuSimulationAnimation
	self animationWindowRaise</body>

<body package="xCAD" selector="menuSimulationDynamic">menuSimulationDynamic
	interface startDynamic</body>

<body package="xCAD" selector="menuSimulationKinematic">menuSimulationKinematic
	interface startKinematic</body>

<body package="xCAD" selector="menuSimulationPreviousAssembledState">menuSimulationPreviousAssembledState
	interface updateFromInitiallyAssembledState</body>

<body package="xCAD" selector="menuSimulationPreviousInputState">menuSimulationPreviousInputState
	interface updateFromInputState</body>

<body package="xCAD" selector="menuSimulationQuasiStatic">menuSimulationQuasiStatic
	interface startQuasiStatic</body>

<body package="xCAD" selector="menuSimulationRestoreInitialConditions">menuSimulationRestoreInitialConditions
	interface updateFromInputState</body>

<body package="xCAD" selector="menuSimulationStop">menuSimulationStop
	interface stopSimulation</body>

<body package="xCAD" selector="menuSimulationTransient">menuSimulationTransient
	interface startTransient</body>

<body package="xCAD" selector="menuSimulationZeroAllVelocities">menuSimulationZeroAllVelocities
	interface zeroAllVelocities</body>

<body package="xCAD" selector="menuTorqueGeneral">menuTorqueGeneral
	interface createTorqueGeneral</body>

<body package="xCAD" selector="menuTorqueSpringDamper">menuTorqueSpringDamper
	interface createTorqueSpringDamper</body>

<body package="xCAD" selector="menuTreeView">menuTreeView
	| menu |
	menu := self class menuTreeView.
	^menu</body>

<body package="xCAD" selector="menuViewNotes">menuViewNotes
	self menuOpenNotesReadOnly: true</body>

<body package="xCAD" selector="menuViewRegen">menuViewRegen
	interface removeDisplayList.
	cadView invalidate</body>

<body package="xCAD" selector="menuViewSolid">menuViewSolid
	interface display isOpenGL: true.
	cadView invalidate</body>

<body package="xCAD" selector="menuViewTiltRotatePart">menuViewTiltRotatePart
	interface tiltRotatePart</body>

<body package="xCAD" selector="menuViewTiltRotateWorld">menuViewTiltRotateWorld
	self adOpportunity.
	interface tiltRotateWorld</body>

<body package="xCAD" selector="menuViewTranscript">menuViewTranscript
	self textCollectorWindowRaise</body>

<body package="xCAD" selector="menuViewWireframe">menuViewWireframe
	interface display isOpenGL: false.
	cadView invalidate</body>

<body package="xCAD" selector="menuViewXrightYup">menuViewXrightYup
	self adOpportunity.
	interface viewXrightYup</body>

<body package="xCAD" selector="menuViewXrightZdown">menuViewXrightZdown
	self adOpportunity.
	interface viewXrightZdown</body>

<body package="xCAD" selector="menuViewYupQuadmpm">menuViewYupQuadmpm
	self adOpportunity.
	interface viewYupQuadmpm</body>

<body package="xCAD" selector="menuViewYupQuadmpp">menuViewYupQuadmpp
	self adOpportunity.
	interface viewYupQuadmpp</body>

<body package="xCAD" selector="menuViewYupQuadppm">menuViewYupQuadppm
	self adOpportunity.
	interface viewYupQuadppm</body>

<body package="xCAD" selector="menuViewYupQuadppp">menuViewYupQuadppp
	self adOpportunity.
	interface viewYupQuadppp</body>

<body package="xCAD" selector="menuViewYupXleft">menuViewYupXleft
	self adOpportunity.
	interface viewYupXleft</body>

<body package="xCAD" selector="menuViewYupXright">menuViewYupXright
	self adOpportunity.
	interface viewYupXright</body>

<body package="xCAD" selector="menuViewYupZleft">menuViewYupZleft
	self adOpportunity.
	interface viewYupZleft</body>

<body package="xCAD" selector="menuViewYupZright">menuViewYupZright
	self adOpportunity.
	interface viewYupZright</body>

<body package="xCAD" selector="menuViewZoomIn">menuViewZoomIn
	self adOpportunity.
	interface zoomIn</body>

<body package="xCAD" selector="menuViewZoomOut">menuViewZoomOut
	self adOpportunity.
	interface zoomOut</body>

<body package="xCAD" selector="menuViewZupQuadmmp">menuViewZupQuadmmp
	self adOpportunity.
	interface viewZupQuadmmp</body>

<body package="xCAD" selector="menuViewZupQuadmpp">menuViewZupQuadmpp
	self adOpportunity.
	interface viewZupQuadmpp</body>

<body package="xCAD" selector="menuViewZupQuadpmp">menuViewZupQuadpmp
	self adOpportunity.
	interface viewZupQuadpmp</body>

<body package="xCAD" selector="menuViewZupQuadppp">menuViewZupQuadppp
	self adOpportunity.
	interface viewZupQuadppp</body>

<body package="xCAD" selector="menuViewZupXleft">menuViewZupXleft
	self adOpportunity.
	interface viewZupXleft</body>

<body package="xCAD" selector="menuViewZupXright">menuViewZupXright
	self adOpportunity.
	interface viewZupXright</body>

<body package="xCAD" selector="menuViewZupYleft">menuViewZupYleft
	self adOpportunity.
	interface viewZupYleft</body>

<body package="xCAD" selector="menuViewZupYright">menuViewZupYright
	self adOpportunity.
	interface viewZupYright</body>

<body package="xCAD" selector="openExplainFile:label:">openExplainFile: aFilename label: labelString 
	| filepath newLabelString |
	filepath := (Filename fromComponents: #('resource' 'explain'))
				construct: aFilename.
	newLabelString := labelString , '                ' , StCAD.StDoc.AdData adTitle title.
	[self openReadOnlyFile: filepath label: newLabelString]
		on: OsInaccessibleError
		do: 
			[:ex | 
			| dirString |
			dirString := (Filename fromComponents: #('resource' 'explain')) asString.
			Dialog warn: ('All Explain files (*.sdoc) should be in the subsubdirectory ''&lt; 1s &gt;''. &lt;n&gt;When unzipping freecad*.zip or cadsm*.zip and patch*.zip make sure that subdirectory information are preserved. &lt;n&gt;Otherwise, create subsubdirectory ''&lt; 1s &gt;'' and move all *.sdoc into it.' expandMacrosWith: dirString)]</body>

<body package="xCAD" selector="openFileDialogPOVRay">openFileDialogPOVRay
	| geoRootItem titleString filterArray filenameString newName prompt initName originalDir newDir |
	geoRootItem := interface geoRootItem.
	geoRootItem isNil 
		ifTrue: 
			[Dialog warn: 'The root item is nil.'.
			^nil].
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Save an Assembly as POVRay'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.pov' description: '*.pov  (POVRay)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := self fileName.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename moniker , '.pov'].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to save Assembly as text.&lt;n&gt;Use wildcards (*.pov) to get list of relevant Assembly files.' 
							expandMacros.
				initName := (fileName notNil and: [fileName isEmpty not]) 
							ifTrue: [fileName asFilename moniker]
							ifFalse: ['*'].
				initName := initName , '.pov'.
				originalDir := Filename currentDirectory directory.
				newDir := fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: initName] 
							ensure: [originalDir beCurrentDirectory]].
	^newName</body>

<body package="xCAD" selector="openPlotOn:withSpec:">openPlotOn: geoItem withSpec: symbol 
	| appWindow selfWindow |
	appWindow := (CADPlot openOn: geoItem withSpec: symbol) window.
	appWindow application: self.
	appWindow beSlave.
	selfWindow := builder window.
	selfWindow application: self.
	selfWindow beMaster</body>

<body package="xCAD" selector="openReadOnlyFile:label:">openReadOnlyFile: aFilename label: labelString 
	| app appWindow selfWindow |
	app := StCAD.StDoc.Editor new.
	app openInterface: #readOnlyWindowSpec.
	app loadFile: aFilename.
	appWindow := app builder window.
	appWindow label: labelString.
	builder notNil
		ifTrue: 
			[appWindow application: self.
			appWindow beSlave.
			selfWindow := builder window.
			selfWindow application: self.
			selfWindow beMaster]</body>

<body package="xCAD" selector="openTitle:fileExt:description:prompt:">openTitle: title fileExt: fileExt description: description prompt: prompt 
	^self
		dialogType: 'open'
		Title: title
		fileExt: fileExt
		description: description
		prompt: prompt</body>

<body package="xCAD" selector="outputPOVcamOn:">outputPOVcamOn: newName 
	| writeStream fullRect viewAngleDeg cameraDist centerOfView cameraVertical cameraLocation |
	writeStream := (newName asFilename longMoniker , '_cam.inc') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 1 title: self stringPOVcam.
	fullRect := interface fullProjectedRectangle.
	viewAngleDeg := 20.
	cameraDist := fullRect extent r / 2 
				/ (viewAngleDeg degreesToRadians / 2) tan.
	cameraDist := 1.2 * cameraDist.
	centerOfView := interface a3DCenter.
	cameraVertical := interface projectionVertical.
	cameraLocation := centerOfView - (cameraDist * interface projectionAxis).
	cameraLocation := cameraLocation 
				collect: [:coord | coord asFloat printString].
	cameraVertical := cameraVertical 
				collect: [:coord | coord asFloat printString].
	centerOfView := centerOfView collect: [:coord | coord asFloat printString].
	writeStream storePOVLevel: 1
		title: ('  location %&lt;&lt;1s&gt;, &lt;2s&gt;, &lt;3s&gt;&gt;  //Camera location.' 
				expandMacrosWithArguments: cameraLocation).
	writeStream storePOVLevel: 1
		title: ('  sky %&lt;&lt;1s&gt;, &lt;2s&gt;, &lt;3s&gt;&gt;  //The sky vector will always be up in the image.' 
				expandMacrosWithArguments: cameraVertical).
	writeStream storePOVLevel: 1
		title: ('  look_at %&lt;&lt;1s&gt;, &lt;2s&gt;, &lt;3s&gt;&gt;  //Focus of camera view.' 
				expandMacrosWithArguments: centerOfView).
	writeStream storePOVLevel: 1
		title: ('  angle &lt;1s&gt;  //Zoom' expandMacrosWith: viewAngleDeg).
	writeStream storePOVLevel: 1
		title: ('}

light_source {
  %&lt;&lt;1s&gt;, &lt;2s&gt;, &lt;3s&gt;&gt;
  color red 1.0  green 1.0  blue 1.0
}
' 
				expandMacrosWithArguments: cameraLocation)] 
			valueNowOrOnUnwindDo: [writeStream close]</body>

<body package="xCAD" selector="outputPOVdatCurrentOn:">outputPOVdatCurrentOn: newName 
	| writeStream |
	writeStream := (newName asFilename longMoniker , '_dat.inc') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 0 title: '// ' , self longTitle.
	writeStream cr.
	writeStream storePOVLevel: 0
		title: ('// Time Series from &lt;1s&gt;.' 
				expandMacrosWith: fileName asFilename tail).
	writeStream cr.
	interface geoRootItem storePOVdatCurrentOn: writeStream] 
			valueNowOrOnUnwindDo: [writeStream close]</body>

<body package="xCAD" selector="outputPOViniCurrentOn:">outputPOViniCurrentOn: newName 
	| writeStream |
	writeStream := (newName asFilename longMoniker , '.ini') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 1 title: '; ' , self longTitle.
	writeStream storePOVLevel: 1
		title: '
Antialias=Off
Antialias_Threshold=0.2
Antialias_Depth=3
Jitter=off

Height=240
Width=320
Start_Row=0.0
End_Row=1.0
Start_Column=0.0
End_Column=1.0
'.
	writeStream storePOVLevel: 1
		title: ('Input_File_Name=&lt;1s&gt;.pov' 
				expandMacrosWith: newName asFilename moniker).
	writeStream cr.
	writeStream storePOVLevel: 1 title: 'Initial_Frame=0'.
	writeStream storePOVLevel: 1 title: 'Final_Frame=0'.
	writeStream cr.
	writeStream storePOVLevel: 1 title: 'Initial_Clock=0'.
	writeStream storePOVLevel: 1 title: 'Final_Clock=0'.
	writeStream storePOVLevel: 1
		title: '
Cyclic_Animation=off
Pause_when_Done=off  
'] 
			ensure: [writeStream close]</body>

<body package="xCAD" selector="outputPOViniOn:">outputPOViniOn: newName 
	| writeStream |
	writeStream := (newName asFilename longMoniker , '.ini') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 1 title: '; ' , self longTitle.
	writeStream storePOVLevel: 1
		title: '
Antialias=Off
Antialias_Threshold=0.2
Antialias_Depth=3
Jitter=off

Height=240
Width=320
Start_Row=0.0
End_Row=1.0
Start_Column=0.0
End_Column=1.0
'.
	writeStream storePOVLevel: 1
		title: ('Input_File_Name=&lt;1s&gt;.pov' 
				expandMacrosWith: newName asFilename moniker).
	writeStream cr.
	writeStream storePOVLevel: 1 title: 'Initial_Frame=0'.
	writeStream storePOVLevel: 1
		title: ('Final_Frame=&lt;1p&gt;' 
				expandMacrosWith: interface geoRootItem dataSeries size - 1).
	writeStream cr.
	writeStream storePOVLevel: 1 title: 'Initial_Clock=0'.
	writeStream storePOVLevel: 1
		title: ('Final_Clock=&lt;1p&gt;' 
				expandMacrosWith: interface geoRootItem dataSeries size - 1).
	writeStream storePOVLevel: 1
		title: '
Cyclic_Animation=off
Pause_when_Done=off  
'] 
			ensure: [writeStream close]</body>

<body package="xCAD" selector="outputPOVpovOn:">outputPOVpovOn: newName 
	| writeStream |
	writeStream := (newName asFilename longMoniker , '.pov') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 1
		title: '// ' , self longTitle 
				, '

#include "colors.inc" 
#include "glass.inc"
#include "finish.inc"
#include "textures.inc"

#macro MARKER (RotX, RotY, RotZ, X, Y, Z, length)
	union{
		cylinder{&lt;0, 0, 0&gt;, &lt;1, 0, 0&gt;, 0.05
			pigment{rgb &lt;1, 0, 0&gt;}
		}
		cylinder{&lt;0, 0, 0&gt;, &lt;0, 1, 0&gt;, 0.05
			pigment{rgb &lt;0, 1, 0&gt;}
		}
		cylinder{&lt;0, 0, 0&gt;, &lt;0, 0, 1&gt;, 0.05
			pigment{rgb &lt;0, 0, 1&gt;}
		}
	scale &lt;length, length, length&gt;
	rotate &lt;RotX, RotY, RotZ&gt;
	translate &lt;X, Y, Z&gt;
	}
#end

#macro VECTOR (X, Y, Z, VX, VY, VZ, magnification)
	union{
		cylinder{&lt;0, 0, 0&gt;, &lt;0, 0, 0.7&gt;, 0.025}
		cone{&lt;0, 0, 0.7&gt;, 0.05, &lt;0, 0, 1&gt;, 0}
		pigment{rgb &lt;1, 0, 0&gt;}
		#declare V=&lt;VX, VY, VZ&gt;;   
		#declare Vabs=vlength(V);   
		scale magnification * Vabs
		rotate &lt;0, degrees(acos(VZ/Vabs)), degrees(atan2(VY,VX))&gt;
		translate &lt;X, Y, Z&gt;
	}
#end

#macro AXIAL (X, Y, Z, VX, VY, VZ, magnification)
	union{
		cylinder{&lt;0, 0, 0&gt;, &lt;0, 0, 0.6&gt;, 0.025}
		cone{&lt;0, 0, 0.6&gt;, 0.05, &lt;0, 0, 0.75&gt;, 0.025}
		cone{&lt;0, 0, 0.75&gt;, 0.05, &lt;0, 0, 1&gt;, 0}
		pigment{rgb &lt;1, 0, 0&gt;}
		#declare V=&lt;VX, VY, VZ&gt;;   
		#declare Vabs=vlength(V);   
		scale magnification * Vabs
		rotate &lt;0, degrees(acos(VZ/Vabs)), degrees(atan2(VY,VX))&gt;
		translate &lt;X, Y, Z&gt;
	}
#end
'.
	writeStream storePOVLevel: 1
		title: ('#include "&lt;1s&gt;" // Camera and lighting infomation.' 
				expandMacrosWith: newName asFilename moniker , '_cam.inc').
	writeStream storePOVLevel: 1
		title: ('#include "&lt;1s&gt;" // Arrays of motion data.' 
				expandMacrosWith: newName asFilename moniker , '_dat.inc').
	writeStream cr.
	interface geoRootItem storePOVOn: writeStream level: 1] 
			valueNowOrOnUnwindDo: [writeStream close]</body>

<body package="xCAD" selector="outputPOVTimeSeriesOn:">outputPOVTimeSeriesOn: newName 
	| writeStream |
	writeStream := (newName asFilename longMoniker , '_dat.inc') asFilename 
				writeStream.
	
	[writeStream storePOVLevel: 0 title: '// ' , self longTitle.
	writeStream cr.
	writeStream storePOVLevel: 0
		title: ('// Time Series from &lt;1s&gt;.' 
				expandMacrosWith: fileName asFilename tail).
	writeStream cr.
	interface geoRootItem storePOVTimeSeriesOn: writeStream] 
			valueNowOrOnUnwindDo: [writeStream close]</body>

<body package="xCAD" selector="outputRobotAxesOn:">outputRobotAxesOn: aFilename 
	| writeStream |
	writeStream := aFilename asFilename writeStream.
	[interface geoRootItem storeRobotAxesOn: writeStream] 
		ensure: [writeStream close]</body>

<body package="xCAD" selector="saveTitle:fileExt:description:prompt:">saveTitle: title fileExt: fileExt description: description prompt: prompt 
	^self
		dialogType: 'save'
		Title: title
		fileExt: fileExt
		description: description
		prompt: prompt</body>

<body package="xCAD" selector="textCollectorWindowRaise">textCollectorWindowRaise
	| selfWindow textCollectorWindow |
	textCollectorWindow := self textCollectorWindow.
	textCollectorWindow isNil
		ifTrue: 
			[selfWindow := builder window.
			textCollectorWindow := (CADTextCollector openOn: textCollector) window.
			selfWindow application: self.
			textCollectorWindow application: self.
			selfWindow beMaster.
			textCollectorWindow beSlave]
		ifFalse: 
			[textCollectorWindow model adOpportunity.
			textCollectorWindow expand; raise]</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>private</category>

<body package="xCAD" selector="value:">value: aMessageSend 
	"The drawing editor gets sent this message with a message send 
	as a result of having a menu pick off of the menubar menu."

	^aMessageSend value</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>ad</category>

<body package="xCAD" selector="changeAdTitle">changeAdTitle
	self builder window label: 'freeCAD     ' , fileName asString , '          ' , self adTitle</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>debug</category>

<body package="xCAD" selector="debug1">debug1
	"Delete all but specified joint."

	| jointList motionList |
	jointList := interface jointList.
	jointList do: 
			[:a | 
			('Align (90)' match: a name) 
				ifFalse: 
					[interface soleSelection: a.
					interface cut]].
	motionList := interface motionList.
	motionList do: 
			[:a | 
			interface soleSelection: a.
			interface cut]</body>

<body package="xCAD" selector="debug2">debug2
	"Delete joints not connected to a specified part."

	| jointList |
	jointList := interface jointList.
	jointList do: 
			[:joint | 
			(('H-3063&lt;1&gt;' match: joint aMarkerI anyPart name) 
				or: ['H-3063&lt;1&gt;' match: joint aMarkerJ anyPart name]) 
					ifFalse: 
						[interface soleSelection: joint.
						interface cut]]</body>

<body package="xCAD" selector="debug3">debug3
	"Delete parts not connected to a set of constraints."

	| partList jointList |
	partList := interface partList.
	jointList := interface jointList.
	partList do: 
			[:aPart | 
			(jointList detect: 
					[:joint | 
					aPart == joint aMarkerI anyPart or: [aPart == joint aMarkerJ anyPart]]
				ifNone: nil) ifNil: 
						[interface soleSelection: aPart.
						interface cut]]</body>

<body package="xCAD" selector="debug4">debug4
	"Delete markers not connected to a set of constraints."

	| partList jointList markerList cMarker |
	partList := interface partList.
	partList add: interface geoRootItem.
	jointList := interface jointList.
	markerList := Set new.
	jointList do: 
			[:joint | 
			markerList add: joint aMarkerI.
			markerList add: joint aMarkerJ].
	partList do: 
			[:aPart | 
			cMarker := aPart cMarker copy.
			cMarker do: 
					[:aMarker | 
					(markerList includes: aMarker) 
						ifFalse: 
							[interface soleSelection: aMarker.
							interface cut]]]</body>

<body package="xCAD" selector="debugShowMasses">debugShowMasses
	| partList min max mass minPart maxPart |
	partList := interface partList.
	min := 1.0d300.
	max := 0.0d.
	partList do: 
			[:aPart | 
			mass := aPart mass.
			min &lt; mass 
				ifFalse: 
					[min := mass.
					minPart := aPart].
			max &lt; mass 
				ifTrue: 
					[max := mass.
					maxPart := aPart].
			self toTranscriptShow: ('&lt;1s&gt; mass := &lt;2p&gt;' expandMacrosWith: aPart name
						with: aPart mass)].
	self 
		toTranscriptShow: ('&lt;1s&gt; min mass := &lt;2p&gt;' expandMacrosWith: minPart name
				with: min).
	self 
		toTranscriptShow: ('&lt;1s&gt; max mass := &lt;2p&gt;' expandMacrosWith: maxPart name
				with: max).
	self toTranscriptShow: ('max/min := &lt;1p&gt;' expandMacrosWith: max / min)</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>interface closing</category>

<body package="xCAD" selector="requestForWindowClose">requestForWindowClose
	| answer |
	(answer := super requestForWindowClose) 
		ifTrue: 
			[JunColorChoiceModel subclasses do: [:class | class clearBarsAndPlates]].
	^answer</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>accessing</category>

<body package="xCAD" selector="adTitle">adTitle
	^StCAD.StDoc.AdData adTitle title</body>

<body package="xCAD" selector="animationWindow">animationWindow
	^self dependents detect: [:dependent | (dependent isKindOf: ApplicationWindow)
			and: [dependent model isMemberOf: CADAnimation]]
		ifNone: nil</body>

<body package="xCAD" selector="cadView">cadView
	^cadView</body>

<body package="xCAD" selector="drawingRect">drawingRect
	^interface drawingRect</body>

<body package="xCAD" selector="fileName">fileName
	^fileName</body>

<body package="xCAD" selector="fileName:">fileName: string 
	fileName := string.
	self builder window label: 'freeCAD     ' , fileName asString , '          ' , self adTitle</body>

<body package="xCAD" selector="interface">interface
	^interface</body>

<body package="xCAD" selector="isDirty:">isDirty: boolean 
	isDirty := boolean</body>

<body package="xCAD" selector="longTitle">longTitle
	^'freeCAD: 3D CAD with Motion Simulation  by  askoh.com'</body>

<body package="xCAD" selector="textCollector">textCollector
	^textCollector</body>

<body package="xCAD" selector="textCollectorWindow">textCollectorWindow
	^self dependents detect: [:dependent | (dependent isKindOf: ApplicationWindow)
			and: [dependent model isMemberOf: CADTextCollector]]
		ifNone: nil</body>

<body package="xCAD" selector="title">title
	^'freeCAD          Sponsor Message'</body>
</methods>

<methods>
<class-id>StCAD.CADEditor</class-id> <category>menuExplain</category>

<body package="xCAD" selector="menuDrawExplain">menuDrawExplain
	| labelString |
	labelString := 'Explain Draw Menu Items'.
	self openExplainFile: 'StCADEditorMenuDrawExplain.sdoc' label: labelString</body>

<body package="xCAD" selector="menuDynamicExplainForceTorque">menuDynamicExplainForceTorque
	| labelString |
	labelString := 'Explain Force and Torque'.
	self openExplainFile: 'StCADEditorMenuDynamicExplainForceTorque.sdoc' label: labelString</body>

<body package="xCAD" selector="menuDynamicExplainGravity">menuDynamicExplainGravity
	| labelString |
	labelString := 'Explain Gravity'.
	self openExplainFile: 'StCADEditorMenuDynamicExplainGravity.sdoc' label: labelString</body>

<body package="xCAD" selector="menuDynamicExplainMass">menuDynamicExplainMass
	| labelString |
	labelString := 'Explain Mass'.
	self openExplainFile: 'StCADEditorMenuDynamicExplainMass.sdoc' label: labelString</body>

<body package="xCAD" selector="menuEditExplain">menuEditExplain
	| labelString |
	labelString := 'Explain Edit Menu Items'.
	self openExplainFile: 'StCADEditorMenuEditExplain.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainQuickStart">menuExplainQuickStart
	| labelString |
	labelString := 'Where are the Quick Start tutorials?'.
	self openExplainFile: 'StCADEditorMenuExplainQuickStart.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainQuickTest">menuExplainQuickTest
	| labelString |
	labelString := 'Explain Quick Test'.
	self openExplainFile: 'StCADEditorMenuExplainQuickTest.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainTreeView">menuExplainTreeView
	| labelString |
	labelString := 'Explain Tree View'.
	self openExplainFile: 'StCADEditorMenuExplainTreeView.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainTroubleshoot">menuExplainTroubleshoot

	| labelString |
	labelString := 'Troubleshoot in freeCAD'.
	self openExplainFile: 'StCADEditorMenuExplainTroubleshoot.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainUsage">menuExplainUsage
	| labelString |
	labelString := 'How to use freeCAD?'.
	self openExplainFile: 'StCADEditorMenuExplainUsage.sdoc' label: labelString</body>

<body package="xCAD" selector="menuFileExplain">menuFileExplain
	| labelString |
	labelString := 'Explain File Menu Items'.
	self openExplainFile: 'StCADEditorMenuFileExplain.sdoc' label: labelString</body>

<body package="xCAD" selector="menuInsertExplain">menuInsertExplain
	| labelString |
	labelString := 'Explain Insert Menu Items'.
	self openExplainFile: 'StCADEditorMenuInsertExplain.sdoc' label: labelString</body>

<body package="xCAD" selector="menuKinematicExplainJoint">menuKinematicExplainJoint
	| labelString |
	labelString := 'Explain Joints'.
	self openExplainFile: 'StCADEditorMenuKinematicExplainJoint.sdoc' label: labelString</body>

<body package="xCAD" selector="menuKinematicExplainKineIJ">menuKinematicExplainKineIJ
	| labelString |
	labelString := 'Explain Kinematic IJ'.
	self openExplainFile: 'StCADEditorMenuKinematicExplainKinematicIJ.sdoc' label: labelString</body>

<body package="xCAD" selector="menuKinematicExplainMotion">menuKinematicExplainMotion
	| labelString |
	labelString := 'Explain Prescribe Motion'.
	self openExplainFile: 'StCADEditorMenuKinematicExplainMotion.sdoc' label: labelString</body>

<body package="xCAD" selector="menuKinematicExplainRedundantConstraint">menuKinematicExplainRedundantConstraint
	| labelString |
	labelString := 'Explain Redundant Constraint'.
	self openExplainFile: 'StCADEditorMenuKinematicExplainRedundantConstraint.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSelectExplain">menuSelectExplain
	| labelString |
	labelString := 'Explain Select Menu Items'.
	self openExplainFile: 'StCADEditorMenuSelectExplain.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainAnimation">menuSimulationExplainAnimation
	| labelString |
	labelString := 'Explain Animation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainAnimation.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainDynamic">menuSimulationExplainDynamic
	| labelString |
	labelString := 'Explain Dynamic Simulation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainDynamic.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainIC">menuSimulationExplainIC
	| labelString |
	labelString := 'Explain Initial Conditions'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainIC.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainKinematic">menuSimulationExplainKinematic
	| labelString |
	labelString := 'Explain Kinematic Simulation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainKinematic.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainPlot">menuSimulationExplainPlot
	| labelString |
	labelString := 'Explain Plot'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainPlot.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainQuasiStatic">menuSimulationExplainQuasiStatic
	| labelString |
	labelString := 'Explain Quasi Static Simulation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainQuasiStatic.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainStop">menuSimulationExplainStop
	| labelString |
	labelString := 'Explain Stop Simulation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainStop.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSimulationExplainTransient">menuSimulationExplainTransient
	| labelString |
	labelString := 'Explain Transient Simulation'.
	self openExplainFile: 'StCADEditorMenuSimulationExplainTransient.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuViewExplain">menuViewExplain
	| labelString |
	labelString := 'Explain View Menu Items'.
	self openExplainFile: 'StCADEditorMenuViewExplain.sdoc' label: labelString</body>
</methods>


<methods>
<class-id>StCAD.Editor class</class-id> <category>interface specs</category>

<body package="xCAD" selector="subcanvasAdButtonSpec">subcanvasAdButtonSpec
	"UIPainter new openOnClass: self andSelector: #subcanvasAdButtonSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'freeCAD                                Advertise Your Logo Here' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 362 246 1002 726 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 300 0 0 1 ) 
					#name: #selection 
					#isOpaque: true 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -33 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -33 1 ) 
					#name: #treeViewID 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 302 0 -32 1 0 1 0 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'freeCAD                                Advertise Your Logo Here' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 365 256 1005 736 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 300 0 0 1 ) 
					#name: #selection 
					#isOpaque: true 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -33 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -33 1 ) 
					#name: #treeViewID 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 302 0 -32 1 0 1 0 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>

<body package="xCAD" selector="windowSpec1">windowSpec1
	"UIPainter new openOnClass: self andSelector: #windowSpec1"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'freeCAD                                Advertise Your Logo Here' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 199 144 825 624 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.RegionSpec} 
					#layout: #(#{Graphics.LayoutFrame} -1 0 -29 1 1 1 1 1 ) 
					#name: #region 
					#lineWidth: 1 ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 7 0 -27 1 300 0 0 1 ) 
					#name: #selection 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 327 0 -27 1 472 0 -2 1 ) 
					#name: #handleInfo 
					#flags: 24 
					#model: #handle 
					#style: #systemDefault 
					#isReadOnly: true ) 
				#(#{UI.DividerSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -30 1 0 1 -26 1 ) 
					#name: #divider1 ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -30 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Graphics.LayoutOrigin} -140 1 -26 1 ) 
					#isOpaque: true 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#ColorValue #orange ) ) 
					#label: 'Advertise Here' ) 
				#(#{TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -30 1 ) 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) ) ) )</body>

<body package="xCAD" selector="windowSpec2">windowSpec2
	"UIPainter new openOnClass: self andSelector: #windowSpec2"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'freeCAD                                Advertise Your Logo Here' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 336 244 976 724 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 300 0 0 1 ) 
					#name: #selection 
					#isOpaque: true 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -32 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -32 1 ) 
					#name: #treeViewID 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 300 0 4 1 0 1 ) 
					#name: #adxxxBy32ID 
					#flags: 0 
					#model: #visitWebSite 
					#tabable: false 
					#helpText: 'Click to Visit Web Site.' 
					#label: #adxxxBy32 
					#hasCharacterOrientedLabel: false ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.Editor class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Test' 
							#value: #menuExplainQuickTest ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Start' 
							#value: #menuExplainQuickStart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Introduction' 
							#value: #menuExplainIntroduction ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tree View' 
							#value: #menuExplainTreeView ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Usage' 
							#value: #menuExplainUsage ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Troubleshoot' 
							#value: #menuExplainTroubleshoot ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'About' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'freeCAD' 
										#value: #menuExplainAboutfreeCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'StCAD' 
										#value: #menuExplainAboutStCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Patch' 
										#value: #menuExplainAboutPatch ) ) #(3 ) nil ) ) ) #(2 5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuFileExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileNewAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileNewPart 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileOpenAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileOpenPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF New' 
										#value: #menuFileOpenDXFNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF Update' 
										#value: #menuFileOpenDXFUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP New' 
										#value: #menuFileOpenSTEPNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP Update' 
										#value: #menuFileOpenSTEPUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES *.ppo' 
										#value: #menuFileOpenMOSESppo 
										#hidden: true ) ) #(7 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#value: #menuFileSaveAsPart ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As Text' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsTextAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileSaveAsTextPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview' 
										#value: #menuFileSaveAsTextPDMSReview 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'POV-Ray' 
										#value: #menuFileSaveAsTextPOVRay 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: 'Current State' 
													#value: #menuFileSaveAsTextPOVRayCurrent ) 
												#(#{UI.MenuItem} 
													#rawLabel: 'Time Series' 
													#value: #menuFileSaveAsTextPOVRaySeries ) ) #(2 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axes' 
										#value: #menuFileSaveAsTextRobotAxes ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Properties' 
							#enabled: false 
							#value: #menuFileProperties 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(3 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuEditExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Undo' 
							#value: #menuEditUndo ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Find' 
							#enabled: false 
							#value: #menuEditFind 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Copy' 
							#enabled: false 
							#value: #menuEditCopy 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Cut' 
							#value: #menuEditCut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Paste' 
							#enabled: false 
							#value: #menuEditPaste 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly Size' 
							#value: #menuEditAssemblySize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part Size' 
							#value: #menuEditPartSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker Size' 
							#value: #menuEditMarkerSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuEditNotes ) ) #(6 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuViewExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewYupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewYupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z right' 
										#value: #menuViewYupZright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z left' 
										#value: #menuViewYupZleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewYupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewYupQuadmpp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + -' 
										#value: #menuViewYupQuadmpm ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + -' 
										#value: #menuViewYupQuadppm ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Z up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewZupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewZupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y right' 
										#value: #menuViewZupYright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y left' 
										#value: #menuViewZupYleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewZupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + - +' 
										#value: #menuViewZupQuadpmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - - +' 
										#value: #menuViewZupQuadmmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewZupQuadmpp ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Y up' 
							#enabled: false 
							#value: #menuViewXrightYup 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Z down' 
							#enabled: false 
							#value: #menuViewXrightZdown 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up Z left' 
							#enabled: false 
							#value: #menuViewYupZleft 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Wireframe' 
							#value: #menuViewWireframe ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Solid' 
							#value: #menuViewSolid ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Regen' 
							#value: #menuViewRegen ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tilt Rotate World' 
							#value: #menuViewTiltRotateWorld ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Show' 
							#enabled: false 
							#value: #menuViewShow 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transcript' 
							#value: #menuViewTranscript ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuViewNotes ) ) #(6 3 6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Select' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuSelectExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Plane' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=Y' 
										#value: #menuSelectPlaneXrightYup ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate x' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatex90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatex180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatex270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate y' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatey90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatey180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatey270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate z' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatez90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatez180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatez270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=-Z' 
										#enabled: false 
										#value: #menuSelectPlaneXrightZdown 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=-Z y=Y' 
										#enabled: false 
										#value: #menuSelectPlaneYupZleft 
										#hidden: true ) ) #(6 ) nil ) ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Insert' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuInsertExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly' 
							#value: #menuInsertAssembly ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'New' 
										#value: #menuInsertPartNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'File' 
										#value: #menuInsertPartFile ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF' 
										#value: #menuInsertPartDXF ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP' 
										#value: #menuInsertPartSTEP ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Sketch' 
							#value: #menuInsertSketch ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Feature' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Extrusion' 
										#value: #menuInsertFeatureExtrusion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Cut' 
										#enabled: false 
										#value: #menuInsertFeatureCut 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker' 
							#value: #menuInsertMarker ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Others' 
							#hidden: true 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES Frame' 
										#value: #menuInsertMOSESFrame 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview Frame' 
										#value: #menuInsertPDMSFrame 
										#hidden: true ) ) #(2 ) nil ) ) ) #(6 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Draw' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuDrawExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Line' 
							#enabled: false 
							#value: #menuDrawLine 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Rectangle' 
							#value: #menuDrawRectangle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Circle' 
							#value: #menuDrawCircle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Ellipse' 
							#value: #menuDrawEllipse ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Polyline' 
							#value: #menuDrawPolyline ) ) #(6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Kinematic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Coupler' 
							#enabled: false 
							#value: #menuKinematicCoupler ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Joint' 
										#value: #menuKinematicExplainJoint ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Motion' 
										#value: #menuKinematicExplainMotion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'KinematicIJ' 
										#value: #menuKinematicExplainKineIJ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuKinematicExplainCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Redundant Constraint' 
										#value: #menuKinematicExplainRedundantConstraint ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Joint' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'AngleIzJz' 
										#value: #menuJointAngle ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Constant VelocityZ' 
										#value: #menuJointConstantVelocityZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuJointCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Curve On Curve' 
										#value: #menuJointCurveOnCurve ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylindricalZ' 
										#value: #menuJointCylindricalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylSph' 
										#value: #menuJointCylSph ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Fixed' 
										#value: #menuJointFixed ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'GearZ' 
										#value: #menuJointGear ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Line In PlaneXY' 
										#value: #menuJointLineInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'No Rotation' 
										#value: #menuJointNoRotation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelZ' 
										#value: #menuJointParallelZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelGearZ' 
										#enabled: false 
										#value: #menuJointParallelGear 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PerpendicularZ' 
										#value: #menuJointPerpendicularZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PlanarXY' 
										#value: #menuJointPlanarXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In Curve' 
										#enabled: false 
										#value: #menuJointPointInCurve 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In LineZ' 
										#value: #menuJointPointInLineZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In PlaneXY' 
										#value: #menuJointPointInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RackX And PinionZ' 
										#value: #menuJointRackXAndPinionZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevoluteZ' 
										#value: #menuJointRevoluteZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevCyl' 
										#value: #menuJointRevCyl ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ScrewZ' 
										#value: #menuJointScrewZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Spherical' 
										#value: #menuJointSpherical ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'SphSph' 
										#value: #menuJointSphSph ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuJointTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'UniversalZ' 
										#value: #menuJointUniversalZ ) ) #(25 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Motion' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuMotionGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RotationalZ' 
										#value: #menuMotionRotationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuMotionTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'AllowZRotation' 
										#value: #menuAllowZRotation ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'KinematicIJ' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Create' 
										#value: #menuKinematicKineIJCreate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axis' 
										#value: #menuKinematicKineIJRobotAxis ) ) #(2 ) nil ) ) ) #(5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Dynamic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Mass' 
										#value: #menuDynamicExplainMass ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ForceTorque' 
										#value: #menuDynamicExplainForceTorque ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Gravity' 
										#value: #menuDynamicExplainGravity ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuDynamicForceTorqueGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'In-Line' 
										#value: #menuDynamicForceTorqueInLine ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Gravity' 
							#value: #menuDynamicGravity ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Simulation' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Initial Condition' 
										#value: #menuSimulationExplainIC ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Kinematic' 
										#value: #menuSimulationExplainKinematic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Dynamic' 
										#value: #menuSimulationExplainDynamic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quasi Static' 
										#value: #menuSimulationExplainQuasiStatic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Stop' 
										#value: #menuSimulationExplainStop ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Animation' 
										#value: #menuSimulationExplainAnimation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Plot' 
										#value: #menuSimulationExplainPlot ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Vector' 
										#enabled: false 
										#value: #menuSimulationExplainVector 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'FreeBody' 
										#enabled: false 
										#value: #menuSimulationExplainFreeBody 
										#hidden: true ) ) #(9 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Initial Conditions' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Input State' 
										#value: #menuSimulationPreviousInputState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Assembled State' 
										#value: #menuSimulationPreviousAssembledState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Zero All Velocities' 
										#value: #menuSimulationZeroAllVelocities ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Kinematic' 
							#value: #menuSimulationKinematic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Dynamic' 
							#value: #menuSimulationDynamic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'QuasiStatic' 
							#value: #menuSimulationQuasiStatic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Stop' 
							#value: #menuSimulationStop ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Animation' 
							#value: #menuSimulationAnimation ) ) #(1 1 4 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Wireframe''' 
				#value: #menuViewWireframe ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Solid''' 
				#value: #menuViewSolid ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Regen''    ' 
				#value: #menuViewRegen ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''TiltRotate''' 
				#value: #menuViewTiltRotateWorld ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomIn''' 
				#value: #menuViewZoomIn ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomOut''    ' 
				#value: #menuViewZoomOut ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Animation''' 
				#value: #menuSimulationAnimation ) ) #(17 ) nil ) decodeAsLiteralArray</body>

<body package="xCAD" selector="menuBar1">menuBar1
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar1"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Test' 
							#value: #menuExplainQuickTest ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Start' 
							#value: #menuExplainQuickStart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Introduction' 
							#value: #menuExplainIntroduction ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tree View' 
							#value: #menuExplainTreeView ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Usage' 
							#value: #menuExplainUsage ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'About' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'freeCAD' 
										#value: #menuExplainAboutfreeCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'StCAD' 
										#value: #menuExplainAboutStCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Patch' 
										#value: #menuExplainAboutPatch ) ) #(3 ) nil ) ) ) #(6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuFileExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileNewAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileNewPart 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileOpenAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileOpenPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES *.ppo' 
										#value: #menuFileOpenMOSESppo ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Sebert *.dat' 
										#enabled: false 
										#value: #menuFileOpenSebertdat 
										#hidden: true ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#value: #menuFileSaveAsPart ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As Text' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsTextAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileSaveAsTextPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview' 
										#value: #menuFileSaveAsTextPDMSReview ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'POV-Ray' 
										#value: #menuFileSaveAsTextPOVRay 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: 'Current State' 
													#value: #menuFileSaveAsTextPOVRayCurrent ) 
												#(#{UI.MenuItem} 
													#rawLabel: 'Time Series' 
													#value: #menuFileSaveAsTextPOVRaySeries ) ) #(2 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'LMU Path' 
										#enabled: false 
										#value: #menuFileSaveAsTextLMUPath 
										#hidden: true ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Properties' 
							#enabled: false 
							#value: #menuFileProperties 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(7 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuEditExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Undo' 
							#value: #menuEditUndo ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Find' 
							#enabled: false 
							#value: #menuEditFind 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Copy' 
							#enabled: false 
							#value: #menuEditCopy 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Cut' 
							#value: #menuEditCut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Paste' 
							#enabled: false 
							#value: #menuEditPaste 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker Size' 
							#value: #menuEditMarkerSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuEditNotes ) ) #(6 2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuViewExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewYupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewYupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z right' 
										#value: #menuViewYupZright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z left' 
										#value: #menuViewYupZleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewYupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewYupQuadmpp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + -' 
										#value: #menuViewYupQuadmpm ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + -' 
										#value: #menuViewYupQuadppm ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Z up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewZupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewZupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y right' 
										#value: #menuViewZupYright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y left' 
										#value: #menuViewZupYleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewZupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + - +' 
										#value: #menuViewZupQuadpmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - - +' 
										#value: #menuViewZupQuadmmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewZupQuadmpp ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Y up' 
							#enabled: false 
							#value: #menuViewXrightYup 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Z down' 
							#enabled: false 
							#value: #menuViewXrightZdown 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up Z left' 
							#enabled: false 
							#value: #menuViewYupZleft 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tilt Rotate World' 
							#value: #menuViewTiltRotateWorld ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Show' 
							#enabled: false 
							#value: #menuViewShow 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transcript' 
							#value: #menuViewTranscript ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuViewNotes ) ) #(12 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Select' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuSelectExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Plane' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=Y' 
										#value: #menuSelectPlaneXrightYup ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate x' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatex90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatex180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatex270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate y' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatey90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatey180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatey270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate z' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatez90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatez180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatez270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=-Z' 
										#enabled: false 
										#value: #menuSelectPlaneXrightZdown 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=-Z y=Y' 
										#enabled: false 
										#value: #menuSelectPlaneYupZleft 
										#hidden: true ) ) #(6 ) nil ) ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Insert' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuInsertExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly' 
							#enabled: false 
							#hidden: true 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'New' 
										#value: #menuInsertAssemblyNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'File' 
										#value: #menuInsertAssemblyFile ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'New' 
										#value: #menuInsertPartNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'File' 
										#value: #menuInsertPartFile ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Sketch' 
							#value: #menuInsertSketch ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Feature' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Extrusion' 
										#value: #menuInsertFeatureExtrusion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Cut' 
										#enabled: false 
										#value: #menuInsertFeatureCut 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker' 
							#value: #menuInsertMarker ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Others' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES Frame' 
										#value: #menuInsertMOSESFrame ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview Frame' 
										#value: #menuInsertPDMSFrame ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'POV-Ray Frame' 
										#enabled: false 
										#value: #menuInsertPOVRayFrame 
										#hidden: true ) ) #(3 ) nil ) ) ) #(6 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Draw' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuDrawExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Line' 
							#enabled: false 
							#value: #menuDrawLine 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Rectangle' 
							#value: #menuDrawRectangle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Circle' 
							#value: #menuDrawCircle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Ellipse' 
							#value: #menuDrawEllipse ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Polyline' 
							#value: #menuDrawPolyline ) ) #(6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Kinematic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Joint' 
										#value: #menuKinematicExplainJoint ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Motion' 
										#value: #menuKinematicExplainMotion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'KinematicIJ' 
										#value: #menuKinematicExplainKineIJ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuKinematicExplainCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Redundant Constraint' 
										#value: #menuKinematicExplainRedundantConstraint ) ) #(4 1 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Joint' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Constant VelocityZ' 
										#value: #menuJointConstantVelocityZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuJointCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Curve On Curve' 
										#value: #menuJointCurveOnCurve ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylindricalZ' 
										#value: #menuJointCylindricalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Fixed' 
										#value: #menuJointFixed ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'No Rotation' 
										#value: #menuJointNoRotation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelZ' 
										#value: #menuJointParallelZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PerpendicularZ' 
										#value: #menuJointPerpendicularZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PlanarXY' 
										#value: #menuJointPlanarXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In Curve' 
										#enabled: false 
										#value: #menuJointPointInCurve 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In LineZ' 
										#value: #menuJointPointInLineZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In PlaneXY' 
										#value: #menuJointPointInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RackX And PinionZ' 
										#value: #menuJointRackXAndPinionZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevoluteZ' 
										#value: #menuJointRevoluteZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ScrewZ' 
										#value: #menuJointScrewZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Spherical' 
										#value: #menuJointSpherical ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuJointTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'UniversalZ' 
										#value: #menuJointUniversalZ ) ) #(18 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Motion' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuMotionGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RotationalZ' 
										#value: #menuMotionRotationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuMotionTranslationalZ ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'KinematicIJ' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Create' 
										#value: #menuKinematicKineIJCreate ) ) #(1 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Coupler' 
							#enabled: false 
							#value: #menuKinematicCoupler 
							#hidden: true ) ) #(5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Dynamic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Mass' 
										#value: #menuDynamicExplainMass ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ForceTorque' 
										#value: #menuDynamicExplainForceTorque ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Gravity' 
										#value: #menuDynamicExplainGravity ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuDynamicForceTorqueGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'In-Line' 
										#value: #menuDynamicForceTorqueInLine ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Gravity' 
							#value: #menuDynamicGravity ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Simulation' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Initial Condition' 
										#value: #menuSimulationExplainIC ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quasi Static' 
										#value: #menuSimulationExplainQuasiStatic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Transient' 
										#value: #menuSimulationExplainTransient ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Stop' 
										#value: #menuSimulationExplainStop ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Animation' 
										#value: #menuSimulationExplainAnimation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Plot' 
										#value: #menuSimulationExplainPlot ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Vector' 
										#enabled: false 
										#value: #menuSimulationExplainVector 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'FreeBody' 
										#enabled: false 
										#value: #menuSimulationExplainFreeBody 
										#hidden: true ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Initial Conditions' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Input State' 
										#value: #menuSimulationPreviousInputState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Assembled State' 
										#value: #menuSimulationPreviousAssembledState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Zero All Velocities' 
										#value: #menuSimulationZeroAllVelocities ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'QuasiStatic' 
							#value: #menuSimulationQuasiStatic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transient' 
							#value: #menuSimulationDynamic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Stop' 
							#value: #menuSimulationStop ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Animation' 
							#value: #menuSimulationAnimation ) ) #(1 1 3 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Sponsor    ' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Corporate' 
							#value: #menuSponsorCorporate ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Individual' 
							#value: #menuSponsorIndividual ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Ashlar-Vellum' 
							#enabled: false 
							#value: #menuSponsorAshlarVellum 
							#hidden: true ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''TiltRotate''' 
				#value: #menuViewTiltRotateWorld ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomIn''' 
				#value: #menuViewZoomIn ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomOut''    ' 
				#value: #menuViewZoomOut ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Animation''' 
				#value: #menuSimulationAnimation ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Inspect''' 
				#value: #menuInspect ) ) #(16 ) nil ) decodeAsLiteralArray</body>

<body package="xCAD" selector="menuBar2">menuBar2
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar2"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Test' 
							#value: #menuExplainQuickTest ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Start' 
							#value: #menuExplainQuickStart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Introduction' 
							#value: #menuExplainIntroduction ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tree View' 
							#value: #menuExplainTreeView ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Usage' 
							#value: #menuExplainUsage ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Troubleshoot' 
							#value: #menuExplainTroubleshoot ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'About' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'freeCAD' 
										#value: #menuExplainAboutfreeCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'StCAD' 
										#value: #menuExplainAboutStCAD ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Patch' 
										#value: #menuExplainAboutPatch ) ) #(3 ) nil ) ) ) #(2 5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuFileExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileNewAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileNewPart 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileOpenAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileOpenPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF New' 
										#value: #menuFileOpenDXFNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF Update' 
										#value: #menuFileOpenDXFUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP New' 
										#value: #menuFileOpenSTEPNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP Update' 
										#value: #menuFileOpenSTEPUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES *.ppo' 
										#value: #menuFileOpenMOSESppo 
										#hidden: true ) ) #(7 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#value: #menuFileSaveAsPart ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As Text' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsTextAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileSaveAsTextPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview' 
										#value: #menuFileSaveAsTextPDMSReview 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'POV-Ray' 
										#value: #menuFileSaveAsTextPOVRay 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: 'Current State' 
													#value: #menuFileSaveAsTextPOVRayCurrent ) 
												#(#{UI.MenuItem} 
													#rawLabel: 'Time Series' 
													#value: #menuFileSaveAsTextPOVRaySeries ) ) #(2 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axes' 
										#value: #menuFileSaveAsTextRobotAxes ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Properties' 
							#enabled: false 
							#value: #menuFileProperties 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(3 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuEditExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Undo' 
							#value: #menuEditUndo ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Find' 
							#enabled: false 
							#value: #menuEditFind 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Copy' 
							#enabled: false 
							#value: #menuEditCopy 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Cut' 
							#value: #menuEditCut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Paste' 
							#enabled: false 
							#value: #menuEditPaste 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly Size' 
							#value: #menuEditAssemblySize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part Size' 
							#value: #menuEditPartSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker Size' 
							#value: #menuEditMarkerSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuEditNotes ) ) #(6 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuViewExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewYupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewYupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z right' 
										#value: #menuViewYupZright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z left' 
										#value: #menuViewYupZleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewYupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewYupQuadmpp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + -' 
										#value: #menuViewYupQuadmpm ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + -' 
										#value: #menuViewYupQuadppm ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Z up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewZupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewZupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y right' 
										#value: #menuViewZupYright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y left' 
										#value: #menuViewZupYleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewZupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + - +' 
										#value: #menuViewZupQuadpmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - - +' 
										#value: #menuViewZupQuadmmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewZupQuadmpp ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Y up' 
							#enabled: false 
							#value: #menuViewXrightYup 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Z down' 
							#enabled: false 
							#value: #menuViewXrightZdown 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up Z left' 
							#enabled: false 
							#value: #menuViewYupZleft 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Wireframe' 
							#value: #menuViewWireframe ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Solid' 
							#value: #menuViewSolid ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tilt Rotate World' 
							#value: #menuViewTiltRotateWorld ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Show' 
							#enabled: false 
							#value: #menuViewShow 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transcript' 
							#value: #menuViewTranscript ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuViewNotes ) ) #(6 2 6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Select' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuSelectExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Plane' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=Y' 
										#value: #menuSelectPlaneXrightYup ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate x' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatex90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatex180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatex270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate y' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatey90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatey180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatey270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate z' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatez90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatez180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatez270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=-Z' 
										#enabled: false 
										#value: #menuSelectPlaneXrightZdown 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=-Z y=Y' 
										#enabled: false 
										#value: #menuSelectPlaneYupZleft 
										#hidden: true ) ) #(6 ) nil ) ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Insert' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuInsertExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly' 
							#value: #menuInsertAssembly ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'New' 
										#value: #menuInsertPartNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'File' 
										#value: #menuInsertPartFile ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF' 
										#value: #menuInsertPartDXF ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP' 
										#value: #menuInsertPartSTEP ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Sketch' 
							#value: #menuInsertSketch ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Feature' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Extrusion' 
										#value: #menuInsertFeatureExtrusion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Cut' 
										#enabled: false 
										#value: #menuInsertFeatureCut 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker' 
							#value: #menuInsertMarker ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Others' 
							#hidden: true 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES Frame' 
										#value: #menuInsertMOSESFrame ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview Frame' 
										#value: #menuInsertPDMSFrame ) ) #(2 ) nil ) ) ) #(6 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Draw' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuDrawExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Line' 
							#enabled: false 
							#value: #menuDrawLine 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Rectangle' 
							#value: #menuDrawRectangle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Circle' 
							#value: #menuDrawCircle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Ellipse' 
							#value: #menuDrawEllipse ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Polyline' 
							#value: #menuDrawPolyline ) ) #(6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Kinematic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Joint' 
										#value: #menuKinematicExplainJoint ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Motion' 
										#value: #menuKinematicExplainMotion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'KinematicIJ' 
										#value: #menuKinematicExplainKineIJ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuKinematicExplainCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Redundant Constraint' 
										#value: #menuKinematicExplainRedundantConstraint ) ) #(4 1 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Joint' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'AngleIzJz' 
										#value: #menuJointAngle ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Constant VelocityZ' 
										#value: #menuJointConstantVelocityZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuJointCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Curve On Curve' 
										#value: #menuJointCurveOnCurve ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylindricalZ' 
										#value: #menuJointCylindricalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Fixed' 
										#value: #menuJointFixed ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'GearZ' 
										#value: #menuJointGear ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'No Rotation' 
										#value: #menuJointNoRotation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelZ' 
										#value: #menuJointParallelZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelGearZ' 
										#value: #menuJointParallelGear ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PerpendicularZ' 
										#value: #menuJointPerpendicularZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PlanarXY' 
										#value: #menuJointPlanarXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In Curve' 
										#enabled: false 
										#value: #menuJointPointInCurve 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In LineZ' 
										#value: #menuJointPointInLineZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In PlaneXY' 
										#value: #menuJointPointInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RackX And PinionZ' 
										#value: #menuJointRackXAndPinionZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevoluteZ' 
										#value: #menuJointRevoluteZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevCyl' 
										#value: #menuJointRevCyl ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ScrewZ' 
										#value: #menuJointScrewZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Spherical' 
										#value: #menuJointSpherical ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'SphSph' 
										#value: #menuJointSphSph ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuJointTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'UniversalZ' 
										#value: #menuJointUniversalZ ) ) #(23 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Motion' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuMotionGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RotationalZ' 
										#value: #menuMotionRotationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuMotionTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'AllowZRotation' 
										#value: #menuAllowZRotation ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'KinematicIJ' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Create' 
										#value: #menuKinematicKineIJCreate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axis' 
										#value: #menuKinematicKineIJRobotAxis ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Coupler' 
							#enabled: false 
							#value: #menuKinematicCoupler 
							#hidden: true ) ) #(5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Dynamic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Mass' 
										#value: #menuDynamicExplainMass ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ForceTorque' 
										#value: #menuDynamicExplainForceTorque ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Gravity' 
										#value: #menuDynamicExplainGravity ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuDynamicForceTorqueGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'In-Line' 
										#value: #menuDynamicForceTorqueInLine ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Gravity' 
							#value: #menuDynamicGravity ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Simulation' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Initial Condition' 
										#value: #menuSimulationExplainIC ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quasi Static' 
										#value: #menuSimulationExplainQuasiStatic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Transient' 
										#value: #menuSimulationExplainTransient ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Stop' 
										#value: #menuSimulationExplainStop ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Animation' 
										#value: #menuSimulationExplainAnimation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Plot' 
										#value: #menuSimulationExplainPlot ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Vector' 
										#enabled: false 
										#value: #menuSimulationExplainVector 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'FreeBody' 
										#enabled: false 
										#value: #menuSimulationExplainFreeBody 
										#hidden: true ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Initial Conditions' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Input State' 
										#value: #menuSimulationPreviousInputState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Assembled State' 
										#value: #menuSimulationPreviousAssembledState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Zero All Velocities' 
										#value: #menuSimulationZeroAllVelocities ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'QuasiStatic' 
							#value: #menuSimulationQuasiStatic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transient' 
							#value: #menuSimulationDynamic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Stop' 
							#value: #menuSimulationStop ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Animation' 
							#value: #menuSimulationAnimation ) ) #(1 1 3 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Wireframe''' 
				#value: #menuViewWireframe ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Solid''' 
				#value: #menuViewSolid ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Regen''    ' 
				#value: #menuViewRegen ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''TiltRotate''' 
				#value: #menuViewTiltRotateWorld ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomIn''' 
				#value: #menuViewZoomIn ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomOut''    ' 
				#value: #menuViewZoomOut ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Animation''' 
				#value: #menuSimulationAnimation ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Inspect''' 
				#value: #menuInspect ) ) #(18 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.Editor class</class-id> <category>parcel load/unload/save</category>

<body package="xCAD" selector="postLoadFor:">postLoadFor: pkg 
	"self postLoadFor: nil."

	self new menuExplainAboutStCAD</body>
</methods>


<methods>
<class-id>StCAD.Editor</class-id> <category>initialize-release</category>

<body package="xCAD" selector="postBuildWith1:">postBuildWith1: aBuilder 
	super postBuildWith: aBuilder.
	self treeView list root: StCAD.StGeo.GEOTreeNode new displayIt: true.
	self treeView selectionIndexHolder onChangeSend: #updateCadViewFromTreeView to: self.
	self interface
		when: #select
		ask: self
		perform: #updateTreeViewFromCadView</body>

<body package="xCAD" selector="postBuildWith2:">postBuildWith2: aBuilder 
	super postBuildWith: aBuilder.
	self treeView list root: StCAD.StGeo.GEOTreeNode new displayIt: true.
	(self widgetAt: #treeViewID) 
		when: #selectionChanged
		ask: self
		perform: #updateCadViewFromTreeView.
	self interface 
		when: #select
		ask: self
		perform: #updateTreeViewFromCadView</body>
</methods>

<methods>
<class-id>StCAD.Editor</class-id> <category>menubar items</category>

<body package="xCAD" selector="stringPOVcam">stringPOVcam
	^'// freeCAD: 3D CAD with Motion Simulation  by  askoh.com

camera {
  direction &lt; 0, 0, -1&gt;    //-1 = right hand rule. 1 = left hand rule.
  up    &lt; 0, 1, 0&gt;            //Do not change.
  right   &lt; 4/3, 0, 0&gt;         //Must equal Width/Height ratio of the image.'</body>
</methods>

<methods>
<class-id>StCAD.Editor</class-id> <category>menuExplain</category>

<body package="xCAD" selector="menuExplainAboutfreeCAD">menuExplainAboutfreeCAD
	| labelString |
	labelString := 'About freeCAD          By God''s Grace'.
	self openExplainFile: 'StCADEditorMenuExplainAboutfreeCAD.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainAboutPatch">menuExplainAboutPatch
	| labelString text stop block start |
	labelString := 'Explain Patch          ' 
				, StCAD.StDoc.AdData adTitle title.
	text := #'Copyright (C) 2001-2007, A-S Koh, All Rights Reserved.

The current patch being used is
patch90.zip

For the latest information, freeware downloads, patches, examples and open source of ''freeCAD'', visit:
http://www.askoh.com
'.
	text := text asText.
	stop := 1.
	block := 
			[:string :emphasis | 
			start := text findString: string startingAt: stop.
			stop := start + string size - 1.
			text 
				emphasizeFrom: start
				to: stop
				with: emphasis].
	block value: 'patch90.zip' value: #(#bold #large).
	block value: 'http://www.askoh.com' value: #(#bold #large).
	StCAD.StDoc.Editor 
		openOn: text
		readOnly: true
		label: labelString</body>

<body package="xCAD" selector="menuExplainAboutStCAD">menuExplainAboutStCAD
	| labelString |
	labelString := 'What is StCAD?'.
	self openExplainFile: 'StCADEditorMenuExplainAboutStCAD.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainIntroduction">menuExplainIntroduction
	| labelString |
	labelString := 'What is freeCAD?'.
	self openExplainFile: 'StCADEditorMenuExplainIntroduction.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSponsorAshlarVellum">menuSponsorAshlarVellum
	| appBuilder appWindow selfWindow |
	appBuilder := StCAD.StDoc.AdData openAshlarVellumText.
	appWindow := appBuilder window.
	builder notNil
		ifTrue: 
			[appWindow application: self.
			appWindow beSlave.
			selfWindow := builder window.
			selfWindow application: self.
			selfWindow beMaster]</body>

<body package="xCAD" selector="menuSponsorCorporate">menuSponsorCorporate
	| labelString |
	labelString := 'Explain Corporate Sponsorship'.
	self openExplainFile: 'StCADEditorMenuSponsorCorporate.sdoc' label: labelString</body>

<body package="xCAD" selector="menuSponsorIndividual">menuSponsorIndividual
	| labelString |
	labelString := 'Explain Individual Sponsorship'.
	self openExplainFile: 'StCADEditorMenuSponsorIndividual.sdoc' label: labelString</body>
</methods>

<methods>
<class-id>StCAD.Editor</class-id> <category>accessing</category>

<body package="xCAD" selector="interfaceClass">interfaceClass
	^CADDrawingInterface</body>

<body package="xCAD" selector="pclString">pclString
	^'freecad*.pcl'</body>

<body package="xCAD" selector="title">title
	^'freeCAD          Sponsor Message'</body>
</methods>


<methods>
<class-id>StCAD.CADSMEditor class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Test' 
							#value: #menuExplainQuickTest ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Quick Start' 
							#value: #menuExplainQuickStart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Introduction' 
							#value: #menuExplainIntroduction ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tree View' 
							#value: #menuExplainTreeView ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Usage' 
							#value: #menuExplainUsage ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Troubleshoot' 
							#value: #menuExplainTroubleshoot ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'About' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'CADSM' 
										#value: #menuExplainAboutCADSM ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Patch' 
										#value: #menuExplainAboutPatch ) ) #(2 ) nil ) ) ) #(2 5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'File' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuFileExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'New' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileNewAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileNewPart 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Open' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileOpenAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileOpenPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF New' 
										#value: #menuFileOpenDXFNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF Update' 
										#value: #menuFileOpenDXFUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP New' 
										#value: #menuFileOpenSTEPNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP Update' 
										#value: #menuFileOpenSTEPUpdate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES *.ppo' 
										#value: #menuFileOpenMOSESppo ) ) #(7 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#value: #menuFileSaveAsPart ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Save As Text' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Assembly' 
										#value: #menuFileSaveAsTextAssembly ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Part' 
										#enabled: false 
										#value: #menuFileSaveAsTextPart 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview' 
										#value: #menuFileSaveAsTextPDMSReview ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'POV-Ray' 
										#value: #menuFileSaveAsTextPOVRay 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: 'Current State' 
													#value: #menuFileSaveAsTextPOVRayCurrent ) 
												#(#{UI.MenuItem} 
													#rawLabel: 'Time Series' 
													#value: #menuFileSaveAsTextPOVRaySeries ) ) #(2 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axes' 
										#value: #menuFileSaveAsTextRobotAxes ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Properties' 
							#enabled: false 
							#value: #menuFileProperties 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Exit' 
							#value: #menuFileExit ) ) #(3 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuEditExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Undo' 
							#value: #menuEditUndo ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Find' 
							#enabled: false 
							#value: #menuEditFind 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Copy' 
							#enabled: false 
							#value: #menuEditCopy 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Cut' 
							#value: #menuEditCut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Paste' 
							#enabled: false 
							#value: #menuEditPaste 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly Size' 
							#value: #menuEditAssemblySize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part Size' 
							#value: #menuEditPartSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker Size' 
							#value: #menuEditMarkerSize ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuEditNotes ) ) #(6 4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuViewExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewYupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewYupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z right' 
										#value: #menuViewYupZright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Z left' 
										#value: #menuViewYupZleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewYupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewYupQuadmpp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + -' 
										#value: #menuViewYupQuadmpm ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + -' 
										#value: #menuViewYupQuadppm ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Z up' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'X right' 
										#value: #menuViewZupXright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'X left' 
										#value: #menuViewZupXleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y right' 
										#value: #menuViewZupYright ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Y left' 
										#value: #menuViewZupYleft ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + + +' 
										#value: #menuViewZupQuadppp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad + - +' 
										#value: #menuViewZupQuadpmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - - +' 
										#value: #menuViewZupQuadmmp ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quad - + +' 
										#value: #menuViewZupQuadmpp ) ) #(8 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Y up' 
							#enabled: false 
							#value: #menuViewXrightYup 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'X right Z down' 
							#enabled: false 
							#value: #menuViewXrightZdown 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Y up Z left' 
							#enabled: false 
							#value: #menuViewYupZleft 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Wireframe' 
							#value: #menuViewWireframe ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Solid' 
							#value: #menuViewSolid ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Tilt Rotate World' 
							#value: #menuViewTiltRotateWorld ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Show' 
							#enabled: false 
							#value: #menuViewShow 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Transcript' 
							#value: #menuViewTranscript ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Notes' 
							#value: #menuViewNotes ) ) #(6 2 6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Select' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuSelectExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Plane' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=Y' 
										#value: #menuSelectPlaneXrightYup ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate x' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatex90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatex180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatex270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate y' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatey90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatey180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatey270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Rotate z' 
										#submenu: #(#{UI.Menu} #(
												#(#{UI.MenuItem} 
													#rawLabel: '90 deg' 
													#value: #menuSelectPlaneRotatez90 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '180 deg' 
													#value: #menuSelectPlaneRotatez180 ) 
												#(#{UI.MenuItem} 
													#rawLabel: '270 deg' 
													#value: #menuSelectPlaneRotatez270 ) ) #(3 ) nil ) ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=X y=-Z' 
										#enabled: false 
										#value: #menuSelectPlaneXrightZdown 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'x=-Z y=Y' 
										#enabled: false 
										#value: #menuSelectPlaneYupZleft 
										#hidden: true ) ) #(6 ) nil ) ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Insert' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuInsertExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Assembly' 
							#value: #menuInsertAssembly ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Part' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'New' 
										#value: #menuInsertPartNew ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'File' 
										#value: #menuInsertPartFile ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'DXF' 
										#value: #menuInsertPartDXF ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'STEP' 
										#value: #menuInsertPartSTEP ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Sketch' 
							#value: #menuInsertSketch ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Feature' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Extrusion' 
										#value: #menuInsertFeatureExtrusion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Cut' 
										#enabled: false 
										#value: #menuInsertFeatureCut 
										#hidden: true ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Marker' 
							#value: #menuInsertMarker ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Others' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'MOSES Frame' 
										#value: #menuInsertMOSESFrame ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PDMSReview Frame' 
										#value: #menuInsertPDMSFrame ) ) #(2 ) nil ) ) ) #(6 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Draw' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#value: #menuDrawExplain ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Line' 
							#enabled: false 
							#value: #menuDrawLine 
							#hidden: true ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Rectangle' 
							#value: #menuDrawRectangle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Circle' 
							#value: #menuDrawCircle ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Ellipse' 
							#value: #menuDrawEllipse ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Polyline' 
							#value: #menuDrawPolyline ) ) #(6 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Kinematic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Joint' 
										#value: #menuKinematicExplainJoint ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Motion' 
										#value: #menuKinematicExplainMotion ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'KinematicIJ' 
										#value: #menuKinematicExplainKineIJ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuKinematicExplainCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Redundant Constraint' 
										#value: #menuKinematicExplainRedundantConstraint ) ) #(4 1 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Joint' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'AngleIzJz' 
										#value: #menuJointAngle ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Constant VelocityZ' 
										#value: #menuJointConstantVelocityZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Coupler' 
										#enabled: false 
										#value: #menuJointCoupler 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Curve On Curve' 
										#value: #menuJointCurveOnCurve ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylindricalZ' 
										#value: #menuJointCylindricalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'CylSph' 
										#value: #menuJointCylSph ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Fixed' 
										#value: #menuJointFixed ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'GearZ' 
										#value: #menuJointGear ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Line In PlaneXY' 
										#value: #menuJointLineInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'No Rotation' 
										#value: #menuJointNoRotation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelZ' 
										#value: #menuJointParallelZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ParallelGearZ' 
										#value: #menuJointParallelGear ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PerpendicularZ' 
										#value: #menuJointPerpendicularZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'PlanarXY' 
										#value: #menuJointPlanarXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In Curve' 
										#enabled: false 
										#value: #menuJointPointInCurve 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In LineZ' 
										#value: #menuJointPointInLineZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Point In PlaneXY' 
										#value: #menuJointPointInPlaneXY ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RackX And PinionZ' 
										#value: #menuJointRackXAndPinionZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevoluteZ' 
										#value: #menuJointRevoluteZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RevCyl' 
										#value: #menuJointRevCyl ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ScrewZ' 
										#value: #menuJointScrewZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Spherical' 
										#value: #menuJointSpherical ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'SphSph' 
										#value: #menuJointSphSph ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuJointTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'UniversalZ' 
										#value: #menuJointUniversalZ ) ) #(25 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Motion' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuMotionGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'RotationalZ' 
										#value: #menuMotionRotationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TranslationalZ' 
										#value: #menuMotionTranslationalZ ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'AllowZRotation' 
										#value: #menuAllowZRotation ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'KinematicIJ' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Create' 
										#value: #menuKinematicKineIJCreate ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Robot Axis' 
										#value: #menuKinematicKineIJRobotAxis ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Coupler' 
							#enabled: false 
							#value: #menuKinematicCoupler 
							#hidden: true ) ) #(5 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Dynamic' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Mass' 
										#value: #menuDynamicExplainMass ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'ForceTorque' 
										#value: #menuDynamicExplainForceTorque ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Gravity' 
										#value: #menuDynamicExplainGravity ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'General' 
										#value: #menuDynamicForceTorqueGeneral ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'In-Line' 
										#value: #menuDynamicForceTorqueInLine ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Gravity' 
							#value: #menuDynamicGravity ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Simulation' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Initial Condition' 
										#value: #menuSimulationExplainIC ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Kinematic' 
										#value: #menuSimulationExplainKinematic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Dynamic' 
										#value: #menuSimulationExplainDynamic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Quasi Static' 
										#value: #menuSimulationExplainQuasiStatic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Stop' 
										#value: #menuSimulationExplainStop ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Animation' 
										#value: #menuSimulationExplainAnimation ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Plot' 
										#value: #menuSimulationExplainPlot ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Vector' 
										#enabled: false 
										#value: #menuSimulationExplainVector 
										#hidden: true ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'FreeBody' 
										#enabled: false 
										#value: #menuSimulationExplainFreeBody 
										#hidden: true ) ) #(9 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Initial Conditions' 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Input State' 
										#value: #menuSimulationPreviousInputState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Previous Assembled State' 
										#value: #menuSimulationPreviousAssembledState ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Zero All Velocities' 
										#value: #menuSimulationZeroAllVelocities ) ) #(3 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Kinematic' 
							#value: #menuSimulationKinematic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Dynamic' 
							#value: #menuSimulationDynamic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'QuasiStatic' 
							#value: #menuSimulationQuasiStatic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Stop' 
							#value: #menuSimulationStop ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Animation' 
							#value: #menuSimulationAnimation ) ) #(1 1 4 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Wireframe''' 
				#value: #menuViewWireframe ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Solid''' 
				#value: #menuViewSolid ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Regen''    ' 
				#value: #menuViewRegen ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''TiltRotate''' 
				#value: #menuViewTiltRotateWorld ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomIn''' 
				#value: #menuViewZoomIn ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''ZoomOut''    ' 
				#value: #menuViewZoomOut ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Animation''' 
				#value: #menuSimulationAnimation ) 
			#(#{UI.MenuItem} 
				#rawLabel: '''Inspect''' 
				#value: #menuInspect ) ) #(18 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADSMEditor class</class-id> <category>interface specs</category>

<body package="xCAD" selector="subcanvasAdButtonSpec">subcanvasAdButtonSpec
	"UIPainter new openOnClass: self andSelector: #subcanvasAdButtonSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'CADSM                                CADSM' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 362 246 1002 726 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 300 0 0 1 ) 
					#name: #selection 
					#isOpaque: true 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -33 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -33 1 ) 
					#name: #treeViewID 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 302 0 -32 1 0 1 0 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'CADSM: 3D CAD with Motion Simulation' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 386 241 1026 721 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 300 0 0 1.0 ) 
					#name: #selection 
					#isOpaque: true 
					#model: #selection 
					#isReadOnly: true ) 
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.2 0 0 0 1 -33 1 ) 
					#name: #cadView 
					#flags: 11 
					#component: #cadView ) 
				#(#{UI.TreeViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 0.2 -33 1 ) 
					#name: #treeViewID 
					#flags: 15 
					#model: #treeView 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: 
						#updateTreeModel: 
						#doubleClickSelector: 
						#doubleClick: ) 
					#menu: #menuTreeView 
					#useModifierKeys: true 
					#selectionType: #highlight 
					#displayStringSelector: #displayString 
					#inPlaceEditedSelector: 
					#inPlaceEdit: ) 
				#(#{UI.LabelSpec} 
					#properties: #(#{UI.PropertyListDictionary} #labelFromApplication true ) 
					#layout: #(#{Graphics.LayoutOrigin} 305 0 -26 1 ) 
					#name: #aLabelID 
					#isOpaque: true 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
					#label: #aLabel ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADSMEditor</class-id> <category>menuExplain</category>

<body package="xCAD" selector="menuExplainAboutCADSM">menuExplainAboutCADSM
	| labelString |
	labelString := 'About CADSM'.
	self openExplainFile: 'StCADEditorMenuExplainAboutCADSM.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuExplainAboutPatch">menuExplainAboutPatch
	| labelString text stop block start |
	labelString := 'Explain Patch          ' 
				, StCAD.StDoc.AdData adTitle title.
	text := #'Copyright (C) 2001-2004, A-S Koh, All Rights Reserved.

CADSM1 was created on 2004/08/24.
The current patch being used is
patch11.zip

For the latest information, download, patch and examples of CADSM, visit:
http://www.cadsm.com
'.
	text := text asText.
	stop := 1.
	block := 
			[:string :emphasis | 
			start := text findString: string startingAt: stop.
			stop := start + string size - 1.
			text 
				emphasizeFrom: start
				to: stop
				with: emphasis].
	block value: 'patch11.zip' value: #(#bold #large).
	block value: 'http://www.cadsm.com' value: #(#bold #large).
	StCAD.StDoc.Editor 
		openOn: text
		readOnly: true
		label: labelString</body>

<body package="xCAD" selector="menuExplainIntroduction">menuExplainIntroduction
	| labelString |
	labelString := 'What is CADSM?'.
	self openExplainFile: 'StCADEditorMenuExplainIntroduction.sdoc' label: labelString</body>
</methods>

<methods>
<class-id>StCAD.CADSMEditor</class-id> <category>accessing</category>

<body package="xCAD" selector="aLabel">aLabel
	^CADSM.UI.RegistrationDialog aDisplayString</body>

<body package="xCAD" selector="interfaceClass">interfaceClass
	^CADDrawingInterface</body>

<body package="xCAD" selector="longTitle">longTitle
	^'CADSM: 3D CAD with Motion Simulation  by  cadsm.com'</body>

<body package="xCAD" selector="pclString">pclString
	^'cadsm*.pcl'</body>

<body package="xCAD" selector="stringPOVcam">stringPOVcam
	^'// CADSM: 3D CAD with Motion Simulation  by  cadsm.com

camera {
  direction &lt; 0, 0, -1&gt;    //-1 = right hand rule. 1 = left hand rule.
  up    &lt; 0, 1, 0&gt;            //Do not change.
  right   &lt; 4/3, 0, 0&gt;         //Must equal Width/Height ratio of the image.'</body>

<body package="xCAD" selector="title">title
	^'CADSM'</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMFunctionXY</class-id> <category>CAD</category>

<body package="xCAD" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPutAll: self class functionSymbol.
	aStream nextPut: $(.
	x cadStringOn: aStream.
	aStream nextPutAll: ', '.
	y cadStringOn: aStream.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.StMath.StMPower</class-id> <category>CAD</category>

<body package="xCAD" selector="cadStringOn:">cadStringOn: aStream 
	x cadStringOn: aStream.
	aStream nextPutAll: '^'.
	y cadStringOn: aStream</body>
</methods>


<methods>
<class-id>StCAD.BOSSReader</class-id> <category>reading-imports</category>

<body package="xCAD" selector="importClass:">importClass: info 
	| classSymbol newClassSymbol |
	classSymbol := info first.
	((('CAD*' match: classSymbol) and: [('CADSM.*' match: classSymbol) not]) 
		or: 
			[('GEO*' match: classSymbol) 
				or: [('StM*' match: classSymbol) or: ['MbD*' match: classSymbol]]]) 
			ifTrue: [newClassSymbol := ('StCAD.' , classSymbol) asSymbol].
	('CADSM.UI.DXFBLOCK' match: classSymbol) 
		ifTrue: [newClassSymbol := 'CADSM.UI.DXF.DXFBLOCK' asSymbol].
	('CADSM.Geo.*' match: classSymbol) 
		ifTrue: 
			[('CADSM.Geo.CADSMGeo*' match: classSymbol) 
				ifFalse: 
					[newClassSymbol := (classSymbol copyReplaceAll: 'CADSM.Geo.'
								with: 'CADSM.Geo.CADSMGeo') asSymbol]].
	('CADSM.Misc.*' match: classSymbol) 
		ifTrue: 
			[('CADSM.Misc.CADSMMisc*' match: classSymbol) 
				ifFalse: 
					[newClassSymbol := (classSymbol copyReplaceAll: 'CADSM.Misc.'
								with: 'CADSM.Misc.CADSMMisc') asSymbol]].
	newClassSymbol ifNotNil: [info at: 1 put: newClassSymbol].
	^super importClass: info</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJ</class-id> <category>CAD</category>

<body package="xCAD" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPutAll: self class functionSymbol.
	aStream nextPut: $(.
	aStream nextPutAll: geoIJ name.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.CADPlot class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Plotting                            freeCAD' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 384 288 1024 768 ) 
			#flags: 12 
			#menu: #menuBar 
			#colors: 
			#(#{UI.LookPreferences} 
				#setForegroundColor: #(#{Graphics.ColorValue} #black ) 
				#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ChartViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 0 1 ) 
					#name: #plotViewID 
					#model: #dataSeries 
					#chartType: #StCAD_XYChartView 
					#dataSeries: 
					#(#{UI.ChartDataSpec} 
						#series: #(
							#(#{UI.ChartDataSetSpec} 
								#aspect: #timetime 
								#name: 'New-1' 
								#look: 
								#(#{UI.ChartElementLookSpec} 
									#lineWidth: 2 ) ) ) ) 
					#options: 
					#(#{UI.LineChartOptionsSpec} 
						#showMarker: false 
						#showLine: true ) 
					#xDataAxis: 
					#(#{UI.ChartingValueAxisSpec} 
						#title: ' ' 
						#unit: '' 
						#labelsMarkAt: #majorMarks 
						#labelFormat: #float ) 
					#yAxis: 
					#(#{UI.ChartingValueAxisSpec} 
						#scale: 
						#(#{UI.ChartingScaleSpec} 
							#invert: true ) 
						#title: ' ' 
						#unit: '' 
						#labelFormat: #float ) 
					#legendPosition: 2 ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADPlot class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#value: #menuExplain 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Plot' 
							#value: #menuExplainPlot ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'View' 
							#value: #menuExplainView ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #menuPlot 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Select' 
							#value: #menuPlotSelect ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Fourier Transform' 
							#value: #menuPlotFFT ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Export' 
							#value: #menuPlotExport ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Fit All' 
							#value: #menuViewFitAll ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Log x' 
							#nameKey: #menuViewLogxID 
							#value: #menuViewLogx 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Log y' 
							#nameKey: #menuViewLogyID 
							#value: #menuViewLogy 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Equal Scale' 
							#nameKey: #menuViewEqualScaleID 
							#value: #menuViewEqualScale 
							#indication: false ) ) #(3 3 ) nil ) ) ) #(3 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADPlot class</class-id> <category>instance creation</category>

<body package="xCAD" selector="basicOpenOn:withSpec:">basicOpenOn: geoItem withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog geoItem value: geoItem.
	newDialog dataSeries value: geoItem dataSeriesForChart.
	newDialog plotTypes: geoItem plotTypes.
	^newDialog openInterface: aSymbol</body>

<body package="xCAD" selector="openOn:withSpec:">openOn: geoItem withSpec: aSymbol 
	| builder |
	builder := self basicOpenOn: geoItem withSpec: aSymbol.
	builder window label: ('Plotting &lt;1s&gt;' expandMacrosWith: geoItem fullName).
	^builder</body>
</methods>


<methods>
<class-id>StCAD.CADPlot</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	geoItem := nil asValue.
	dataSeries := nil asValue</body>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	plotView := (aBuilder componentAt: #plotViewID) widget</body>
</methods>

<methods>
<class-id>StCAD.CADPlot</class-id> <category>accessing</category>

<body package="xCAD" selector="dataSeries">dataSeries
	^dataSeries</body>

<body package="xCAD" selector="geoItem">geoItem
	^geoItem</body>

<body package="xCAD" selector="menuBar">menuBar
	| answer |
	answer := self class menuBar.
	(answer atNameKey: #menuViewEqualScaleID)
		indicationSelector: #isEqualScale.
	^answer</body>

<body package="xCAD" selector="plotTypes">plotTypes
	^plotTypes</body>

<body package="xCAD" selector="plotTypes:">plotTypes: collection 
	plotTypes := collection</body>

<body package="xCAD" selector="plotView">plotView
	^plotView</body>
</methods>

<methods>
<class-id>StCAD.CADPlot</class-id> <category>menu items</category>

<body package="xCAD" selector="isEqualScale">isEqualScale
	^plotView isEqualScale</body>

<body package="xCAD" selector="menuExplainPlot">menuExplainPlot
	| labelString |
	labelString := 'Explain Plot'.
	self openExplainFile: 'StCADPlotMenuExplainPlot.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExplainView">menuExplainView
	| labelString |
	labelString := 'Explain View'.
	self openExplainFile: 'StCADPlotMenuExplainView.sdoc' label: labelString</body>

<body package="xCAD" selector="menuPlotExport">menuPlotExport
	| titleString filterArray filenameString newName writeStream messages aij aijString prompt originalDir newDir |
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Export tabular data.'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.txt' description: '*.txt  (text)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := nil.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename tail].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameString
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to write tabular data.  Use wildcards (*.txt) to get list of relevant data files.'.
			originalDir := Filename currentDirectory directory.
			newDir := geoItem value interface cadApp fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: '*.txt']
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[writeStream := newName asFilename writeStream.
			messages := OrderedCollection new.
			messages add: (plotTypes at: 1) x.
			plotTypes do: [:plotType | messages add: plotType y].
			messages
				do: 
					[:message | 
					writeStream nextPutAll: message asString.
					writeStream tab].
			writeStream cr.
			dataSeries value
				do: 
					[:data | 
					messages
						do: 
							[:message | 
							aij := data perform: message.
							aij == nil ifTrue: [aij := 0.0d].
							aijString := aij printString.
							aijString last == $d
								ifTrue: [aijString replaceAll: $d with: Character space]
								ifFalse: [aijString replaceAll: $d with: $e].
							writeStream nextPutAll: aijString.
							writeStream tab].
					writeStream cr].
			writeStream flush; close]</body>

<body package="xCAD" selector="menuPlotFFT">menuPlotFFT
	| tdelta series xs ys ft appWindow selfWindow m n newSeries rowi istart iend dummy rawSeries |
	(plotTypes isSequenceable and: [plotTypes first x = #time]) 
		ifTrue: 
			[rawSeries := dataSeries value.
			tdelta := (((rawSeries at: 2) perform: #time) 
						- ((rawSeries at: 1) perform: #time)) abs.
			series := OrderedCollection new.
			istart := 1.
			iend := rawSeries size.
			dummy := Array with: istart with: iend.
			(CADFourierTransformDialog openOn: dummy) 
				ifTrue: 
					[istart := dummy at: 1.
					iend := dummy at: 2.
					plotTypes do: 
							[:plotType | 
							xs := StMArray new: iend - istart + 1.
							istart to: iend
								do: [:i | xs at: i - istart + 1 put: ((rawSeries at: i) perform: plotType y)].
							ys := nil.
							ft := StMFourierTransform new.
							ft 
								xs: xs
								ys: ys
								delta: tdelta.
							ft transform.
							series add: ft transformSeriesPosFreqOnly].
					m := series size.
					n := series first size.
					newSeries := StMFullMatrix new: n by: m.
					1 to: n
						do: 
							[:i | 
							rowi := newSeries at: i.
							1 to: m do: [:j | rowi at: j put: ((series at: j) at: i)]].
					appWindow := (CADFourierPlot 
								openOn: newSeries
								plotTypes: plotTypes
								withSpec: #windowSpec) window.
					appWindow label: ('Fourier Transform of &lt;1s&gt;' 
								expandMacrosWith: geoItem value fullName).
					appWindow application: self.
					appWindow beSlave.
					selfWindow := builder window.
					selfWindow application: self.
					selfWindow beMaster]]</body>

<body package="xCAD" selector="menuPlotSelect">menuPlotSelect
	CADPlotDialog openOn: self withSpec: #windowSpec</body>

<body package="xCAD" selector="menuViewEqualScale">menuViewEqualScale
	plotView controller menuEqualScale</body>

<body package="xCAD" selector="menuViewFitAll">menuViewFitAll
	plotView controller menuFitAll</body>

<body package="xCAD" selector="menuViewLogx">menuViewLogx
	| menuItem indication scaleType |
	menuItem := (builder menuAt: #menuBar) atNameKey: #menuViewLogxID.
	indication := menuItem indication.
	menuItem indication: indication not.
	scaleType := menuItem indication ifTrue: [#log] ifFalse: [#normal].
	self setXScaleType: scaleType.
	plotView invalidate</body>

<body package="xCAD" selector="menuViewLogy">menuViewLogy
	| menuItem indication scaleType |
	menuItem := (builder menuAt: #menuBar) atNameKey: #menuViewLogyID.
	indication := menuItem indication.
	menuItem indication: indication not.
	scaleType := menuItem indication ifTrue: [#log] ifFalse: [#normal].
	self setYScaleType: scaleType.
	plotView invalidate</body>

<body package="xCAD" selector="menuViewZoomIn">menuViewZoomIn
	plotView controller menuZoomIn</body>

<body package="xCAD" selector="menuViewZoomOut">menuViewZoomOut
	plotView controller menuZoomOut</body>

<body package="xCAD" selector="openExplainFile:label:">openExplainFile: aFilename label: labelString 
	| filepath newLabelString |
	filepath := (Filename fromComponents: #('resource' 'explain'))
				construct: aFilename.
	newLabelString := labelString , '                ' , StCAD.StDoc.AdData adTitle title.
	[self openReadOnlyFile: filepath label: newLabelString]
		on: OsInaccessibleError
		do: 
			[:ex | 
			| dirString |
			dirString := (Filename fromComponents: #('resource' 'explain')) asString.
			Dialog warn: ('All Explain files (*.sdoc) should be in the subsubdirectory ''&lt; 1s &gt;''. &lt;n&gt;When unzipping cadsm*.zip and patch*.zip make sure that subdirectory information are preserved. &lt;n&gt;Otherwise, create subsubdirectory ''&lt; 1s &gt;'' and move all *.sdoc into it.' expandMacrosWith: dirString)]</body>

<body package="xCAD" selector="openReadOnlyFile:label:">openReadOnlyFile: aFilename label: labelString 
	| app appWindow selfWindow |
	app := StCAD.StDoc.Editor new.
	app openInterface: #readOnlyWindowSpec.
	app loadFile: aFilename.
	appWindow := app builder window.
	appWindow label: labelString.
	builder notNil
		ifTrue: 
			[appWindow application: self.
			appWindow beSlave.
			selfWindow := builder window.
			selfWindow application: self.
			selfWindow beMaster]</body>

<body package="xCAD" selector="setXScaleType:">setXScaleType: symbol 
	(symbol == #normal or: [symbol == #log]) 
		ifTrue: [plotView grid x newScaleOfType: symbol]
		ifFalse: [Dialog warn: 'Scale type must be #normal or #log.']</body>

<body package="xCAD" selector="setYScaleType:">setYScaleType: symbol 
	(symbol == #normal or: [symbol == #log])
		ifTrue: 
			[plotView grid y newScaleOfType: symbol.
			plotView grid y scale decrease]
		ifFalse: [Dialog warn: 'Scale type must be #normal or #log.']</body>
</methods>


<methods>
<class-id>StCAD.CADFourierPlot class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Plotting                            freeCAD' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 390 308 1030 788 ) 
			#flags: 12 
			#menu: #menuBar 
			#colors: 
			#(#{UI.LookPreferences} 
				#setForegroundColor: #(#{Graphics.ColorValue} #black ) 
				#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ChartViewSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 0 1 ) 
					#name: #plotViewID 
					#model: #dataSeries 
					#chartType: #StCAD_XYChartView 
					#dataSeries: 
					#(#{UI.ChartDataSpec} 
						#series: #(
							#(#{UI.ChartDataSetSpec} 
								#aspect: #timetime 
								#name: 'New-1' 
								#look: 
								#(#{UI.ChartElementLookSpec} 
									#lineWidth: 2 ) ) ) ) 
					#options: 
					#(#{UI.LineChartOptionsSpec} 
						#showMarker: false 
						#showLine: true ) 
					#xDataAxis: 
					#(#{UI.ChartingValueAxisSpec} 
						#title: ' ' 
						#unit: '' 
						#labelsMarkAt: #majorMarks 
						#labelFormat: #float ) 
					#yAxis: 
					#(#{UI.ChartingValueAxisSpec} 
						#scale: 
						#(#{UI.ChartingScaleSpec} 
							#invert: true ) 
						#title: ' ' 
						#unit: '' 
						#labelFormat: #float ) 
					#legendPosition: 2 ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADFourierPlot class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#value: #menuExplain 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Plot' 
							#value: #menuExplainPlot ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'View' 
							#value: #menuExplainView ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #menuPlot 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Spectral Density' 
							#value: #menuPlotSpectralDensity ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Magnitude' 
							#value: #menuPlotMagnitude ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Phase' 
							#value: #menuPlotPhase ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Real Part' 
							#value: #menuPlotRealPart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Imaginary Part' 
							#value: #menuPlotImaginaryPart ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Export' 
							#value: #menuPlotExport ) ) #(5 1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'View' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Fit All' 
							#value: #menuViewFitAll ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom In' 
							#value: #menuViewZoomIn ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Zoom Out' 
							#value: #menuViewZoomOut ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Log x' 
							#nameKey: #menuViewLogxID 
							#value: #menuViewLogx 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Log y' 
							#nameKey: #menuViewLogyID 
							#value: #menuViewLogy 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Equal Scale' 
							#nameKey: #menuViewEqualScaleID 
							#value: #menuViewEqualScale 
							#indication: false ) ) #(3 3 ) nil ) ) ) #(3 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADFourierPlot class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:plotTypes:withSpec:">openOn: series plotTypes: plotTypes withSpec: aSymbol 
	| newPlot |
	newPlot := super new.
	newPlot geoItem value: nil.
	newPlot dataSeries value: series.
	newPlot plotTypes: plotTypes.
	newPlot allButOpenInterface: aSymbol.
	newPlot menuPlotSpectralDensity.
	^newPlot finallyOpen</body>

<body package="xCAD" selector="openOn:withSpec:">openOn: series withSpec: aSymbol 
	| newPlot |
	self halt.
	newPlot := super new.
	newPlot geoItem value: nil.
	newPlot dataSeries value: series.
	newPlot plotTypes: (Array with: (Point x: #f y: #magnitude)).
	^newPlot openInterface: aSymbol</body>
</methods>

<methods>
<class-id>StCAD.CADFourierPlot class</class-id> <category>accessing</category>

<body package="xCAD" selector="initYLabels">initYLabels
	YLabels := (Dictionary new)
				at: #magnitude put: 'magFT';
				at: #phaseDegrees put: 'phaseFT';
				at: #aFx put: 'reFT';
				at: #aFy put: 'imFT';
				yourself</body>
</methods>

<methods>
<class-id>StCAD.CADFourierPlot class</class-id> <category>class initialization</category>

<body package="xCAD" selector="initialize">initialize
	self initYLabels</body>
</methods>


<methods>
<class-id>StCAD.CADFourierPlot</class-id> <category>menu items</category>

<body package="xCAD" selector="menuExplainPlot">menuExplainPlot
	| labelString |
	labelString := 'Explain Plot'.
	self openExplainFile: 'StCADFourierPlotMenuExplainPlot.sdoc'
		label: labelString</body>

<body package="xCAD" selector="menuPlotExport">menuPlotExport
	| titleString filterArray filenameString newName writeStream messages prompt originalDir newDir block |
	(('win32*' match: OSHandle currentPlatformID) 
		or: ['unix*linux*' match: OSHandle currentPlatformID]) 
			ifTrue: 
				[titleString := 'Export tabular data.'.
				filterArray := OrderedCollection new.
				filterArray 
					add: (CommonFileFilter filter: '*.txt' description: '*.txt  (text)').
				filterArray 
					add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
				filenameString := nil.
				filenameString := filenameString isNil 
							ifTrue: ['']
							ifFalse: [filenameString asFilename tail].
				newName := CommonFileSelectionDialog 
							saveTitle: titleString
							filters: filterArray
							filename: filenameString
							promptOverwrite: true]
			ifFalse: 
				[prompt := 'Enter filename to write tabular data.  Use wildcards (*.txt) to get list of relevant data files.'.
				originalDir := Filename currentDirectory directory.
				newDir := geoItem value interface cadApp fileName asFilename directory.
				newDir beCurrentDirectory.
				newName := [Dialog requestFileName: prompt default: '*.txt'] 
							ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not]) 
		ifTrue: 
			[writeStream := newName asFilename writeStream.
			messages := OrderedCollection new.
			messages add: (plotTypes at: 1) x.
			plotTypes do: [:plotType | messages add: plotType y].
			messages do: 
					[:message | 
					writeStream nextPutAll: message asString.
					writeStream tab].
			writeStream cr.
			messages := OrderedCollection new.
			messages add: #f.
			plotTypes do: [:plotType | messages add: yType].
			messages do: 
					[:message | 
					writeStream nextPutAll: message asString.
					writeStream tab].
			writeStream cr.
			block := 
					[:aij | 
					| aijString |
					aijString := (aij == nil ifTrue: [0.0d] ifFalse: [aij]) printString.
					aijString last == $d 
						ifTrue: [aijString replaceAll: $d with: Character space]
						ifFalse: [aijString replaceAll: $d with: $e].
					writeStream nextPutAll: aijString.
					writeStream tab].
			dataSeries value do: 
					[:data | 
					block value: ((data at: 1) perform: #f).
					1 to: plotTypes size do: [:i | block value: ((data at: i) perform: yType)].
					writeStream cr].
			writeStream
				flush;
				close]</body>

<body package="xCAD" selector="menuPlotImaginaryPart">menuPlotImaginaryPart
	self plotSymbol: #aFy string: 'imFT'</body>

<body package="xCAD" selector="menuPlotMagnitude">menuPlotMagnitude
	self plotSymbol: #magnitude string: 'magFT'</body>

<body package="xCAD" selector="menuPlotPhase">menuPlotPhase
	self plotSymbol: #phaseDegrees string: 'argFT(degrees)'</body>

<body package="xCAD" selector="menuPlotPhase1">menuPlotPhase1
	self setXScaleType: #log.
	self setYScaleType: #normal.
	self plotSymbol: #phase string: 'argFT/rad'</body>

<body package="xCAD" selector="menuPlotRealPart">menuPlotRealPart
	self plotSymbol: #aFx string: 'reFT'</body>

<body package="xCAD" selector="menuPlotSpectralDensity">menuPlotSpectralDensity
	self plotSymbol: #oneSidedSpectralDensity
		string: 'OneSidedSpectralDensity_FT'</body>

<body package="xCAD" selector="plotSymbol:string:">plotSymbol: symbol string: string 
	| descriptors dd |
	yType := symbol.
	descriptors := Array new: plotTypes size.
	1 to: descriptors size
		do: 
			[:i | 
			dd := BG_ChartDataSetDescription new.
			dd name: (plotTypes at: i) y.
			dd adaptor: ((PluggableAdaptor new)
						getBlock: [:data | ((data at: i) perform: #f) @ ((data at: i) perform: symbol)]
							putBlock: [:b :v | ]
							updateBlock: [:b :a :p | false];
						yourself).
			descriptors at: i put: dd].
	plotView grid x title: 'frequency'.
	plotView grid x unit: 'Hz'.
	plotView grid y title: string.
	plotView grid y unit: ''.
	plotView descriptors: descriptors.
	dataSeries changed: #value</body>
</methods>

<methods>
<class-id>StCAD.CADFourierPlot</class-id> <category>accessing</category>

<body package="xCAD" selector="yType">yType
	^yType</body>
</methods>


<methods>
<class-id>UI.StCAD_XYChartController class</class-id> <category>resources</category>

<body package="xCAD" selector="menu">menu
	"MenuEditor new openOnClass: self andSelector: #menu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Fit All' 
				#value: #menuFitAll ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Zoom In' 
				#value: #menuZoomIn ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Zoom Out' 
				#value: #menuZoomOut ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Equal Scale' 
				#nameKey: #menuEqualScaleID 
				#value: #menuEqualScale ) ) #(3 1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>UI.StCAD_XYChartController</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initializeMenu">initializeMenu
	"Initialize the receiver's menu holder."

	menuHolder := self class menu asValue</body>
</methods>

<methods>
<class-id>UI.StCAD_XYChartController</class-id> <category>menu items</category>

<body package="xCAD" selector="menu">menu
	| answer |
	answer := self class menu.
	(answer atNameKey: #menuEqualScaleID)
		indication: view isEqualScale.
	^answer</body>

<body package="xCAD" selector="menuEqualScale">menuEqualScale
	view isEqualScale: view isEqualScale not.
	view invalidate</body>

<body package="xCAD" selector="menuFitAll">menuFitAll
	view grid x autoScale.
	view grid y autoScale.
	view invalidate</body>

<body package="xCAD" selector="menuZoomIn">menuZoomIn
	| zoomRectScreen rPaneTLRectTLPx rPaneTLRectBRPx rDataZoom1Data rDataZoom2Data minPt maxPt xaxis yaxis |
	zoomRectScreen := Rectangle fromUser.
	rPaneTLRectTLPx := view globalPointToLocal: (zoomRectScreen origin translatedBy: view topComponent globalOrigin negated).
	rPaneTLRectBRPx := view globalPointToLocal: (zoomRectScreen corner translatedBy: view topComponent globalOrigin negated).
	rDataZoom1Data := view grid applyInverseTo: rPaneTLRectTLPx.
	rDataZoom2Data := view grid applyInverseTo: rPaneTLRectBRPx.
	minPt := rDataZoom1Data min: rDataZoom2Data.
	maxPt := rDataZoom1Data max: rDataZoom2Data.
	xaxis := view grid x.
	yaxis := view grid y.
	xaxis manualScale.
	xaxis scale autoMin: minPt x max: maxPt x.
	yaxis manualScale.
	yaxis scale autoMin: minPt y max: maxPt y.
	view invalidate</body>

<body package="xCAD" selector="menuZoomOut">menuZoomOut
	| xaxis yaxis |
	xaxis := view grid x.
	xaxis manualScale.
	xaxis scale zoomOut.
	yaxis := view grid y.
	yaxis manualScale.
	yaxis scale zoomOut.
	view invalidate</body>

<body package="xCAD" selector="menuZoomOut1">menuZoomOut1
	| xaxis xscale halfRange yaxis yscale |
	xaxis := view grid x.
	xaxis manualScale.
	xscale := xaxis scale.
	halfRange := xscale sourceMax - xscale sourceMin / 3.
	xscale autoMin: xscale sourceMin - halfRange max: xscale sourceMax + halfRange.
	yaxis := view grid y.
	yaxis manualScale.
	yscale := yaxis scale.
	halfRange := yscale sourceMax - yscale sourceMin / 3.
	yscale autoMin: yscale sourceMin - halfRange max: yscale sourceMax + halfRange.
	view invalidate</body>
</methods>


<methods>
<class-id>UI.BG_ChartScale</class-id> <category>CAD</category>

<body package="xCAD" selector="applyTo:">applyTo: aNumber 
	"Answer translated value in destination coodinates"

	| rate answer |
	self sourceLength = 0 ifTrue: [^destMin].
	rate := (self filter: aNumber)
				- sourceMin / self sourceLength.
	answer := (increase
				ifTrue: [rate]
				ifFalse: [1 - rate])
				* self destLength + destMin.
	answer := answer rounded.
	answer := answer min: 32767.
	answer := answer max: -32768.
	^answer</body>

<body package="xCAD" selector="autoMin:max:">autoMin: min max: max 
	"Sets sources automatically from arguments"

	| amin amax factors |
	(min isNil or: [max isNil])
		ifFalse: 
			[amin := min min: max.
			amax := min max: max.
			factors := self getScaleMin: amin max: amax.
			self sourceMin: (factors at: 1)
				max: (factors at: 2).
			self step: (factors at: 3)]</body>

<body package="xCAD" selector="autoWith:">autoWith: xs 
	| min max |
	min := self minOfCollection: xs.
	max := self maxOfCollection: xs.
	self autoMin: min max: max</body>

<body package="xCAD" selector="beEqualScaleTo:">beEqualScaleTo: aScale 
	self rate &lt; aScale rate
		ifTrue: 
			[self sourceMin: self sourceMin max: self sourceMin + (aScale rate * self destLength).
			self step: aScale step]
		ifFalse: 
			[aScale sourceMin: aScale sourceMin max: aScale sourceMin + (self rate * aScale destLength).
			aScale step: self step]</body>

<body package="xCAD" selector="getScaleMin:max:">getScaleMin: min max: max 
	"Find the best plot min, max and step for the axis given the data 
	min and max."

	| rawMin rawMax factor steps bestMin bestMax delta |
	(max - min) abs &gt; 0
		ifTrue: 
			[rawMin := min min: max.
			rawMax := min max: max]
		ifFalse: 
			["min = max"
			delta := max isZero
						ifTrue: [1.0d-6]
						ifFalse: [1.0d-6 * max abs].
			rawMin := max - delta.
			rawMax := max + delta].
	step := rawMax - rawMin / 5.
	factor := 1.0d.
	[1 &lt;= step and: [step &lt; 10]]
		whileFalse: [step &lt; 1
				ifTrue: 
					[factor := factor / 10.
					step := step * 10]
				ifFalse: 
					[factor := factor * 10.
					step := step / 10]].
	steps := #(1.0d 1.1d 1.2d 1.25d 1.5d 1.75d 2.0d 2.5d 3.0d 4.0d 5.0d 6.0d 7.5d 8.0d 10.0d).
	step := (steps detect: [:double | step &lt;= (1.001d * double)])
				* factor.
	bestMin := rawMin // step * step.
	bestMax := (rawMax negated // step) negated * step.
	^Array
		with: bestMin
		with: bestMax
		with: step</body>

<body package="xCAD" selector="maxOfCollection:">maxOfCollection: aCollection 
	| res |
	res := aCollection inject: nil
				into: [:i :j | i == nil ifTrue: [j] ifFalse: [i max: j]].
	^res isNil ifTrue: [100] ifFalse: [res]</body>

<body package="xCAD" selector="minOfCollection:">minOfCollection: aCollection 
	| res |
	res := aCollection inject: nil
				into: [:i :j | i == nil ifTrue: [j] ifFalse: [i min: j]].
	^res isNil ifTrue: [0] ifFalse: [res]</body>

<body package="xCAD" selector="rate">rate
	^self sourceLength / self destLength</body>

<body package="xCAD" selector="zoomOut">zoomOut
	| halfRange |
	halfRange := (sourceMax - sourceMin) / 3.
	self autoMin: sourceMin - halfRange max: sourceMax + halfRange</body>
</methods>


<methods>
<class-id>StCAD.CADDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: object 
	| newDialog |
	newDialog := super new.
	newDialog subject value: object.
	^newDialog openInterface</body>

<body package="xCAD" selector="openOn:withSpec:">openOn: object withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog subject value: object.
	^newDialog openInterface: aSymbol</body>
</methods>


<methods>
<class-id>StCAD.CADDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="adaptorFor:">adaptorFor: aspect 
	^(AspectAdaptor subjectChannel: self subject)
		forAspect: aspect</body>

<body package="xCAD" selector="bufferedAdaptorFor:">bufferedAdaptorFor: aspect 
	| adaptor |
	adaptor := (AspectAdaptor subjectChannel: self subject)
				forAspect: aspect.
	^BufferedValueHolder subject: adaptor triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="bufferedAdaptorForIndex:">bufferedAdaptorForIndex: i 
	| adaptor |
	adaptor := (IndexedAdaptor subjectChannel: self subject)
				forIndex: i.
	^BufferedValueHolder subject: adaptor triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="closeAccept">closeAccept
	bufferTrigger value: true.
	super closeAccept</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	adButton := StCAD.StDoc.AdButton new.
	escapeIsCancel := false.
	bufferTrigger := false asValue</body>

<body package="xCAD" selector="reset">reset
	bufferTrigger value: false</body>
</methods>

<methods>
<class-id>StCAD.CADDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="bufferTrigger">bufferTrigger
	^bufferTrigger</body>

<body package="xCAD" selector="subject">subject
	^self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.CADDialog</class-id> <category>validation</category>

<body package="xCAD" selector="validateDouble:">validateDouble: aController 
	| array |
	array := #(-1.0d100 #&lt; #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateDoubleGreaterThanZero:">validateDoubleGreaterThanZero: aController 
	| array |
	array := #(0.0d #&lt; #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateDoubleWithArguments:">validateDoubleWithArguments: array 
	| lowerLimit lowerOp aController upperOp upperLimit entry |
	lowerLimit := array at: 1.
	lowerOp := array at: 2.
	aController := array at: 3.
	upperOp := array at: 4.
	upperLimit := array at: 5.
	(aController hasEditValue
		and: 
			[entry := aController editValue.
			entry isKindOf: Number])
		ifTrue: 
			[entry := entry asPrettyDouble.
			aController selectEntireText; deselect; replaceSelectionWith: entry printString; select]
		ifFalse: 
			[aController selectEntireText.
			Dialog warn: 'Enter a number like -5 or -5.5 or -55.555d-55.'.
			^false].
	(lowerLimit perform: lowerOp with: entry)
		&amp; (entry perform: upperOp with: upperLimit)
		ifFalse: 
			[aController selectEntireText.
			Dialog warn: ('Enter a number such that &lt;n&gt;&lt;1p&gt; &lt;2s&gt; number &lt;4s&gt; &lt;5p&gt; ' expandMacrosWithArguments: array).
			^false].
	^true</body>

<body package="xCAD" selector="validateDoubleZeroAndGreater:">validateDoubleZeroAndGreater: aController 
	| array |
	array := #(0.0d #&lt;= #double #&lt; 1.0d100) copy.
	array at: 3 put: aController.
	^self validateDoubleWithArguments: array</body>

<body package="xCAD" selector="validateIntegerWithArguments:">validateIntegerWithArguments: array 
	| lowerLimit lowerOp aController upperOp upperLimit entry |
	lowerLimit := array at: 1.
	lowerOp := array at: 2.
	aController := array at: 3.
	upperOp := array at: 4.
	upperLimit := array at: 5.
	(aController hasEditValue
		and: 
			[entry := aController editValue.
			entry isInteger])
		ifFalse: 
			[Dialog warn: 'Enter an integer.'.
			^false].
	(lowerLimit perform: lowerOp with: entry)
		&amp; (entry perform: upperOp with: upperLimit)
		ifFalse: 
			[Dialog warn: 'Enter an integer such that ' , lowerLimit printString , ' ' , lowerOp , ' integer ' , upperOp , ' ' , upperLimit printString , '.'.
			^false].
	^true</body>
</methods>

<methods>
<class-id>StCAD.CADDialog</class-id> <category>ad</category>

<body package="xCAD" selector="adButton">adButton
	^adButton</body>

<body package="xCAD" selector="changeAdxxxBy32">changeAdxxxBy32
	adButton changeAdxxxBy32</body>
</methods>

<methods>
<class-id>StCAD.CADDialog</class-id> <category>binding</category>

<body package="xCAD" selector="labelFor:">labelFor: aKey 
	"Return an instance of a non-abstract subclass of CharacterArray, 
	that will be used as a label for a widget. Check the label registry 
	if no implementation has been provided."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application labelFor: aKey)]
				ifFalse: [ex pass]]</body>

<body package="xCAD" selector="visualFor:">visualFor: aKey 
	"Return an instance of any non-abstract subclass of 
	VisualComponent (in practice usually either ComposedText or 
	Image) for use as a label for a widget."

	^[self perform: aKey]
		on: self application messageNotUnderstoodSignal
		do: 
			[:ex | 
			| sel |
			sel := ex parameter selector.
			sel == aKey
				ifTrue: [ex return: (self application visualFor: aKey)]
				ifFalse: [ex pass]]</body>
</methods>

<methods>
<class-id>StCAD.CADDialog</class-id> <category>private</category>

<body package="xCAD" selector="openExplainFile:label:">openExplainFile: aFilename label: labelString 
	| filepath newLabelString |
	filepath := (Filename fromComponents: #('resource' 'explain'))
				construct: aFilename.
	newLabelString := labelString , '                ' , StCAD.StDoc.AdData adTitle title.
	[self openReadOnlyFile: filepath label: newLabelString]
		on: OsInaccessibleError
		do: 
			[:ex | 
			| dirString |
			dirString := (Filename fromComponents: #('resource' 'explain')) asString.
			Dialog warn: ('All Explain files (*.sdoc) should be in the subsubdirectory ''&lt; 1s &gt;''. &lt;n&gt;When unzipping freecad*.zip or cadsm*.zip and patch*.zip make sure that subdirectory information are preserved. &lt;n&gt;Otherwise, create subsubdirectory ''&lt; 1s &gt;'' and move all *.sdoc into it.' expandMacrosWith: dirString)]</body>

<body package="xCAD" selector="openReadOnlyFile:label:">openReadOnlyFile: aFilename label: labelString 
	StCAD.StDoc.EditorDialog new
		filename: aFilename
		readOnly: true
		label: labelString</body>
</methods>


<methods>
<class-id>StCAD.CADGravityDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: 'Gravity' 
			#min: #(#Point 404 298 ) 
			#max: #(#Point 404 298 ) 
			#bounds: #(#Rectangle 354 282 758 580 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 61 232 132 257 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 169 232 240 257 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 278 232 349 257 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#LabelSpec 
					#layout: #(#Point 40 50 ) 
					#label: 'gX' ) 
				#(#InputFieldSpec 
					#layout: #(#Rectangle 106 45 286 80 ) 
					#model: #gX 
					#callbacksSpec: 
					#(#UIEventCallbackSubSpec 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#LabelSpec 
					#layout: #(#Point 326 50 ) 
					#label: 'm/s*s' ) 
				#(#LabelSpec 
					#layout: #(#Point 40 109 ) 
					#label: 'gY' ) 
				#(#InputFieldSpec 
					#layout: #(#Rectangle 106 104 286 139 ) 
					#model: #gY 
					#callbacksSpec: 
					#(#UIEventCallbackSubSpec 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#LabelSpec 
					#layout: #(#Point 326 109 ) 
					#label: 'm/s*s' ) 
				#(#LabelSpec 
					#layout: #(#Point 40 169 ) 
					#label: 'gZ' ) 
				#(#InputFieldSpec 
					#layout: #(#Rectangle 106 164 286 199 ) 
					#model: #gZ 
					#callbacksSpec: 
					#(#UIEventCallbackSubSpec 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#LabelSpec 
					#layout: #(#Point 326 169 ) 
					#label: 'm/s*s' ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADGravityDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADGravityDialog example1."

	| dummy dialogResponse |
	Transcript cr; show: 'CADGravityDialog class example1.'.
	dummy := Array
				with: 0.0d
				with: -9.81d
				with: 0.0d.
	Transcript cr; show: dummy printString.
	dialogResponse := CADGravityDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr; show: dummy printString</body>
</methods>


<methods>
<class-id>StCAD.CADGravityDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	gXYZ := nil asValue.
	gX := self bufferedAdaptorForIndex: 1.
	gY := self bufferedAdaptorForIndex: 2.
	gZ := self bufferedAdaptorForIndex: 3</body>

<body package="xCAD" selector="subject">subject
	^gXYZ</body>
</methods>

<methods>
<class-id>StCAD.CADGravityDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="gX">gX
	^gX</body>

<body package="xCAD" selector="gY">gY
	^gY</body>

<body package="xCAD" selector="gZ">gZ
	^gZ</body>
</methods>


<methods>
<class-id>StCAD.CADSimulationDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Simulation                    freeCAD' 
			#min: #(#{Core.Point} 486 480 ) 
			#max: #(#{Core.Point} 486 480 ) 
			#bounds: #(#{Graphics.Rectangle} 512 258 998 738 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 104 436 175 461 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 212 436 283 461 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 321 436 392 461 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 60 ) 
					#label: 'Start' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 54 378 89 ) 
					#model: #tstart 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 404 60 ) 
					#label: 's' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 104 ) 
					#label: 'End' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 99 378 134 ) 
					#model: #tend 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 404 104 ) 
					#label: 's' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 193 ) 
					#label: 'Output' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 187 378 222 ) 
					#model: #hout 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 46 18 ) 
					#label: 'Time' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 46 149 ) 
					#label: 'Time Step' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 46 330 ) 
					#label: 'Error Tolerance' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 238 ) 
					#label: 'Minimum' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 232 378 267 ) 
					#model: #hmin 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 283 ) 
					#label: 'Maximum' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 277 378 312 ) 
					#model: #hmax 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 404 193 ) 
					#label: 's' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 404 238 ) 
					#label: 's' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 404 283 ) 
					#label: 's' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 198 369 378 404 ) 
					#model: #intRelTol 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 89 375 ) 
					#label: 'Global' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 198 18 ) 
					#isOpaque: true 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #yellow ) ) 
					#label: 'freeCAD: 3D CAD with Motion Simulation' ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADSimulationDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADSimulationDialog example1."

	| dummy dialogResponse |
	Transcript cr; show: 'CADSimulationDialog class example1.'.
	dummy := MbDSystemSolver2 new.
	dummy tstart: 0.0d.
	dummy tend: 1.0d.
	dummy hout: 0.1d.
	dummy hmin: 1.0d-9.
	dummy hmax: 1.0d.
	dummy errorTol: 1.0d-6.
	Transcript cr.
	Transcript show: '   tstart := ' , dummy tstart printString.
	Transcript show: '   tend := ' , dummy tend printString.
	Transcript show: '   hout := ' , dummy hout printString.
	Transcript show: '   hmin := ' , dummy hmin printString.
	Transcript show: '   hmax := ' , dummy hmax printString.
	Transcript show: '   errorTol := ' , dummy errorTol printString.
	dialogResponse := CADSimulationDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr.
	Transcript show: '   tstart := ' , dummy tstart printString.
	Transcript show: '   tend := ' , dummy tend printString.
	Transcript show: '   hout := ' , dummy hout printString.
	Transcript show: '   hmin := ' , dummy hmin printString.
	Transcript show: '   hmax := ' , dummy hmax printString.
	Transcript show: '   errorTol := ' , dummy errorTol printString</body>

<body package="xCAD" selector="example2">example2
	"CADSimulationDialog example2."

	| dummy dialogResponse |
	Transcript cr; show: 'CADSimulationDialog class example1.'.
	dummy := GEOSimulationData new.
	dummy tstart: 0.0d.
	dummy tend: 1.0d.
	dummy hout: 0.1d.
	dummy hmin: 1.0d-9.
	dummy hmax: 1.0d.
	dummy errorTol: 1.0d-6.
	Transcript cr.
	Transcript show: '   tstart := ' , dummy tstart printString.
	Transcript show: '   tend := ' , dummy tend printString.
	Transcript show: '   hout := ' , dummy hout printString.
	Transcript show: '   hmin := ' , dummy hmin printString.
	Transcript show: '   hmax := ' , dummy hmax printString.
	Transcript show: '   errorTol := ' , dummy errorTol printString.
	dialogResponse := CADSimulationDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr.
	Transcript show: '   tstart := ' , dummy tstart printString.
	Transcript show: '   tend := ' , dummy tend printString.
	Transcript show: '   hout := ' , dummy hout printString.
	Transcript show: '   hmin := ' , dummy hmin printString.
	Transcript show: '   hmax := ' , dummy hmax printString.
	Transcript show: '   errorTol := ' , dummy errorTol printString</body>
</methods>


<methods>
<class-id>StCAD.CADSimulationDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	systemSolver := nil asValue.
	tstart := self bufferedAdaptorFor: #tstart.
	tend := self bufferedAdaptorFor: #tend.
	hout := self bufferedAdaptorFor: #hout.
	hmin := self bufferedAdaptorFor: #hmin.
	hmax := self bufferedAdaptorFor: #hmax.
	intRelTol := self bufferedAdaptorFor: #errorTol</body>
</methods>

<methods>
<class-id>StCAD.CADSimulationDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="hmax">hmax
	^hmax</body>

<body package="xCAD" selector="hmin">hmin
	^hmin</body>

<body package="xCAD" selector="hout">hout
	^hout</body>

<body package="xCAD" selector="intRelTol">intRelTol
	^intRelTol</body>

<body package="xCAD" selector="subject">subject
	^systemSolver</body>

<body package="xCAD" selector="tend">tend
	^tend</body>

<body package="xCAD" selector="tstart">tstart
	^tstart</body>
</methods>


<methods>
<class-id>StCAD.CADRotateMarkerDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Rotate Marker' 
			#min: #(#{Core.Point} 427 260 ) 
			#max: #(#{Core.Point} 427 260 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 939 644 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 68 44 ) 
					#model: #axis 
					#tabable: false 
					#label: 'x' 
					#select: #x ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 199 44 ) 
					#model: #axis 
					#tabable: false 
					#label: 'y' 
					#select: #y ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 329 44 ) 
					#model: #axis 
					#tabable: false 
					#label: 'z' 
					#select: #z ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 40 104 ) 
					#label: 'Angle' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 113 99 293 134 ) 
					#model: #theta 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 315 104 ) 
					#label: 'degrees' ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 69 166 140 191 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 177 166 248 191 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 286 166 357 191 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -50 1 0 1 -18 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADRotateMarkerDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADRotateMarkerDialog example1."

	| dummy dialogResponse |
	Transcript cr; show: 'CADRotateMarkerDialog class example1.'.
	dummy := Array with: 3 with: 90.0d.
	Transcript cr; show: dummy printString.
	dialogResponse := CADRotateMarkerDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr; show: dummy printString</body>
</methods>


<methods>
<class-id>StCAD.CADRotateMarkerDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	| plugAdap |
	super initialize.
	array := nil asValue.
	theta := self bufferedAdaptorForIndex: 2.
	plugAdap := PluggableAdaptor on: array.
	plugAdap
		getBlock: 
			[:model | 
			| iaxis |
			iaxis := model value at: 1.
			iaxis == 1
				ifTrue: [#x]
				ifFalse: [iaxis == 2
						ifTrue: [#y]
						ifFalse: [iaxis == 3
								ifTrue: [#z]
								ifFalse: [self error]]]]
		putBlock: 
			[:model :value | 
			| iaxis |
			iaxis := value == #x
						ifTrue: [1]
						ifFalse: [value == #y
								ifTrue: [2]
								ifFalse: [value == #z
										ifTrue: [3]
										ifFalse: [self error]]].
			model value at: 1 put: iaxis]
		updateBlock: [:model :aspect :parameter | false].
	axis := BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>
</methods>

<methods>
<class-id>StCAD.CADRotateMarkerDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="axis">axis
	^axis</body>

<body package="xCAD" selector="subject">subject
	^array</body>

<body package="xCAD" selector="theta">theta
	^theta</body>
</methods>


<methods>
<class-id>StCAD.CADGearDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Gear Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 604 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 63 27 ) 
					#label: 'Radius of gear I' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 122 141 147 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 122 249 147 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 122 358 147 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 184 24 365 55 ) 
					#model: #radiusI 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 63 71 ) 
					#name: #Label1 
					#label: 'Radius of gear J' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 184 68 365 99 ) 
					#name: #InputField1 
					#model: #radiusJ 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADGearDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aGearJoint := nil asValue.
	radiusI := self bufferedAdaptorFor: #radiusI.
	radiusJ := self bufferedAdaptorFor: #radiusJ</body>
</methods>

<methods>
<class-id>StCAD.CADGearDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="radiusI">radiusI
	^radiusI</body>

<body package="xCAD" selector="radiusJ">radiusJ
	^radiusJ</body>

<body package="xCAD" selector="subject">subject
	^aGearJoint</body>
</methods>


<methods>
<class-id>StCAD.CADExtrudedFeatureDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Extruded Feature' 
			#min: #(#{Core.Point} 318 240 ) 
			#max: #(#{Core.Point} 318 240 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 830 624 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 30 40 ) 
					#label: 'zStart' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 39 107 ) 
					#label: 'zEnd' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 109 35 289 70 ) 
					#model: #zStart 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 109 102 289 137 ) 
					#model: #zEnd 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 17 163 88 188 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 125 163 196 188 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 234 163 305 188 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.9 0.5 0.5 ) 
					#isOpaque: true 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #yellow ) ) 
					#label: 'freeCAD' ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADExtrudedFeatureDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADExtrudedFeatureDialog example1."

	| dummy dialogResponse |
	Transcript cr; show: 'CADExtrudedFeatureDialog class example1.'.
	dummy := GEOExtrudedFeature new.
	dummy zStart: 1.1111d.
	dummy zEnd: 5.5555555555d.
	Transcript cr; show: dummy printString.
	dialogResponse := CADExtrudedFeatureDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr; show: dummy printString</body>
</methods>


<methods>
<class-id>StCAD.CADExtrudedFeatureDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	feature := nil asValue.
	zStart := self bufferedAdaptorFor: #zStart.
	zEnd := self bufferedAdaptorFor: #zEnd</body>
</methods>

<methods>
<class-id>StCAD.CADExtrudedFeatureDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="subject">subject
	^feature</body>

<body package="xCAD" selector="zEnd">zEnd
	^zEnd</body>

<body package="xCAD" selector="zStart">zStart
	^zStart</body>
</methods>


<methods>
<class-id>StCAD.CADScrewDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Screw Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 61 27 ) 
					#label: 'screw pitch' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 186 24 367 55 ) 
					#model: #pitch 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADScrewDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	screw := nil asValue.
	pitch := self bufferedAdaptorFor: #pitch</body>
</methods>

<methods>
<class-id>StCAD.CADScrewDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="pitch">pitch
	^pitch</body>

<body package="xCAD" selector="subject">subject
	^screw</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerVelocityDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Marker Velocity Dialog' 
			#min: #(#{Core.Point} 627 308 ) 
			#max: #(#{Core.Point} 627 308 ) 
			#bounds: #(#{Graphics.Rectangle} 397 384 1024 692 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 171 206 242 231 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 279 206 350 231 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 388 206 459 231 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 32 64 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 60 241 92 ) 
					#model: #vOfOx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 31 95 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 91 241 123 ) 
					#model: #vOfOy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 32 126 ) 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 122 241 154 ) 
					#model: #vOfOz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 88 23 ) 
					#label: 'Absolute Velocity' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 60 543 92 ) 
					#model: #omeOfOx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 91 543 123 ) 
					#model: #omeOfOy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 122 543 154 ) 
					#model: #omeOfOz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 361 23 ) 
					#label: 'Absolute Angular Velocity' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 64 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 326 95 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 126 ) 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 95 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 126 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 311 38 ) 
					#label: 'World' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 38 ) 
					#label: 'World' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 64 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 64 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 126 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 95 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 68 166 ) 
					#label: 'These velocities are converted to the corresponding part velocities.' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -53 1 0 1.0 -21 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADMarkerVelocityDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: geoMarker 
	geoMarker part notNil
		ifTrue: [super openOn: geoMarker]
		ifFalse: [Dialog warn: 'Only markers on parts can have velocities.']</body>

<body package="xCAD" selector="openOn:withSpec:">openOn: geoMarker withSpec: aSymbol 
	geoMarker part notNil
		ifTrue: [super openOn: geoMarker withSpec: aSymbol]
		ifFalse: [Dialog warn: 'Only markers on parts can have velocities.']</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerVelocityDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	geoItem := nil asValue.
	vOfOx := self adaptorvOfOat: 1.
	vOfOy := self adaptorvOfOat: 2.
	vOfOz := self adaptorvOfOat: 3.
	omeOfOx := self adaptoromeOfOat: 1.
	omeOfOy := self adaptoromeOfOat: 2.
	omeOfOz := self adaptoromeOfOat: 3</body>
</methods>

<methods>
<class-id>StCAD.CADMarkerVelocityDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptoromeOfOat:">adaptoromeOfOat: i 
	| plugAdap geoMarker geoPartRefFrame omeOPO |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			geoMarker := model value.
			geoPartRefFrame := geoMarker part refFrame.
			omeOPO := geoPartRefFrame omeOfO.
			omeOPO isNil ifTrue: [omeOPO := (StMFullColumn zero: 3)].
			(omeOPO at: i) radiansToDegrees]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="adaptorvOfOat:">adaptorvOfOat: i 
	| plugAdap vOfO geoMarker geoMarkerRefFrame geoPartRefFrame vOPO omeOPO rPfO |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			geoMarker := model value.
			geoMarkerRefFrame := geoMarker refFrame.
			geoPartRefFrame := geoMarker part refFrame.
			vOPO := geoPartRefFrame vOfO.
			omeOPO := geoPartRefFrame omeOfO.
			vOPO isNil ifTrue: [vOPO := (StMFullColumn zero: 3)].
			omeOPO isNil ifTrue: [omeOPO := (StMFullColumn zero: 3)].
			rPfO := geoMarkerRefFrame rOfO - geoPartRefFrame rOfO.
			vOfO := vOPO + (omeOPO cross: rPfO).
			vOfO at: i]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="omeOfOx">omeOfOx
	^omeOfOx</body>

<body package="xCAD" selector="omeOfOy">omeOfOy
	^omeOfOy</body>

<body package="xCAD" selector="omeOfOz">omeOfOz
	^omeOfOz</body>

<body package="xCAD" selector="subject">subject
	^geoItem</body>

<body package="xCAD" selector="vOfOx">vOfOx
	^vOfOx</body>

<body package="xCAD" selector="vOfOy">vOfOy
	^vOfOy</body>

<body package="xCAD" selector="vOfOz">vOfOz
	^vOfOz</body>
</methods>

<methods>
<class-id>StCAD.CADMarkerVelocityDialog</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value ifTrue: [(self requestForWindowClose and: [self hasInputValid])
			ifTrue: 
				[self updateDomainObjects.
				close value: true.
				builder window checkForEvents]
			ifFalse: [accept value: false]]</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| vOfO omeOfO geoMarker geoMarkerRefFrame geoPartRefFrame rfPO vOPO |
	vOfO := StMFullColumn new: 3.
	vOfO at: 1 put: vOfOx value.
	vOfO at: 2 put: vOfOy value.
	vOfO at: 3 put: vOfOz value.
	omeOfO := StMFullColumn new: 3.
	omeOfO at: 1 put: omeOfOx value degreesToRadians.
	omeOfO at: 2 put: omeOfOy value degreesToRadians.
	omeOfO at: 3 put: omeOfOz value degreesToRadians.
	geoMarker := geoItem value.
	geoMarkerRefFrame := geoMarker refFrame.
	geoPartRefFrame := geoMarker part refFrame.
	rfPO := geoPartRefFrame rOfO - geoMarkerRefFrame rOfO.
	vOPO := vOfO + (omeOfO cross: rfPO).
	geoPartRefFrame vOfO: vOPO.
	geoPartRefFrame omeOfO: omeOfO</body>
</methods>


<methods>
<class-id>StCAD.UserFunctionDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Title' 
			#min: #(#{Core.Point} 493 323 ) 
			#max: #(#{Core.Point} 493 323 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 1005 707 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.03 0 0.166667 0 0.97 0 0.666666 ) 
					#name: #eqnTextID 
					#model: #eqnText 
					#style: #system 
					#tabRequiresControl: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.25 0 0.787582 0.5 0.5 ) 
					#name: #ActionButton1 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.501984 0 0.787582 0.5 0.5 ) 
					#name: #ActionButton2 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.75 0 0.787582 0.5 0.5 ) 
					#name: #ActionButton3 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.0833333 0.5 0.5 ) 
					#name: #userInputLabelID 
					#label: 'User Input Function' ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -41 1 0 1.0 -9 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.UserFunctionDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'All' 
							#nameKey: #menuExplainAllID 
							#value: #menuExplainAll ) ) #(1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Function' 
				#nameKey: #menuFunctionID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Variable' 
				#nameKey: #menuVariableID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Example' 
				#nameKey: #menuExampleID ) ) #(4 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.UserFunctionDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	| plugAdap |
	super initialize.
	cadItem := nil asValue.
	plugAdap := PluggableAdaptor on: cadItem.
	plugAdap
		getBlock: self getBlock
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	eqnText := BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>
</methods>

<methods>
<class-id>StCAD.UserFunctionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="eqnText">eqnText
	^eqnText</body>

<body package="xCAD" selector="eqnTextValue">eqnTextValue
	| textEditorWrapper textEditorController |
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	textEditorController accept.
	^eqnText value</body>

<body package="xCAD" selector="examples">examples
	^self menuExampleTime</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	(menu atNameKey: #menuFunctionID)
		submenu: [self menuFunction].
	(menu atNameKey: #menuVariableID)
		submenu: [self menuVariable].
	(menu atNameKey: #menuExampleID)
		submenu: [self menuExample].
	^menu</body>

<body package="xCAD" selector="menuExample">menuExample
	| mb examples textEditorWrapper textEditorController |
	mb := MenuBuilder new.
	mb 
		add: 'Explain' -&gt; 
					[| labelString |
					labelString := 'Explain Time Examples'.
					self 
						openExplainFile: 'StCADArrayedFunctionDialogMenuExampleExplainTime.sdoc'
						label: labelString].
	examples := self examples asArray.
	textEditorWrapper := self builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	examples do: 
			[:item | 
			| block |
			block := 
					[textEditorController
						deselect;
						replaceSelectionWith: item value;
						select].
			mb add: item key -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="menuExample1">menuExample1
	| examples mb textEditorWrapper textEditorController |
	examples := self examples asArray.
	mb := MenuBuilder new.
	textEditorWrapper := self builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	examples do: 
			[:item | 
			| block |
			block := 
					[textEditorController
						deselect;
						replaceSelectionWith: item value;
						select].
			mb add: item key -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="menuExample:">menuExample: symbol 
	| examples mb textEditorWrapper textEditorController |
	examples := self perform: symbol.
	mb := MenuBuilder new.
	textEditorWrapper := self builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	examples
		do: 
			[:item | 
			| block |
			block := [textEditorController deselect; replaceSelectionWith: item value; select].
			mb add: item key -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="menuExampleTime">menuExampleTime
	| examples |
	examples := OrderedCollection new.
	examples add: #linear -&gt; 'C + VEL*time'.
	examples add: #quadratic -&gt; 'C + VEL*time + ACC*time^2'.
	examples add: #harmonic -&gt; 'C + AMP*sin(VEL*time - PHASE)'.
	examples add: #exponential -&gt; 'C*exp(time/TIMEC)'.
	examples add: #'smooth step' 
				-&gt; 'L1 + (L2 - L1)*((1/2) + (1/pi)*arctan(SLOPE*(time - T0)))'.
	examples add: #'smooth square impulse ' 
				-&gt; '(H/pi)*(arctan(SLOPE*(time - T1)) - arctan(SLOPE*(time - T2)))'.
	examples add: #'smooth ramp top impulse ' 
				-&gt; '((1/pi)*(arctan(1000*(time - T1)) - arctan(1000*(time - T2))))*(((H2 - H1)/(T2 - T1))*(time - T1) + H1)'.
	^examples</body>

<body package="xCAD" selector="menuExplainAll">menuExplainAll
	| labelString |
	labelString := 'Explain User Function Dialog'.
	self openExplainFile: 'StCADUserFunctionDialogMenuExplainAll.sdoc' label: labelString</body>

<body package="xCAD" selector="menuFunction">menuFunction
	| functions sc mb textEditorWrapper textEditorController |
	functions := self functionParser functions asArray.
	sc := SequenceableCollectionSorter on: functions using: [:item1 :item2 | item1 functionTemplate &lt;= item2 functionTemplate].
	sc sort.
	mb := MenuBuilder new.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	functions
		do: 
			[:item | 
			| functionTemplate block |
			functionTemplate := item functionTemplate.
			block := [textEditorController deselect; replaceSelectionWith: functionTemplate; select].
			mb add: functionTemplate -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="menuFunction:">menuFunction: symbol 
	| functions mb textEditorWrapper textEditorController |
	functions := self functionParser perform: symbol.
	mb := MenuBuilder new.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	functions
		do: 
			[:item | 
			| functionTemplate block |
			functionTemplate := item functionTemplate.
			block := [textEditorController deselect; replaceSelectionWith: functionTemplate; select].
			mb add: functionTemplate -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="menuVariable">menuVariable
	| variables sc mb textEditorWrapper textEditorController |
	variables := self functionParser variables asArray.
	sc := SequenceableCollectionSorter on: variables using: [:item1 :item2 | item1 name &lt;= item2 name].
	sc sort.
	mb := MenuBuilder new.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	variables
		do: 
			[:item | 
			| name block |
			name := item name.
			block := [textEditorController deselect; replaceSelectionWith: name; select].
			mb add: name -&gt; block].
	^mb menu</body>

<body package="xCAD" selector="subject">subject
	^cadItem</body>

<body package="xCAD" selector="units">units
	^units</body>

<body package="xCAD" selector="units:">units: argUnits 
	units := argUnits</body>
</methods>

<methods>
<class-id>StCAD.UserFunctionDialog</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value ifTrue: [(self requestForWindowClose and: [self hasInputValid])
			ifTrue: 
				[self updateDomainObjects.
				close value: true.
				builder window checkForEvents]
			ifFalse: [accept value: false]]</body>

<body package="xCAD" selector="doesNotUnderstand:">doesNotUnderstand: aMessage 
	^cadItem value perform: aMessage selector withArguments: aMessage arguments</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^self parserResult notNil</body>

<body package="xCAD" selector="parserResult">parserResult
	| parser textEditorWrapper textEditorController compilationError stack |
	parser := self functionParser.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	compilationError := textEditorController class compilationErrorSignal.
	^
	[stack := parser
				parseUserFunction: self userFunction
				notifying: textEditorController
				ifFail: 
					[textEditorWrapper takeKeyboardFocus.
					compilationError raiseSignal].
	stack last]
		on: compilationError do: [:ex | ex return: nil]</body>

<body package="xCAD" selector="parserResult1">parserResult1
	| parser textEditorWrapper textEditorController compilationError stack |
	parser := self functionParser.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	compilationError := textEditorController class compilationErrorSignal.
	^
	[stack := parser
				parse: eqnText value
				as: #expression
				notifying: textEditorController
				ifFail: 
					[textEditorWrapper takeKeyboardFocus.
					compilationError raiseSignal].
	stack last]
		on: compilationError do: [:ex | ex return: nil]</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	bufferTrigger value: true</body>
</methods>

<methods>
<class-id>StCAD.UserFunctionDialog</class-id> <category>interface opening</category>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	aBuilder window label: self dialogTitle.
	(aBuilder componentAt: #userInputLabelID)
		labelString: self userInputLabel</body>
</methods>


<methods>
<class-id>StCAD.CADXYZDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Shift xyz' 
			#min: #(#{Core.Point} 404 298 ) 
			#max: #(#{Core.Point} 404 298 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 916 682 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 61 232 132 257 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 169 232 240 257 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 278 232 349 257 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 59 50 ) 
					#label: 'x' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 106 45 286 80 ) 
					#model: #x 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 326 50 ) 
					#label: 'm' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 59 109 ) 
					#label: 'y' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 106 104 286 139 ) 
					#model: #y 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 326 109 ) 
					#label: 'm' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 59 169 ) 
					#label: 'z' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 106 164 286 199 ) 
					#model: #z 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 326 169 ) 
					#label: 'm' ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADXYZDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADXYZDialog example1."

	| dummy dialogResponse |
	Transcript cr; show: 'CADXYZDialog class example1.'.
	dummy := Array
				with: 0.0d
				with: -9.81d
				with: 0.0d.
	Transcript cr; show: dummy printString.
	dialogResponse := CADXYZDialog openOn: dummy.
	Transcript cr; show: dialogResponse printString.
	Transcript cr; show: dummy printString</body>
</methods>


<methods>
<class-id>StCAD.CADXYZDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	xyz := nil asValue.
	x := self bufferedAdaptorForIndex: 1.
	y := self bufferedAdaptorForIndex: 2.
	z := self bufferedAdaptorForIndex: 3</body>

<body package="xCAD" selector="subject">subject
	^xyz</body>
</methods>

<methods>
<class-id>StCAD.CADXYZDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="x">x
	^x</body>

<body package="xCAD" selector="y">y
	^y</body>

<body package="xCAD" selector="z">z
	^z</body>
</methods>


<methods>
<class-id>StCAD.CADDistanceIJDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aJoint := nil asValue.
	distanceIJ := self bufferedAdaptorFor: #distanceIJ</body>
</methods>

<methods>
<class-id>StCAD.CADDistanceIJDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="distanceIJ">distanceIJ
	^distanceIJ</body>

<body package="xCAD" selector="subject">subject
	^aJoint</body>
</methods>


<methods>
<class-id>StCAD.CADCylSphDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Cylindrical Spherical Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 19 27 ) 
					#label: 'radial distance of J from axis Iz' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 208 24 389 55 ) 
					#model: #distanceIJ 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADRevCylDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Revolute Cylindrical Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 29 27 ) 
					#label: 'xy plane distance from I to J' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 208 24 389 55 ) 
					#model: #distanceIJ 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADPartVelocityDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Part Velocity Dialog' 
			#min: #(#{Core.Point} 627 308 ) 
			#max: #(#{Core.Point} 627 308 ) 
			#bounds: #(#{Graphics.Rectangle} 397 384 1024 692 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 171 206 242 231 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 279 206 350 231 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 388 206 459 231 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 32 64 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 60 241 92 ) 
					#model: #vOfOx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 31 95 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 91 241 123 ) 
					#model: #vOfOy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 32 126 ) 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 60 122 241 154 ) 
					#model: #vOfOz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 88 23 ) 
					#label: 'Absolute Velocity' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 60 543 92 ) 
					#model: #omeOfOx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 91 543 123 ) 
					#model: #omeOfOy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 362 122 543 154 ) 
					#model: #omeOfOz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 361 23 ) 
					#label: 'Absolute Angular Velocity' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 64 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 326 95 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 126 ) 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 95 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 126 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 311 38 ) 
					#label: 'World' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 38 ) 
					#label: 'World' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 554 64 ) 
					#label: 'deg/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 64 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 126 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 254 95 ) 
					#label: 'm/s' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 68 166 ) 
					#flags: 16 
					#label: 'These velocities are converted to the corresponding part velocities.' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.TranslationZDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Translational Motion Function'</body>

<body package="xCAD" selector="getBlock">getBlock
	^
	[:cadModel | 
	| zIJ |
	zIJ := cadModel value zIJ.
	self units: zIJ units.
	zIJ funcText]</body>

<body package="xCAD" selector="userInputLabel">userInputLabel
	^'Enter translation in meters as function of time in seconds'</body>
</methods>

<methods>
<class-id>StCAD.TranslationZDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	cadItem value zIJ: self userFunction</body>

<body package="xCAD" selector="userFunction">userFunction
	^StCAD.StMath.BasicUserFunction
		with: self eqnTextValue
		myUnit: units length
		units: units</body>
</methods>


<methods>
<class-id>StCAD.CADOffsetDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Offset to InPlane Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 53 27 ) 
					#label: 'offset from Ixy plane' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 186 24 367 55 ) 
					#model: #offset 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADOffsetDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aInPlaneJoint := nil asValue.
	offset := self bufferedAdaptorFor: #offset</body>
</methods>

<methods>
<class-id>StCAD.CADOffsetDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="offset">offset
	^offset</body>

<body package="xCAD" selector="subject">subject
	^aInPlaneJoint</body>
</methods>


<methods>
<class-id>StCAD.CADColorDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Color Dialog' 
			#min: #(#{Core.Point} 309 212 ) 
			#max: #(#{Core.Point} 309 212 ) 
			#bounds: #(#{Graphics.Rectangle} 518 404 827 616 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 0 0 71 25 ) 
							#model: #accept 
							#label: 'OK' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 108 0 179 25 ) 
							#model: #reset 
							#label: 'Reset' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 217 0 288 25 ) 
							#model: #cancel 
							#label: 'Cancel' 
							#style: #default 
							#defaultable: true ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 11 145 299 170 ) 
						#name: #Composite1 ) ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} -120 0.5 0 0 120 0.5 130 0 ) 
					#name: #aJunColorID 
					#flags: 0 
					#majorKey: #{Jun.JunColorChoiceHSB} 
					#minorKey: #windowSpec 
					#clientKey: #aJunColor ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADColorDialog example1."

	"DANGER: ColorWhite white returns a shared variable. So changing it can mess the whole color system."

	| dummy dialogResponse |
	self toTranscriptShow: 'CADColorDialog class example1.'.
	dummy := ColorValue white copy.
	self toTranscriptShow: dummy.
	dialogResponse := CADColorDialog openOn: dummy.
	self toTranscriptShow: dialogResponse.
	self toTranscriptShow: dummy</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: object 
	| newDialog |
	newDialog := super new.
	newDialog subject value: object.
	newDialog aJunColor color: object.
	^newDialog openInterface</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainColorID 
				#value: #menuExplainColor ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADColorDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="aJunColor">aJunColor
	^aJunColor</body>

<body package="xCAD" selector="aJunColor:">aJunColor: anObject
	aJunColor := anObject</body>

<body package="xCAD" selector="subject">subject
	^color</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aJunColor := JunColorChoiceHSB new.
	color := nil asValue</body>

<body package="xCAD" selector="reset">reset
	| cadColor |
	cadColor := color value.
	aJunColor color: cadColor</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value 
		ifTrue: 
			[(self requestForWindowClose and: [self hasInputValid]) 
				ifTrue: 
					[self updateDomainObjects.
					close value: true.
					builder window checkForEvents]
				ifFalse: [accept value: false]]</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| cadColor selectedColor |
	cadColor := color value.
	selectedColor := aJunColor color.
	cadColor 
		setRed: selectedColor scaledRed
		setGreen: selectedColor scaledGreen
		setBlue: selectedColor scaledBlue</body>
</methods>

<methods>
<class-id>StCAD.CADColorDialog</class-id> <category>menu items</category>

<body package="xCAD" selector="menuExplainColor">menuExplainColor
	| labelString |
	labelString := 'Explain Color Dialog'.
	self openExplainFile: 'StCADColorDialogMenuExplain.sdoc' label: labelString</body>
</methods>


<methods>
<class-id>StCAD.CADRackPinDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Rack Pinion Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 42 27 ) 
					#label: 'pinion pitch radius' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 197 24 378 55 ) 
					#model: #pitchRadius 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADRackPinDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	rackPin := nil asValue.
	pitchRadius := self bufferedAdaptorFor: #pitchRadius</body>
</methods>

<methods>
<class-id>StCAD.CADRackPinDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="pitchRadius">pitchRadius
	^pitchRadius</body>

<body package="xCAD" selector="subject">subject
	^rackPin</body>
</methods>


<methods>
<class-id>StCAD.CADLightingDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: aLighting 
	| newDialog |
	newDialog := super new.
	newDialog subject value: aLighting.
	newDialog isOn value: aLighting isOn.
	newDialog aJunColorChoiceHSB color: aLighting color.
	^newDialog openInterface</body>
</methods>


<methods>
<class-id>StCAD.CADLightingDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aLighting := nil asValue.
	isOn := nil asValue.
	aJunColorChoiceHSB := JunColorChoiceHSB new</body>

<body package="xCAD" selector="reset">reset
	| aLightingColor |
	super reset.
	isOn value: aLighting value isOn.
	aLightingColor := aLighting value color.
	aJunColorChoiceHSB color: aLightingColor</body>

<body package="xCAD" selector="subject">subject
	^aLighting</body>
</methods>

<methods>
<class-id>StCAD.CADLightingDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="aJunColorChoiceHSB">aJunColorChoiceHSB
	^aJunColorChoiceHSB</body>

<body package="xCAD" selector="isOn">isOn
	^isOn</body>
</methods>

<methods>
<class-id>StCAD.CADLightingDialog</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value 
		ifTrue: 
			[(self requestForWindowClose and: [self hasInputValid]) 
				ifTrue: 
					[self updateDomainObjects.
					close value: true.
					builder window checkForEvents]
				ifFalse: [accept value: false]]</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| selectedColor |
	aLighting value isOn: isOn value.
	selectedColor := aJunColorChoiceHSB color.
	aLighting value color: selectedColor</body>
</methods>

<methods>
<class-id>StCAD.CADLightingDialog</class-id> <category>menu items</category>

<body package="xCAD" selector="menuExplainLighting">menuExplainLighting
	| labelString |
	labelString := 'Explain Lighting Dialog'.
	self openExplainFile: 'StCADLightingDialogMenuExplain.sdoc'
		label: labelString</body>
</methods>


<methods>
<class-id>StCAD.CADZoomInTool</class-id> <category>control</category>

<body package="xCAD" selector="button1Down:">button1Down: aPoint 
	| rDrectPx projectionFrame rPcenterP rOcenterO paneRect ratio pixelPerMetre |
	rDrectPx := self rectangleFromUser.
	projectionFrame := interface projectionFrame.
	rPcenterP := projectionFrame xyPlaneIntersectLine: (interface projectorAt: rDrectPx center).
	rOcenterO := projectionFrame rOpOfromrfpf: rPcenterP.
	paneRect := interface paneBoundsInDrawingCoordinates.
	ratio := paneRect extent / rDrectPx extent.
	ratio := ratio x min: ratio y.
	ratio &gt; 100
		ifTrue: [Dialog warn: 'Zoom magnification is greater than 100. \Choose a larger zoom area.' withCRs]
		ifFalse: 
			[pixelPerMetre := interface pixelPerMetre * (ratio * 0.9d).
			projectionFrame rFfF: rOcenterO pixelPerMetre: pixelPerMetre.
			interface centerPaneAtDrawingPoint: 0 @ 0.
			interface noSelections.
			interface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADZoomInTool</class-id> <category>accessing</category>

<body package="xCAD" selector="rectangleFromUser">rectangleFromUser
	| originPoint gridPoint rect pane rDoriginPx |
	originPoint := InputState default mousePoint.
	gridPoint := 1 @ 1.
	self cursor showWhile: [rect := Screen default
					resizeRectangle: (Rectangle origin: originPoint extent: gridPoint)
					minimumExtent: gridPoint
					resizeIncrement: gridPoint
					boundedBy: nil
					whileButton: 0
					isDown: true].
	pane := interface display displayPane.
	rDoriginPx := pane globalPointToLocal: (rect origin translatedBy: pane topComponent globalOrigin negated).
	^rDoriginPx extent: rect extent</body>
</methods>


<methods>
<class-id>StCAD.Sebert.Parser</class-id> <category>scanning</category>

<body package="xCAD" selector="dash">dash
	token == #- 
		ifTrue: 
			[self scanToken.
			^true].
	^false</body>

<body package="xCAD" selector="dat">dat =
	(
		@ nodes
		| unknownToken
	)+</body>

<body package="xCAD" selector="findOrCreateNode">findOrCreateNode
	| geoMarker rFfF name data guideFrame |
	rFfF := StMFullColumn new: 3.
	rFfF at: 3 put: stack removeLast.
	rFfF at: 2 put: stack removeLast.
	rFfF at: 1 put: stack removeLast.
	name := stack removeLast printString asSymbol.
	geoMarker := geoRootItem markers detect: [:marker | marker name = name]
				ifNone: nil.
	geoMarker isNil 
		ifTrue: 
			[geoMarker := GEOMarker new.
			geoMarker name: name.
			geoMarker refFrame refFrame: geoRootItem refFrame.
			guideFrame := GEOCartesianFrame2 
						refFrame: geoRootItem refFrame
						rFfF: (StMFullColumn zero: 3)
						aAFf: (StMFullMatrix identity: 3).
			geoMarker guideFrame: guideFrame.
			geoMarker container: geoRootItem.
			geoRootItem markers add: geoMarker.
			geoRootItem interface createGOfor: geoMarker].
	geoMarker refFrame rFfF: rFfF.
	data := GEOPosVelAccData new.
	data rOfO: rFfF.
	geoMarker inputData: data</body>

<body package="xCAD" selector="findOrCreateNode1">findOrCreateNode1
	| geoMarker rFfF name data |
	rFfF := StMFullColumn new: 3.
	rFfF at: 3 put: stack removeLast.
	rFfF at: 2 put: stack removeLast.
	rFfF at: 1 put: stack removeLast.
	name := stack removeLast printString asSymbol.
	(geoRootItem markers contains: [:marker | marker name = name]) 
		ifFalse: 
			[geoMarker := GEOMarker new.
			geoMarker name: name.
			geoMarker refFrame rFfF: rFfF.
			geoMarker refFrame refFrame: geoRootItem refFrame.
			geoMarker guideFrame: geoRootItem refFrame.
			geoMarker container: geoRootItem.
			geoRootItem markers add: geoMarker.
			geoRootItem interface createUpdateSelectGOfor: geoMarker].
	geoMarker refFrame rFfF: rFfF.
	data := GEOPosVelAccData new.
	data rOfO: rFfF.
	geoMarker inputData: data</body>

<body package="xCAD" selector="fkt">fkt =
	(
		kn
		| unknownToken
	)+</body>

<body package="xCAD" selector="kn">kn
	| readStream number |
	tokenType == #word ifTrue: [('KN' match: token)
			ifTrue: 
				[self scanToken.
				(self peekForType: #number)
					ifTrue: [(self peekForType: #word value: 'U')
							ifTrue: [(self peekForType: #binary value: #-)
									ifTrue: [(self peekForType: #word)
											ifTrue: [self readSeries
													ifTrue: 
														[self updateGEO.
														^true]
													ifFalse: [^self expected: 'series data']]
											ifFalse: [^self expected: 'direction']]
									ifFalse: [^self expected: #-]]
							ifFalse: [^self expected: '''U''']]
					ifFalse: [^self expected: 'number']]
			ifFalse: [('KN*' match: token)
					ifTrue: 
						[readStream := token readStream.
						readStream position: 2.
						number := Number readSmalltalkSyntaxFrom: readStream.
						stack addLast: number.
						self scanToken.
						(self peekForType: #word value: 'U')
							ifTrue: [(self peekForType: #binary value: #-)
									ifTrue: [(self peekForType: #word)
											ifTrue: [self readSeries
													ifTrue: 
														[self updateGEO.
														^true]
													ifFalse: [^self expected: 'series data']]
											ifFalse: [^self expected: 'direction']]
									ifFalse: [^self expected: #-]]
							ifFalse: [^self expected: '''U''']]
					ifFalse: [('KN*U' match: token)
							ifTrue: 
								[self halt.
								readStream := token readStream.
								readStream position: 2.
								number := Number readSmalltalkSyntaxFrom: readStream.
								stack addLast: number.
								self scanToken.
								(self peekForType: #binary value: #-)
									ifTrue: [(self peekForType: #word)
											ifTrue: [self readSeries
													ifTrue: 
														[self updateGEO.
														^true]
													ifFalse: [^self expected: 'series data']]
											ifFalse: [^self expected: 'direction']]
									ifFalse: [^self expected: #-]]]]].
	^false</body>

<body package="xCAD" selector="node">node =
	number signedNumber signedNumber signedNumber [self findOrCreateNode].</body>

<body package="xCAD" selector="nodes">nodes =
	word=#C dash dash dash 
	word=#KNOTEN $/ word=#KOORDINATEN
	number [stack removeLast].
	node+</body>

<body package="xCAD" selector="readSeries">readSeries =
	signedNumber +</body>

<body package="xCAD" selector="unknownToken">unknownToken
	self scanToken.
	^source atEnd not</body>

<body package="xCAD" selector="updateGEO">updateGEO
	| array index name nsize timeSeries geoMarker dataSeries data inputrOfO inpurrOfOi |
	array := stack removeLast.
	index := stack removeLast first asInteger - $X asInteger + 1.
	name := stack removeLast asString asSymbol.
	array size even ifFalse: [^self expected: 'Time series is not paired.'].
	nsize := array size / 2.
	timeSeries := geoRootItem timeSeries.
	(timeSeries notNil and: 
			[timeSeries size = nsize and: 
					[(timeSeries at: 1) = (array at: 1) 
						and: [(timeSeries at: nsize) = (array at: 2 * nsize - 1)]]]) 
		ifFalse: 
			[timeSeries := Array new: nsize.
			dataSeries := Array new: nsize.
			1 to: nsize
				do: 
					[:i | 
					timeSeries at: i put: (array at: 2 * i - 1).
					dataSeries at: i put: GEOPosVelAccData new].
			geoRootItem timeSeries: timeSeries.
			geoRootItem dataSeries: dataSeries].
	geoMarker := geoRootItem markerList detect: [:marker | marker name = name]
				ifNone: nil.
	geoMarker notNil 
		ifTrue: 
			[inputrOfO := geoMarker inputData rOfO.
			dataSeries := geoMarker dataSeries.
			(dataSeries notNil and: [dataSeries size = nsize]) 
				ifFalse: 
					[dataSeries := Array new: nsize.
					1 to: nsize
						do: 
							[:i | 
							data := GEOPosVelAccData new.
							data rOfO: inputrOfO copy.
							dataSeries at: i put: data].
					geoMarker dataSeries: dataSeries].
			inpurrOfOi := inputrOfO at: index.
			1 to: nsize
				do: 
					[:i | 
					| delta |
					delta := array at: 2 * i.
					(dataSeries at: i) rOfO at: index put: inpurrOfOi + delta]]</body>

<body package="xCAD" selector="xDigit">xDigit
	"form a number"

	tokenType := #number.
	hereChar == nil ifFalse: [source skip: -1].
	token := Number importFrom: source.
	hereChar := source next</body>
</methods>

<methods>
<class-id>StCAD.Sebert.Parser</class-id> <category>accessing</category>

<body package="xCAD" selector="geoRootItem:">geoRootItem: geoItem 
	geoRootItem := geoItem</body>
</methods>


<methods>
<class-id>StCAD.CADCartesianFrameDialog2 class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: geoItem 
	^self openOn: geoItem withSpec: #windowSpec</body>

<body package="xCAD" selector="openOn:withSpec:">openOn: geoItem withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog geoItem value: geoItem.
	newDialog refFrame value: geoItem refFrame.
	newDialog guideFrame value: geoItem guideFrame.
	^newDialog openInterface: aSymbol</body>
</methods>


<methods>
<class-id>StCAD.CADCartesianFrameDialog2</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	geoItem := nil asValue.
	refFrame := nil asValue.
	guideFrame := nil asValue.
	rGfGx := self adaptorrGfGat: 1.
	rGfGy := self adaptorrGfGat: 2.
	rGfGz := self adaptorrGfGat: 3</body>
</methods>

<methods>
<class-id>StCAD.CADCartesianFrameDialog2</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptorrGfGat:">adaptorrGfGat: i 
	| plugAdap rGfG |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			rGfG := guideFrame value rfpffromrOpO: refFrame value rOfO.
			rGfG at: i]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="geoItem">geoItem
	^geoItem</body>

<body package="xCAD" selector="guideFrame">guideFrame
	^guideFrame</body>

<body package="xCAD" selector="refFrame">refFrame
	^refFrame</body>

<body package="xCAD" selector="rGfGx">rGfGx
	^rGfGx</body>

<body package="xCAD" selector="rGfGy">rGfGy
	^rGfGy</body>

<body package="xCAD" selector="rGfGz">rGfGz
	^rGfGz</body>

<body package="xCAD" selector="subject">subject
	^geoItem</body>
</methods>

<methods>
<class-id>StCAD.CADCartesianFrameDialog2</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value ifTrue: [(self requestForWindowClose and: [self hasInputValid])
			ifTrue: 
				[self updateDomainObjects.
				close value: true.
				builder window checkForEvents]
			ifFalse: [accept value: false]]</body>
</methods>

<methods>
<class-id>StCAD.CADCartesianFrameDialog2</class-id> <category>interface opening</category>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	aBuilder window label: self dialogTitle</body>
</methods>


<methods>
<class-id>StCAD.CADFrameDirectionDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'dialogTitle' 
			#min: #(#{Core.Point} 640 256 ) 
			#max: #(#{Core.Point} 640 256 ) 
			#bounds: #(#{Graphics.Rectangle} 390 404 1030 660 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 12 50 ) 
					#name: #Label1 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 11 85 ) 
					#name: #Label2 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 12 116 ) 
					#name: #Label3 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 40 47 221 79 ) 
					#name: #rGfGxID 
					#model: #rGfGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 40 78 221 110 ) 
					#name: #rGfGyID 
					#model: #rGfGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 40 109 221 141 ) 
					#name: #rGfGzID 
					#model: #rGfGz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 108 9 ) 
					#name: #Label4 
					#label: 'Origin' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 236 47 417 79 ) 
					#name: #rfzptGxID 
					#model: #rfzptGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 236 78 417 110 ) 
					#name: #rfzptGyID 
					#model: #rfzptGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 236 109 417 141 ) 
					#name: #rfzptGzID 
					#model: #rfzptGz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 272 9 ) 
					#name: #Label5 
					#label: 'Direction of z axis' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 432 47 613 79 ) 
					#name: #rfxptGxID 
					#model: #rfxptGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 432 78 613 110 ) 
					#name: #rfxptGyID 
					#model: #rfxptGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 432 109 613 141 ) 
					#name: #rfxptGzID 
					#model: #rfxptGz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.296651 0 0.675889 0.5 0.5 ) 
					#name: #ActionButton1 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.500797 0 0.675889 0.5 0.5 ) 
					#name: #ActionButton2 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.706539 0 0.675889 0.5 0.5 ) 
					#name: #ActionButton3 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -51 1 0 1.0 -19 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 6 0 ) 
							#name: #Label7 
							#label: 'Direction of x axis or' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 17 ) 
							#name: #Label8 
							#label: 'any vector in x-z plane' 
							#style: #default ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 454 2 594 40 ) 
						#name: #Composite1 ) ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADFrameDirectionDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	rfzptGx := self adaptorrfzptGat: 1.
	rfzptGy := self adaptorrfzptGat: 2.
	rfzptGz := self adaptorrfzptGat: 3.
	rfxptGx := self adaptorrfxptGat: 1.
	rfxptGy := self adaptorrfxptGat: 2.
	rfxptGz := self adaptorrfxptGat: 3</body>
</methods>

<methods>
<class-id>StCAD.CADFrameDirectionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptorrfxptGat:">adaptorrfxptGat: i 
	| plugAdap rfx1O rfx1G |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			rfx1O := refFrame value aAOf column: 1.
			rfx1G := guideFrame value aAOf transpose timesFullColumn: rfx1O.
			rfx1G at: i]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="adaptorrfzptGat:">adaptorrfzptGat: i 
	| plugAdap rfz1O rfz1G |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			rfz1O := refFrame value aAOf column: 3.
			rfz1G := guideFrame value aAOf transpose timesFullColumn: rfz1O.
			rfz1G at: i]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Cartesian Frame Dialog'</body>

<body package="xCAD" selector="rfxptGx">rfxptGx
	^rfxptGx</body>

<body package="xCAD" selector="rfxptGy">rfxptGy
	^rfxptGy</body>

<body package="xCAD" selector="rfxptGz">rfxptGz
	^rfxptGz</body>

<body package="xCAD" selector="rfzptGx">rfzptGx
	^rfzptGx</body>

<body package="xCAD" selector="rfzptGy">rfzptGy
	^rfzptGy</body>

<body package="xCAD" selector="rfzptGz">rfzptGz
	^rfzptGz</body>
</methods>

<methods>
<class-id>StCAD.CADFrameDirectionDialog</class-id> <category>private</category>

<body package="xCAD" selector="hasInputValid">hasInputValid
	| rfzptG rfxptG rfzpt rfxpt |
	rfzptGx myDependents notNil
		ifTrue: 
			[rfzptG := StMFullColumn new: 3.
			rfxptG := StMFullColumn new: 3.
			rfzptG at: 1 put: rfzptGx value.
			rfzptG at: 2 put: rfzptGy value.
			rfzptG at: 3 put: rfzptGz value.
			rfxptG at: 1 put: rfxptGx value.
			rfxptG at: 2 put: rfxptGy value.
			rfxptG at: 3 put: rfxptGz value.
			rfzpt := rfzptG length.
			rfzpt &lt; 1.0d-6
				ifTrue: 
					[Dialog warn: 'Point on the z axis almost coincides with the origin.'.
					^false].
			rfxpt := rfxptG length.
			rfxpt &lt; 1.0d-6
				ifTrue: 
					[Dialog warn: 'Point on the x-z plane almost coincides with the origin.'.
					^false].
			((rfzptG cross: rfxptG) length / (rfzpt * rfxpt)) modifiedArcSin &lt; 0.1d
				ifTrue: 
					[Dialog warn: 'Vector on the x-z plane is almost parallel with z axis.'.
					^false]].
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| rGfG rfzptG rfxptG refFrameValue guideFrameValue |
	rGfG := StMFullColumn new: 3.
	rGfG at: 1 put: rGfGx value.
	rGfG at: 2 put: rGfGy value.
	rGfG at: 3 put: rGfGz value.
	rfzptG := StMFullColumn new: 3.
	rfxptG := StMFullColumn new: 3.
	rfzptG at: 1 put: rfzptGx value.
	rfzptG at: 2 put: rfzptGy value.
	rfzptG at: 3 put: rfzptGz value.
	rfxptG at: 1 put: rfxptGx value.
	rfxptG at: 2 put: rfxptGy value.
	rfxptG at: 3 put: rfxptGz value.
	refFrameValue := refFrame value.
	guideFrameValue := guideFrame value.
	refFrameValue storeMemento: refFrameValue positionMemento for: refFrameValue.
	refFrameValue
		refFrame: refFrameValue refFrame
		rFfF: (refFrameValue rFpFfromrOpO: (guideFrameValue rOpOfromrfpf: rGfG))
		zPoint: (refFrameValue rFpFfromrOpO: (guideFrameValue rOpOfromrfpf: rGfG + rfzptG))
		xPoint: (refFrameValue rFpFfromrOpO: (guideFrameValue rOpOfromrfpf: rGfG + rfxptG))</body>
</methods>


<methods>
<class-id>StCAD.CADPartViaMarkerDirectionDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:withSpec:">openOn: geoItem withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog geoItem value: geoItem.
	newDialog refFrame value: geoItem refFrame.
	^geoItem part notNil
		ifTrue: 
			[newDialog guideFrame value: geoItem part guideFrame.
			newDialog openInterface: aSymbol]
		ifFalse: [Dialog warn: 'Marker is not on a part.']</body>
</methods>


<methods>
<class-id>StCAD.CADPartViaMarkerDirectionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Part via Marker                 freeCAD'</body>
</methods>

<methods>
<class-id>StCAD.CADPartViaMarkerDirectionDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	"
	rOmO := rOPO + aAOP*rPmP. 
	aAOm := aAOP*aAPm. 
	
	aAOP := aAOm*aAPmT. 
	rOPO := rOmO - aAOP*rPmP. 
	"

	| rOmO rmzptO rmxptO markerRefFrame partRefFrame aAOm aAOP rOPO |
	rOmO := StMFullColumn new: 3.
	rOmO at: 1 put: rGfGx value.
	rOmO at: 2 put: rGfGy value.
	rOmO at: 3 put: rGfGz value.
	rmzptO := StMFullColumn new: 3.
	rmxptO := StMFullColumn new: 3.
	rmzptO at: 1 put: rfzptGx value.
	rmzptO at: 2 put: rfzptGy value.
	rmzptO at: 3 put: rfzptGz value.
	rmxptO at: 1 put: rfxptGx value.
	rmxptO at: 2 put: rfxptGy value.
	rmxptO at: 3 put: rfxptGz value.
	markerRefFrame := refFrame value.
	partRefFrame := markerRefFrame refFrame.
	partRefFrame storeMemento: partRefFrame positionMemento for: partRefFrame.
	aAOm := StMFullMatrix
				rotationMatrixFromOrigin: rOmO
				zPoint: rOmO + rmzptO
				xPoint: rOmO + rmxptO.
	aAOP := aAOm timesFullMatrix: markerRefFrame aAFf transpose.
	rOPO := rOmO - (aAOP timesFullColumn: markerRefFrame rFfF).
	partRefFrame
		refFrame: partRefFrame refFrame
		rFfF: rOPO
		aAFf: aAOP</body>
</methods>


<methods>
<class-id>StCAD.CADPartDirectionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Part in Assembly               freeCAD'</body>
</methods>


<methods>
<class-id>StCAD.CADFrameBryantAnglesDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Cartesian Frame Dialog' 
			#min: #(#{Core.Point} 640 256 ) 
			#max: #(#{Core.Point} 640 256 ) 
			#bounds: #(#{Graphics.Rectangle} 384 384 1024 640 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 118 9 ) 
					#name: #Label4 
					#label: 'Origin' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 22 51 ) 
					#name: #Label1 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 21 82 ) 
					#name: #Label2 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 22 113 ) 
					#name: #Label3 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 50 47 231 79 ) 
					#name: #rGfGxID 
					#model: #rGfGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 50 78 231 110 ) 
					#name: #rGfGyID 
					#model: #rGfGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 50 109 231 141 ) 
					#name: #rGfGzID 
					#model: #rGfGz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 415 9 ) 
					#name: #Label5 
					#label: 'Rotation Sequence' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 332 51 ) 
					#name: #Label7 
					#label: 'about x' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 332 82 ) 
					#name: #Label8 
					#label: 'about y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 332 113 ) 
					#name: #Label9 
					#label: 'about z' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 394 47 575 79 ) 
					#name: #the1fxID 
					#model: #the1fx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 394 78 575 110 ) 
					#name: #the2fyID 
					#model: #the2fy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 394 109 575 141 ) 
					#name: #the3fzID 
					#model: #the3fz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 589 51 ) 
					#name: #Label10 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 589 82 ) 
					#name: #Label11 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 589 113 ) 
					#name: #Label12 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.325 0 0.675781 0.5 0.5 ) 
					#name: #ActionButton1 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.675781 0.5 0.5 ) 
					#name: #ActionButton2 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.675 0 0.675781 0.5 0.5 ) 
					#name: #ActionButton3 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -50 1 0 1.0 -18 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADFrameBryantAnglesDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	the1fx := self adaptorBryantAnglesAt: 1.
	the2fy := self adaptorBryantAnglesAt: 2.
	the3fz := self adaptorBryantAnglesAt: 3</body>
</methods>

<methods>
<class-id>StCAD.CADFrameBryantAnglesDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptorBryantAnglesAt:">adaptorBryantAnglesAt: i 
	| plugAdap aAGf |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			aAGf := guideFrame value aAOf transpose timesFullMatrix: refFrame value aAOf.
			(aAGf bryantAngles at: i) radiansToDegrees]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="the1fx">the1fx
	^the1fx</body>

<body package="xCAD" selector="the2fy">the2fy
	^the2fy</body>

<body package="xCAD" selector="the3fz">the3fz
	^the3fz</body>
</methods>

<methods>
<class-id>StCAD.CADFrameBryantAnglesDialog</class-id> <category>private</category>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| rGfG refFrameValue guideFrameValue eulerAnglesxyz aAGf aAOf aAFf |
	rGfG := StMFullColumn new: 3.
	rGfG at: 1 put: rGfGx value.
	rGfG at: 2 put: rGfGy value.
	rGfG at: 3 put: rGfGz value.
	eulerAnglesxyz := GEOEulerAnglesxyz new.
	eulerAnglesxyz at: 1 put: the1fx value degreesToRadians.
	eulerAnglesxyz at: 2 put: the2fy value degreesToRadians.
	eulerAnglesxyz at: 3 put: the3fz value degreesToRadians.
	refFrameValue := refFrame value.
	guideFrameValue := guideFrame value.
	refFrameValue storeMemento: refFrameValue positionMemento for: refFrameValue.
	aAGf := eulerAnglesxyz aA.
	aAOf := guideFrameValue aAOf timesFullMatrix: aAGf.
	aAFf := refFrameValue aAOF transpose timesFullMatrix: aAOf.
	refFrameValue
		refFrame: refFrameValue refFrame
		rFfF: (refFrameValue rFpFfromrOpO: (guideFrameValue rOpOfromrfpf: rGfG))
		aAFf: aAFf</body>
</methods>


<methods>
<class-id>StCAD.CADRectangleDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Rectangle Graphic Dialog                             freeCAD' 
			#min: #(#{Core.Point} 627 293 ) 
			#max: #(#{Core.Point} 627 293 ) 
			#bounds: #(#{Graphics.Rectangle} 397 384 1024 677 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 182 188 253 213 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 290 188 361 213 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 399 188 470 213 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 55 51 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 83 47 264 79 ) 
					#name: #rGfGxID 
					#model: #rGfGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 54 82 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 83 78 264 110 ) 
					#name: #rGfGyID 
					#model: #rGfGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 151 10 ) 
					#label: 'Origin' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 262 131 443 163 ) 
					#name: #the3fzID 
					#model: #the3fz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 134 135 ) 
					#label: 'Rotation about Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 457 135 ) 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 346 51 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 374 47 555 79 ) 
					#name: #xLengthID 
					#model: #xLength 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 346 82 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 374 78 555 110 ) 
					#name: #yLengthID 
					#model: #yLength 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 442 10 ) 
					#label: 'Length' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 271 51 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 271 82 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 564 51 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 564 82 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -56 1 0 1.0 -24 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADRectangleDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	xLength := self bufferedAdaptorFor: #xLength.
	yLength := self bufferedAdaptorFor: #yLength</body>
</methods>

<methods>
<class-id>StCAD.CADRectangleDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Marker in its GuideFrame                           freeCAD'</body>

<body package="xCAD" selector="xLength">xLength
	^xLength</body>

<body package="xCAD" selector="yLength">yLength
	^yLength</body>
</methods>

<methods>
<class-id>StCAD.CADRectangleDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| geoRectangle |
	super updateDomainObjects.
	geoRectangle := geoItem value.
	geoRectangle xLength: xLength value.
	geoRectangle yLength: yLength value.
	geoRectangle changed</body>
</methods>


<methods>
<class-id>StCAD.CADPolylineDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Polyline Graphic Dialog                             freeCAD' 
			#min: #(#{Core.Point} 640 480 ) 
			#max: #(#{Core.Point} 640 480 ) 
			#bounds: #(#{Graphics.Rectangle} 353 243 993 723 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 182 386 253 411 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 290 386 361 411 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 399 386 470 411 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 59 51 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 87 47 268 79 ) 
					#name: #rGfGxID 
					#model: #rGfGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 58 82 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 87 78 268 110 ) 
					#name: #rGfGyID 
					#model: #rGfGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 155 10 ) 
					#label: 'Origin' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 345 47 526 79 ) 
					#name: #the3fzID 
					#model: #the3fz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 376 10 ) 
					#label: 'Rotation about Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 540 51 ) 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 275 51 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 275 82 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.DataSetSpec} 
					#layout: #(#{Graphics.Rectangle} 173 132 597 364 ) 
					#name: #pointsID 
					#flags: 13 
					#model: #points 
					#columns: #(
						#(#{UI.DataSetColumnSpec} 
							#model: #'selectedRow x' 
							#callbacksSpec: 
							#(#{UI.UIEventCallbackSubSpec} 
								#requestFocusInSelector: 
								#validateCellRange: 
								#requestFocusOutSelector: 
								#validateDouble: 
								#requestValueChangeSelector: 
								#validateDouble: ) 
							#label: 'x' 
							#labelFont: #default 
							#labelIsImage: false 
							#width: 203 
							#editorType: #InputField 
							#font: #default 
							#alignment: #right 
							#type: #number 
							#noScroll: false ) 
						#(#{UI.DataSetColumnSpec} 
							#model: #'selectedRow y' 
							#callbacksSpec: 
							#(#{UI.UIEventCallbackSubSpec} 
								#requestFocusInSelector: 
								#validateCellRange: 
								#requestFocusOutSelector: 
								#validateDouble: 
								#requestValueChangeSelector: 
								#validateDouble: ) 
							#label: 'y' 
							#labelFont: #default 
							#labelIsImage: false 
							#width: 203 
							#editorType: #InputField 
							#font: #default 
							#alignment: #right 
							#type: #number 
							#noScroll: false ) ) ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 43 180 ) 
					#label: 'Row' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 85 176 141 208 ) 
					#name: #rowIndexID 
					#model: #rowIndex 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#alignment: #right 
					#style: #default 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 44 133 141 159 ) 
					#model: #insertAfter 
					#label: 'Insert After' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 44 222 141 248 ) 
					#model: #deleteRow 
					#label: 'Delete' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 44 295 141 321 ) 
					#model: #importData 
					#label: 'Import Data' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 44 336 141 362 ) 
					#model: #exportData 
					#label: 'Export Data' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -50 1 0 1.0 -18 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="datasetMenu">datasetMenu
	"MenuEditor new openOnClass: self andSelector: #datasetMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Insert Row' 
				#value: #insertRow ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADPolylineDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	points := SelectionInList new.
	points selectionIndexHolder compute: [:v | self selectedRow value: points selection].
	selectedRow := nil asValue.
	rowIndex := points selectionIndexHolder</body>

<body package="xCAD" selector="postBuildWith1:">postBuildWith1: aBuilder 
	bufferTrigger onChangeSend: #bufferTriggerChanged to: self.
	rowIndex onChangeSend: #rowIndexChanged to: self.
	rowIndex value: 2</body>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	bufferTrigger onChangeSend: #bufferTriggerChanged to: self.
	self setPointList.
	rowIndex value: 2</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Marker in its GuideFrame                           freeCAD'</body>

<body package="xCAD" selector="points">points
	^points</body>

<body package="xCAD" selector="rowIndex">rowIndex
	^rowIndex</body>

<body package="xCAD" selector="selectedRow">selectedRow
	^selectedRow</body>

<body package="xCAD" selector="setPointList">setPointList
	| geoPolyline list |
	geoPolyline := geoItem value.
	list := geoPolyline listCopyOfPoints.
	points list: list</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineDialog</class-id> <category>validation</category>

<body package="xCAD" selector="validateCellRange1:">validateCellRange1: aController 
	"The first row should always be (0,0)."

	| cellxy datasetView |
	datasetView := (builder componentAt: #pointsID) widget.
	cellxy := datasetView editCell.
	^cellxy y ~= 1</body>

<body package="xCAD" selector="validateCellRange:">validateCellRange: aController 
	^true</body>

<body package="xCAD" selector="validateRange:">validateRange: aController 
	| array |
	array := Array new: 5.
	array at: 1 put: 1.
	array at: 2 put: #&lt;=.
	array at: 3 put: aController.
	array at: 4 put: #&lt;=.
	array at: 5 put: points list size.
	^self validateIntegerWithArguments: array</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineDialog</class-id> <category>action</category>

<body package="xCAD" selector="deleteRow">deleteRow
	[points list removeAtIndex: rowIndex value]
		on: Object subscriptOutOfBoundsSignal do: [:ex | Dialog warn: 'Select a valid row to delete.']</body>

<body package="xCAD" selector="exportData">exportData
	| titleString filterArray filenameString newName writeStream block list prompt originalDir newDir |
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Export polyline data.'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.txt' description: '*.txt  (text)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := nil.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString asFilename tail].
			newName := CommonFileSelectionDialog
						saveTitle: titleString
						filters: filterArray
						filename: filenameString
						promptOverwrite: true]
		ifFalse: 
			[prompt := 'Enter filename to write tabular data.  Use wildcards (*.txt) to get list of relevant data files.'.
			originalDir := Filename currentDirectory directory.
			newDir := geoItem value interface cadApp fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: '*.txt']
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: 
			[writeStream := newName asFilename writeStream.
			block := 
					[:row | 
					1 to: 2
						do: 
							[:i | 
							| aij aijString |
							aij := row at: i.
							aij == nil ifTrue: [aij := 0.0d].
							aijString := aij printString.
							aijString last == $d
								ifTrue: [aijString replaceAll: $d with: Character space]
								ifFalse: [aijString replaceAll: $d with: $e].
							writeStream nextPutAll: aijString.
							writeStream tab].
					writeStream cr].
			list := points list.
			list do: block.
			writeStream flush; close]</body>

<body package="xCAD" selector="importData">importData
	| titleString filterArray filenameString newName readStream list row prompt originalDir newDir |
	(('win32*' match: OSHandle currentPlatformID)
		or: ['unix*linux*' match: OSHandle currentPlatformID])
		ifTrue: 
			[titleString := 'Import polyline data.'.
			filterArray := OrderedCollection new.
			filterArray add: (CommonFileFilter filter: '*.txt' description: '*.txt  (Text)').
			filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
			filenameString := nil.
			filenameString := filenameString isNil
						ifTrue: ['']
						ifFalse: [filenameString].
			newName := CommonFileSelectionDialog
						openTitle: titleString
						filters: filterArray
						filename: filenameString
						mustExist: true]
		ifFalse: 
			[prompt := 'Enter filename to read a Polyline data.  Use wildcards (*.txt) to get list of files.'.
			originalDir := Filename currentDirectory directory.
			newDir := geoItem value interface cadApp fileName asFilename directory.
			newDir beCurrentDirectory.
			newName := [Dialog requestFileName: prompt default: '*.txt']
						ensure: [originalDir beCurrentDirectory]].
	(newName notNil and: [newName isEmpty not])
		ifTrue: [
			[readStream := newName asFilename readStream.
			list := List new.
			[readStream atEnd not]
				whileTrue: 
					[row := StMFullColumn new: 3.
					readStream skipSeparators.
					row at: 1 put: (Double importFrom: readStream).
					readStream skipSeparators.
					row at: 2 put: (Double importFrom: readStream).
					row at: 3 put: 0.0d.
					list add: row.
					readStream throughAll: (Array with: Character cr)].
			points list: list]
				valueNowOrOnUnwindDo: [readStream close]]</body>

<body package="xCAD" selector="insertAfter">insertAfter
	| list i newRow |
	list := points list.
	i := rowIndex value.
	newRow := i == list size
				ifTrue: [(list at: i)
						* 2.0d - (list at: i - 1)]
				ifFalse: [(list at: i)
						+ (list at: i + 1) / 2.0d].
	list add: newRow beforeIndex: i + 1.
	rowIndex value: i + 1</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineDialog</class-id> <category>private</category>

<body package="xCAD" selector="bufferTriggerChanged">bufferTriggerChanged
	bufferTrigger value
		ifFalse: 
			[self setPointList.
			rowIndex value: 2]</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	| list |
	list := points list.
	list do: [:point | point do: [:element | element isReal ifFalse: [^false]]].
	list first = list last
		ifFalse: 
			[Dialog warn: 'First and last vertex must be equal.'.
			^false].
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| geoPolyline list collection |
	super updateDomainObjects.
	geoPolyline := geoItem value.
	list := points list.
	collection := OrderedCollection new: list size.
	list do: [:point | collection addLast: point copy].
	geoPolyline rfpointsf: collection.
	geoPolyline changed.
	geoPolyline interface soleSelection: geoPolyline</body>
</methods>


<methods>
<class-id>StCAD.CADEllipseDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Ellipse Graphic Dialog                 freeCAD' 
			#min: #(#{Core.Point} 627 293 ) 
			#max: #(#{Core.Point} 627 293 ) 
			#bounds: #(#{Graphics.Rectangle} 397 384 1024 677 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 182 188 253 213 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 290 188 361 213 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 399 188 470 213 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 55 51 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 83 47 264 79 ) 
					#name: #rGfGxID 
					#model: #rGfGx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 54 82 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 83 78 264 110 ) 
					#name: #rGfGyID 
					#model: #rGfGy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 151 10 ) 
					#label: 'Origin' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 262 131 443 163 ) 
					#name: #the3fzID 
					#model: #the3fz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 134 135 ) 
					#label: 'Rotation about Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 457 135 ) 
					#label: 'deg' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 346 51 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 374 47 555 79 ) 
					#name: #xRadiusID 
					#model: #xRadius 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 346 82 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 374 78 555 110 ) 
					#name: #yRadiusID 
					#model: #yRadius 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 442 10 ) 
					#label: 'Radius' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 271 51 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 271 82 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 564 51 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 564 82 ) 
					#label: 'm' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -55 1 0 1.0 -23 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADEllipseDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	xRadius := self bufferedAdaptorFor: #xRadius.
	yRadius := self bufferedAdaptorFor: #yRadius</body>
</methods>

<methods>
<class-id>StCAD.CADEllipseDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Marker in its GuideFrame                           freeCAD'</body>

<body package="xCAD" selector="xRadius">xRadius
	^xRadius</body>

<body package="xCAD" selector="yRadius">yRadius
	^yRadius</body>
</methods>

<methods>
<class-id>StCAD.CADEllipseDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| geoEllipse |
	super updateDomainObjects.
	geoEllipse := geoItem value.
	geoEllipse xRadius: xRadius value yRadius: yRadius value</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerBryantAnglesDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="massMarkerWindowSpec">massMarkerWindowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #massMarkerWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Position Principal Mass Frame in Part                       freeCAD' 
			#min: #(#{Core.Point} 640 480 ) 
			#max: #(#{Core.Point} 640 480 ) 
			#bounds: #(#{Graphics.Rectangle} 390 308 1030 788 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 118 ) 
					#label: 'Jxx' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 149 ) 
					#label: 'Jyy' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 180 ) 
					#label: 'Jzz' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 368 76 ) 
					#label: 'Principal Moments of Inertia' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.Rectangle} 0 224 640 480 ) 
					#flags: 0 
					#minorKey: #windowSpec ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 29 ) 
					#label: 'Mass' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 11 149 ) 
					#label: 'Density' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 569 29 ) 
					#label: 'kg' 
					#style: #default ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 111 613 143 ) ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 142 613 174 ) ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 173 613 205 ) ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#label: '-3' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 263 142 311 174 ) ) ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 77 35 ) 
					#model: #inputType 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #uniformDensitySelected 
						#requestFocusInSelector: #hasSolidModel 
						#requestFocusOutSelector: #hasSolidModel 
						#requestValueChangeSelector: #hasSolidModel ) 
					#tabable: false 
					#label: 'Apply Uniform Density' 
					#select: #uniformDensity ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 77 66 ) 
					#model: #inputType 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #userSpecifySelected 
						#requestFocusInSelector: #hasSolidModel 
						#requestFocusOutSelector: #hasSolidModel 
						#requestValueChangeSelector: #hasSolidModel ) 
					#tabable: false 
					#label: 'User Specify' 
					#select: #userSpecify ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 73 145 254 177 ) 
					#name: #densityID 
					#model: #density 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #densityChanged 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 25 559 57 ) 
					#name: #massID 
					#model: #mass 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 114 559 146 ) 
					#name: #aJppxID 
					#model: #aJppx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 145 559 177 ) 
					#name: #aJppyID 
					#model: #aJppy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 176 559 208 ) 
					#name: #aJppzID 
					#model: #aJppz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerBryantAnglesDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="adaptorInputType">adaptorInputType
	| plugAdap geoMassMarker geoPart |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			geoMassMarker := model value.
			geoPart := geoMassMarker part.
			geoPart isCMtheCentriod
				ifTrue: 
					[self uniformDensitySelectedSwitches.
					#uniformDensity]
				ifFalse: 
					[self userSpecifySelectedSwitches.
					#userSpecify]]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="densityChanged">densityChanged
	| geoMassMarker geoPart den bryantAngles |
	geoMassMarker := geoItem value.
	geoPart := geoMassMarker part.
	den := density value.
	mass value: den * geoPart volume.
	aJppx value: den * (geoPart vJpp at: 1).
	aJppy value: den * (geoPart vJpp at: 2).
	aJppz value: den * (geoPart vJpp at: 3).
	rGfGx value: (geoPart rPcP at: 1).
	rGfGy value: (geoPart rPcP at: 2).
	rGfGz value: (geoPart rPcP at: 3).
	bryantAngles := geoPart aAPpv bryantAngles.
	the1fx value: (bryantAngles at: 1) radiansToDegrees.
	the2fy value: (bryantAngles at: 2) radiansToDegrees.
	the3fz value: (bryantAngles at: 3) radiansToDegrees</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	mass := self bufferedAdaptorFor: #mass.
	aJppx := self bufferedAdaptorFor: #aJppx.
	aJppy := self bufferedAdaptorFor: #aJppy.
	aJppz := self bufferedAdaptorFor: #aJppz.
	density := self bufferedAdaptorFor: #density.
	inputType := self adaptorInputType</body>

<body package="xCAD" selector="uniformDensitySelected">uniformDensitySelected
	inputType value: #uniformDensity.
	self densityChanged.
	self uniformDensitySelectedSwitches</body>

<body package="xCAD" selector="uniformDensitySelectedSwitches">uniformDensitySelectedSwitches
	(self builder componentAt: #densityID) enable.
	(self builder componentAt: #massID) disable.
	(self builder componentAt: #aJppxID) disable.
	(self builder componentAt: #aJppyID) disable.
	(self builder componentAt: #aJppzID) disable.
	(self builder componentAt: #rGfGxID) disable.
	(self builder componentAt: #rGfGyID) disable.
	(self builder componentAt: #rGfGzID) disable.
	(self builder componentAt: #the1fxID) disable.
	(self builder componentAt: #the2fyID) disable.
	(self builder componentAt: #the3fzID) disable</body>

<body package="xCAD" selector="userSpecifySelected">userSpecifySelected
	inputType value: #userSpecify.
	self userSpecifySelectedSwitches</body>

<body package="xCAD" selector="userSpecifySelectedSwitches">userSpecifySelectedSwitches
	(self builder componentAt: #densityID) disable.
	(self builder componentAt: #massID) enable.
	(self builder componentAt: #aJppxID) enable.
	(self builder componentAt: #aJppyID) enable.
	(self builder componentAt: #aJppzID) enable.
	(self builder componentAt: #rGfGxID) enable.
	(self builder componentAt: #rGfGyID) enable.
	(self builder componentAt: #rGfGzID) enable.
	(self builder componentAt: #the1fxID) enable.
	(self builder componentAt: #the2fyID) enable.
	(self builder componentAt: #the3fzID) enable</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerBryantAnglesDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="aJppx">aJppx
	^aJppx</body>

<body package="xCAD" selector="aJppy">aJppy
	^aJppy</body>

<body package="xCAD" selector="aJppz">aJppz
	^aJppz</body>

<body package="xCAD" selector="density">density
	^density</body>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Principal Mass Frame in Part                 freeCAD'</body>

<body package="xCAD" selector="inputType">inputType
	^inputType</body>

<body package="xCAD" selector="mass">mass
	^mass</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerBryantAnglesDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| geoMassMarker |
	super updateDomainObjects.
	geoMassMarker := geoItem value.
	geoMassMarker mass: mass value.
	geoMassMarker aJppx: aJppx value.
	geoMassMarker aJppy: aJppy value.
	geoMassMarker aJppz: aJppz value.
	geoMassMarker density: density value.
	geoMassMarker changed</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerBryantAnglesDialog</class-id> <category>testing</category>

<body package="xCAD" selector="hasSolidModel">hasSolidModel
	| aMassMarker answer |
	aMassMarker := geoItem value.
	answer := aMassMarker hasCentroid.
	answer 
		ifFalse: 
			[Dialog warn: #'The part does not have a solid' &lt;&lt; #'CADSM.UI' expandMacros].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.CADPartViaMarkerBryantAnglesDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:withSpec:">openOn: geoItem withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog geoItem value: geoItem.
	newDialog refFrame value: geoItem refFrame.
	^geoItem part notNil
		ifTrue: 
			[newDialog guideFrame value: geoItem part guideFrame.
			newDialog openInterface: aSymbol]
		ifFalse: [Dialog warn: 'Marker is not on a part.']</body>
</methods>


<methods>
<class-id>StCAD.CADPartViaMarkerBryantAnglesDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	"
	rOmO := rOPO + aAOP*rPmP. 
	aAOm := aAOP*aAPm. 
	
	aAOP := aAOm*aAPmT. 
	rOPO := rOmO - aAOP*rPmP. 
	"

	| rOmO eulerAnglesxyz markerRefFrame partRefFrame aAOm aAOP rOPO |
	rOmO := StMFullColumn new: 3.
	rOmO at: 1 put: rGfGx value.
	rOmO at: 2 put: rGfGy value.
	rOmO at: 3 put: rGfGz value.
	eulerAnglesxyz := GEOEulerAnglesxyz new.
	eulerAnglesxyz at: 1 put: the1fx value degreesToRadians.
	eulerAnglesxyz at: 2 put: the2fy value degreesToRadians.
	eulerAnglesxyz at: 3 put: the3fz value degreesToRadians.
	markerRefFrame := refFrame value.
	partRefFrame := markerRefFrame refFrame.
	partRefFrame storeMemento: partRefFrame positionMemento for: partRefFrame.
	aAOm := eulerAnglesxyz aA.
	aAOP := aAOm timesFullMatrix: markerRefFrame aAFf transpose.
	rOPO := rOmO - (aAOP timesFullColumn: markerRefFrame rFfF).
	partRefFrame
		refFrame: partRefFrame refFrame
		rFfF: rOPO
		aAFf: aAOP</body>
</methods>

<methods>
<class-id>StCAD.CADPartViaMarkerBryantAnglesDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Part via Marker                 freeCAD'</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerDirectionDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="massMarkerWindowSpec">massMarkerWindowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #massMarkerWindowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Position Principal Mass Frame in Part                 freeCAD' 
			#min: #(#{Core.Point} 640 480 ) 
			#max: #(#{Core.Point} 640 480 ) 
			#bounds: #(#{Graphics.Rectangle} 390 308 1030 788 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 118 ) 
					#name: #Label1 
					#label: 'Jxx' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 149 ) 
					#name: #Label2 
					#label: 'Jyy' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 341 180 ) 
					#name: #Label3 
					#label: 'Jzz' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 368 76 ) 
					#name: #Label4 
					#label: 'Principal Moments of Inertia' 
					#style: #default ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.Rectangle} 0 224 640 480 ) 
					#name: #Subcanvas1 
					#flags: 0 
					#minorKey: #windowSpec ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 327 29 ) 
					#name: #Label5 
					#label: 'Mass' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 11 149 ) 
					#name: #Label6 
					#label: 'Density' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 569 29 ) 
					#name: #Label7 
					#label: 'kg' 
					#style: #default ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#name: #Label16 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#name: #Label17 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 111 613 143 ) 
						#name: #Composite1 ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#name: #Label18 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#name: #Label19 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 142 613 174 ) 
						#name: #Composite2 ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#name: #Label20 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#name: #Label21 
							#label: '2' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 569 173 613 205 ) 
						#name: #Composite3 ) ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 0 7 ) 
							#name: #Label22 
							#label: 'kg m' 
							#style: #default ) 
						#(#{UI.LabelSpec} 
							#layout: #(#{Core.Point} 34 0 ) 
							#name: #Label23 
							#label: '-3' 
							#style: #pixelLarge ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 263 142 311 174 ) 
						#name: #Composite4 ) ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 77 35 ) 
					#name: #RadioButton1 
					#model: #inputType 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #uniformDensitySelected 
						#requestFocusInSelector: #hasSolidModel 
						#requestFocusOutSelector: #hasSolidModel 
						#requestValueChangeSelector: #hasSolidModel ) 
					#tabable: false 
					#label: 'Apply Uniform Density' 
					#select: #uniformDensity ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 77 66 ) 
					#name: #RadioButton2 
					#model: #inputType 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #userSpecifySelected 
						#requestFocusInSelector: #hasSolidModel 
						#requestFocusOutSelector: #hasSolidModel 
						#requestValueChangeSelector: #hasSolidModel ) 
					#tabable: false 
					#label: 'User Specify' 
					#select: #userSpecify ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 73 145 254 177 ) 
					#name: #densityID 
					#model: #density 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#valueChangeSelector: #densityChanged 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 25 559 57 ) 
					#name: #massID 
					#model: #mass 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 114 559 146 ) 
					#name: #aJppxID 
					#model: #aJppx 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 145 559 177 ) 
					#name: #aJppyID 
					#model: #aJppy 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 378 176 559 208 ) 
					#name: #aJppzID 
					#model: #aJppz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerDirectionDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="adaptorInputType">adaptorInputType
	| plugAdap geoMassMarker geoPart |
	plugAdap := PluggableAdaptor on: geoItem.
	plugAdap
		getBlock: 
			[:model | 
			geoMassMarker := model value.
			geoPart := geoMassMarker part.
			geoPart isCMtheCentriod
				ifTrue: 
					[self uniformDensitySelectedSwitches.
					#uniformDensity]
				ifFalse: 
					[self userSpecifySelectedSwitches.
					#userSpecify]]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="densityChanged">densityChanged
	| geoMassMarker geoPart den |
	geoMassMarker := geoItem value.
	geoPart := geoMassMarker part.
	den := density value.
	mass value: den * geoPart volume.
	aJppx value: den * (geoPart vJpp at: 1).
	aJppy value: den * (geoPart vJpp at: 2).
	aJppz value: den * (geoPart vJpp at: 3).
	rGfGx value: (geoPart rPcP at: 1).
	rGfGy value: (geoPart rPcP at: 2).
	rGfGz value: (geoPart rPcP at: 3).
	rfzptGx value: (geoPart aAPpv at: 1 and: 3).
	rfzptGy value: (geoPart aAPpv at: 2 and: 3).
	rfzptGz value: (geoPart aAPpv at: 3 and: 3).
	rfxptGx value: (geoPart aAPpv at: 1 and: 1).
	rfxptGy value: (geoPart aAPpv at: 2 and: 1).
	rfxptGz value: (geoPart aAPpv at: 3 and: 1)</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	mass := self bufferedAdaptorFor: #mass.
	aJppx := self bufferedAdaptorFor: #aJppx.
	aJppy := self bufferedAdaptorFor: #aJppy.
	aJppz := self bufferedAdaptorFor: #aJppz.
	density := self bufferedAdaptorFor: #density.
	inputType := self adaptorInputType</body>

<body package="xCAD" selector="uniformDensitySelected">uniformDensitySelected
	inputType value: #uniformDensity.
	self densityChanged.
	self uniformDensitySelectedSwitches</body>

<body package="xCAD" selector="uniformDensitySelectedSwitches">uniformDensitySelectedSwitches
	(self builder componentAt: #densityID) enable.
	(self builder componentAt: #massID) disable.
	(self builder componentAt: #aJppxID) disable.
	(self builder componentAt: #aJppyID) disable.
	(self builder componentAt: #aJppzID) disable.
	(self builder componentAt: #rGfGxID) disable.
	(self builder componentAt: #rGfGyID) disable.
	(self builder componentAt: #rGfGzID) disable.
	(self builder componentAt: #rfzptGxID) disable.
	(self builder componentAt: #rfzptGyID) disable.
	(self builder componentAt: #rfzptGzID) disable.
	(self builder componentAt: #rfxptGxID) disable.
	(self builder componentAt: #rfxptGyID) disable.
	(self builder componentAt: #rfxptGzID) disable</body>

<body package="xCAD" selector="userSpecifySelected">userSpecifySelected
	inputType value: #userSpecify.
	self userSpecifySelectedSwitches</body>

<body package="xCAD" selector="userSpecifySelectedSwitches">userSpecifySelectedSwitches
	(self builder componentAt: #densityID) disable.
	(self builder componentAt: #massID) enable.
	(self builder componentAt: #aJppxID) enable.
	(self builder componentAt: #aJppyID) enable.
	(self builder componentAt: #aJppzID) enable.
	(self builder componentAt: #rGfGxID) enable.
	(self builder componentAt: #rGfGyID) enable.
	(self builder componentAt: #rGfGzID) enable.
	(self builder componentAt: #rfzptGxID) enable.
	(self builder componentAt: #rfzptGyID) enable.
	(self builder componentAt: #rfzptGzID) enable.
	(self builder componentAt: #rfxptGxID) enable.
	(self builder componentAt: #rfxptGyID) enable.
	(self builder componentAt: #rfxptGzID) enable</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerDirectionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="aJppx">aJppx
	^aJppx</body>

<body package="xCAD" selector="aJppy">aJppy
	^aJppy</body>

<body package="xCAD" selector="aJppz">aJppz
	^aJppz</body>

<body package="xCAD" selector="density">density
	^density</body>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Principal Mass Frame in Part                 freeCAD'</body>

<body package="xCAD" selector="inputType">inputType
	^inputType</body>

<body package="xCAD" selector="mass">mass
	^mass</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerDirectionDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| geoMassMarker |
	super updateDomainObjects.
	geoMassMarker := geoItem value.
	geoMassMarker mass: mass value.
	geoMassMarker aJppx: aJppx value.
	geoMassMarker aJppy: aJppy value.
	geoMassMarker aJppz: aJppz value.
	geoMassMarker density: density value.
	geoMassMarker changed</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerDirectionDialog</class-id> <category>testing</category>

<body package="xCAD" selector="hasSolidModel">hasSolidModel
	| aMassMarker answer |
	aMassMarker := geoItem value.
	answer := aMassMarker hasCentroid.
	answer 
		ifFalse: 
			[Dialog warn: #'The part does not have a solid' &lt;&lt; #'CADSM.UI' expandMacros].
	^answer</body>
</methods>


<methods>
<class-id>StCAD.CADSelectionTool class</class-id> <category>GF/ST</category>

<body package="xCAD" selector="new">new
"Copyright (C) 1993-1995 Polymorphic Software, Inc.  All Rights Reserved"

    ^self icon: (GFTool stockIconFor: 'Select') cursor: self gfCursorClass normal name: 'Selection'</body>
</methods>


<methods>
<class-id>StCAD.CADSelectionTool</class-id> <category>all</category>

<body package="xCAD" selector="button1DoubleClickGO:">button1DoubleClickGO: aGO 
	(aGO isActive and: [(interface isSelected: aGO) not])
		ifTrue: [^self button1DoubleClickHandle: aGO].
	aGO button1DoubleClick</body>

<body package="xCAD" selector="button1DoubleClickHandle:">button1DoubleClickHandle: aHandle 
	interface handleInvoked: aHandle.
	aHandle button1DoubleClickInvoke: interface.
	interface noHandleInvoked</body>

<body package="xCAD" selector="button1DownBackground">button1DownBackground
	interface selections: Array new.
	interface repairDamage</body>

<body package="xCAD" selector="button1DownGO:">button1DownGO: aGO 
	(aGO isActive and: [(interface isSelected: aGO) not])
		ifTrue: [^self button1DownHandle: aGO].
	interface soleSelection: aGO metaObject.
	interface shouldDoDragDrop ifTrue: [^interface doButton1DragDrop].
	self moveGO: aGO</body>

<body package="xCAD" selector="button1DownHandle:">button1DownHandle: aHandle 
	interface handleInvoked: aHandle.
	aHandle invoke: interface.
	interface noHandleInvoked</body>

<body package="xCAD" selector="button2Down:">button2Down: aPoint 
	| handle |
	(handle := self handleAt: aPoint) notNil ifTrue: [^handle popupMenu].
	interface popupMenu</body>

<body package="xCAD" selector="graphicObjectAtPoint:">graphicObjectAtPoint: aPoint 
	| aGO |
	(aGO := self handleAt: aPoint) isNil ifTrue: [aGO := super graphicObjectAtPoint: aPoint].
	^aGO</body>

<body package="xCAD" selector="moveGO:">moveGO: aGO 
	aGO generatePositionHandle ifNil: [interface repairDamage]
		ifNotNil: [:hndl | self button1DownHandle: hndl]</body>

<body package="xCAD" selector="rectangleFromUser">rectangleFromUser
	| originPoint gridPoint rect pane rDoriginPx |
	originPoint := InputState default mousePoint.
	gridPoint := 1 @ 1.
	self cursor showWhile: [rect := Screen default
					resizeRectangle: (Rectangle origin: originPoint extent: gridPoint)
					minimumExtent: gridPoint
					resizeIncrement: gridPoint
					boundedBy: nil
					whileButton: 0
					isDown: true].
	pane := interface display displayPane.
	rDoriginPx := pane globalPointToLocal: (rect origin translatedBy: pane topComponent globalOrigin negated).
	^rDoriginPx extent: rect extent</body>

<body package="xCAD" selector="selectGO:">selectGO: aGO 
	interface shiftDown
		ifTrue: [interface toggleSelection: aGO]
		ifFalse: [(interface isSelected: aGO)
				ifFalse: [interface selection: aGO]]</body>

<body package="xCAD" selector="selectGroup">selectGroup
	| rDrectPx aCollection |
	self halt: 'check this.'.
	interface noSelections.
	rDrectPx := self rectangleFromUser.
	Transcript cr; show: rDrectPx printString.
	aCollection := interface graphicObjectsIn: rDrectPx.
	interface shiftDown ifFalse: [interface selections: aCollection]
		ifTrue: [interface toggleSelections: aCollection]</body>
</methods>


<methods>
<class-id>StCAD.StGeo.GEOFunctionIJKi</class-id> <category>CAD</category>

<body package="xCAD" selector="cadStringOn:">cadStringOn: aStream 
	aStream nextPutAll: self class functionSymbol.
	aStream nextPut: $(.
	aStream nextPutAll: geoIJ name.
	aStream nextPut: $,.
	aStream nextPutAll: markerK asString.
	aStream nextPut: $,.
	aStream nextPutAll: axisK asString.
	aStream nextPut: $)</body>
</methods>


<methods>
<class-id>StCAD.CADPartBryantAnglesDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Part in Assembly                              freeCAD'</body>
</methods>


<methods>
<class-id>StCAD.CADCoordinateControl</class-id> <category>snap</category>

<body package="xCAD" selector="snapToGrid:">snapToGrid: aPoint 
	"Answer the grid point nearest to the grid of the receiver"

	| drawingRect |
	drawingRect := drawing drawingRect.
	^((aPoint snapToGrid: grid)
		max: drawingRect origin)
		min: drawingRect corner</body>

<body package="xCAD" selector="snapToGrid:if:limit:">snapToGrid: aPoint if: snap limit: limit 
	"Copyright (C) 1993-1995 Polymorphic Software, Inc. All Rights Reserved"
	"Answer the grid point nearest to the grid of the receiver if snap is true, 
	and limit it to the extent of the receiver if limit is true"

	| p drawingRect |
	p := aPoint.
	useGrid &amp; snap ifTrue: [p := aPoint snapToGrid: grid].
	limit
		ifTrue: 
			[drawingRect := drawing drawingRect.
			^(p max: drawingRect origin)
				min: drawingRect corner].
	^p</body>
</methods>

<methods>
<class-id>StCAD.CADCoordinateControl</class-id> <category>accessing</category>

<body package="xCAD" selector="drawing:">drawing: aDrawing 
	drawing := aDrawing</body>
</methods>


<methods>
<class-id>Jun.JunMesaInterface class</class-id> <category>CAD</category>

<body package="xCAD" selector="libraryFilesSearchSignals">libraryFilesSearchSignals
	"Answer a SignalCollection used to handle exceptions raised when scanning for library
	 files. The signals answered by this method will result in those signals being ignored by
	 the library search machinery. Clients should not answer signals they wish to receive."

	^ExternalLibraryHolder libraryNotFoundSignal</body>
</methods>


<methods>
<class-id>StCAD.CADTextCollector class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'freeCAD Transcript' 
			#min: #(#{Core.Point} 40 20 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 1004 596 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ArbitraryComponentSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 0 0 0 1 -33 1 ) 
					#name: #textCollectorViewID 
					#flags: 9 
					#component: #textCollectorView ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -32 1 0 1.0 0 1.0 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADTextCollector class</class-id> <category>interface opening</category>

<body package="xCAD" selector="openOn:">openOn: aTextCollector 
	"CADTextCollector openOn: Transcript."

	^(self new textCollector: aTextCollector) open</body>
</methods>


<methods>
<class-id>StCAD.CADTextCollector</class-id> <category>initialize-release</category>

<body package="xCAD" selector="open">open
	| x y |
	self allButOpenInterface: #windowSpec.
	x := Screen default bounds extent x - builder window bounds extent x - 20.
	y := 65.
	builder openAt: x @ y.
	self postOpenWith: builder.
	^builder</body>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	textCollectorView controller: TextEditorController new.	"	textCollectorView controller initializeMenuForCode."
	textCollectorView controller keyboardProcessor: builder keyboardProcessor</body>

<body package="xCAD" selector="postOpenWith1:">postOpenWith1: aBuilder 
	| x y |
	x := Screen default bounds extent x - builder window bounds extent x - 20.
	y := 65.
	builder window moveTo: x @ y</body>

<body package="xCAD" selector="textCollector:">textCollector: aTextCollector 
	textCollectorView := TextCollectorView new model: aTextCollector</body>
</methods>

<methods>
<class-id>StCAD.CADTextCollector</class-id> <category>accessing</category>

<body package="xCAD" selector="textCollectorView">textCollectorView
	^textCollectorView</body>
</methods>

<methods>
<class-id>StCAD.CADTextCollector</class-id> <category>ad</category>

<body package="xCAD" selector="changeAdTitle">changeAdTitle
	self builder window label: 'freeCAD Transcript' , '          ' , self adTitle</body>
</methods>


<methods>
<class-id>StCAD.CADAnimation class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Animation                            freeCAD' 
			#min: #(#{Core.Point} 438 155 ) 
			#max: #(#{Core.Point} 438 155 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 950 539 ) 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 58 ) 
					#name: #Label1 
					#label: 'Start' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 82 ) 
					#name: #Label2 
					#label: 'End' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 251 5 ) 
					#name: #Label3 
					#label: 'Time' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 16 34 ) 
					#name: #Label4 
					#label: 'Current' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 372 5 ) 
					#name: #Label5 
					#label: 'Speed' 
					#style: #default ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 77 34 139 59 ) 
					#name: #icurrentID 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
					#model: #icurrent 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#alignment: #right 
					#style: #default 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 77 58 139 83 ) 
					#name: #InputField1 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
					#model: #istart 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#alignment: #right 
					#style: #default 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 77 82 139 107 ) 
					#name: #InputField2 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #white ) ) 
					#model: #iend 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#alignment: #right 
					#style: #default 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 139 34 288 59 ) 
					#name: #InputField3 
					#model: #tcurrent 
					#alignment: #right 
					#style: #default 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 139 58 288 83 ) 
					#name: #InputField4 
					#model: #tstart 
					#alignment: #right 
					#style: #default 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 139 82 288 107 ) 
					#name: #InputField5 
					#model: #tend 
					#alignment: #right 
					#style: #default 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 359 33 421 58 ) 
					#name: #InputField6 
					#flags: 0 
					#model: #speed 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateSpeed: 
						#requestValueChangeSelector: 
						#validateSpeed: ) 
					#alignment: #right 
					#style: #default 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 77 5 139 30 ) 
					#name: #ActionButton1 
					#model: #frameAction 
					#label: 'Frame' 
					#style: #default 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 297 34 359 59 ) 
					#name: #ActionButton2 
					#model: #play 
					#label: 'Play' 
					#style: #default 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 297 58 359 83 ) 
					#name: #ActionButton3 
					#model: #stop 
					#label: 'Stop' 
					#style: #default 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 297 82 359 107 ) 
					#name: #ActionButton4 
					#model: #step 
					#label: 'Step' 
					#style: #default 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 359 82 421 107 ) 
					#name: #ActionButton5 
					#model: #directionAction 
					#label: 'Direction' 
					#style: #default 
					#isDefault: false 
					#defaultable: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -38 1 0 1 -6 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#colors: 
					#(#{UI.LookPreferences} 
						#setBackgroundColor: #(#{Graphics.ColorValue} #black ) ) 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation class</class-id> <category>resources</category>

<body package="xCAD" selector="directionMenu">directionMenu
	"MenuEditor new openOnClass: self andSelector: #directionMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Forward' 
				#nameKey: #menuDirectionForwardID 
				#value: #menuDirectionForward 
				#indication: true ) 
			#(#MenuItem 
				#rawLabel: 'Backward' 
				#nameKey: #menuDirectionBackwardID 
				#value: #menuDirectionBackward 
				#indication: true ) ) #(2 ) nil ) decodeAsLiteralArray</body>

<body package="xCAD" selector="frameMenu">frameMenu
	"MenuEditor new openOnClass: self andSelector: #frameMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Input State' 
				#value: #menuFrameInputState ) 
			#(#MenuItem 
				#rawLabel: 'First' 
				#value: #menuFrameFirst ) 
			#(#MenuItem 
				#rawLabel: 'Last' 
				#value: #menuFrameLast ) ) #(3 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: cadInterface 
	| newDialog |
	^(cadInterface geoRootItem notNil and: 
			[cadInterface timeSeries notNil and: [cadInterface timeSeries isEmpty not]]) 
		ifTrue: 
			[newDialog := super new.
			newDialog cadInterface: cadInterface.
			newDialog open]
		ifFalse: 
			[Dialog warn: 'Assembly has no simulation data.'.
			nil]</body>
</methods>


<methods>
<class-id>StCAD.CADAnimation</class-id> <category>initialize-release</category>

<body package="xCAD" selector="changeRequest">changeRequest
	^super changeRequest and: [animationProcess notNil
			ifTrue: 
				[Dialog warn: 'Stop animation before closing.' for: builder window.
				false]
			ifFalse: [true]]</body>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	animationData := nil asValue.
	icurrent := self adaptorFor: #icurrent.
	istart := self adaptorFor: #istart.
	iend := self adaptorFor: #iend.
	tcurrent := (AspectAdaptor subject: self)
				forAspect: #calctcurrent.
	tstart := (AspectAdaptor subject: self)
				forAspect: #calctstart.
	tend := (AspectAdaptor subject: self)
				forAspect: #calctend.
	speed := self adaptorFor: #framesPerSecond</body>

<body package="xCAD" selector="open">open
	| x y |
	self allButOpenInterface: #windowSpec.
	x := Screen default bounds extent x - builder window bounds extent x - 20.
	y := 65.
	builder openAt: x @ y.
	self postOpenWith: builder.
	^builder</body>

<body package="xCAD" selector="postBuildWith:">postBuildWith: aBuilder 
	icurrent onChangeSend: #changedicurrent to: self.
	istart onChangeSend: #changedistart to: self.
	iend onChangeSend: #changediend to: self</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>accessing</category>

<body package="xCAD" selector="cadInterface:">cadInterface: interface 
	cadInterface := interface.
	timeSeries := cadInterface timeSeries.
	animationData value: cadInterface animationData</body>

<body package="xCAD" selector="calctcurrent">calctcurrent
	| i |
	i := icurrent value.
	^i &gt; 0
		ifTrue: [(timeSeries at: i) printString]
		ifFalse: [animationProcess == nil
				ifTrue: ['Input State']
				ifFalse: ['Animating']]</body>

<body package="xCAD" selector="calctcurrent:">calctcurrent: string 
	"Do nothing."</body>

<body package="xCAD" selector="calctend">calctend
	^(timeSeries at: iend value) printString</body>

<body package="xCAD" selector="calctend:">calctend: string 
	"Do nothing."</body>

<body package="xCAD" selector="calctstart">calctstart
	^(timeSeries at: istart value) printString</body>

<body package="xCAD" selector="calctstart:">calctstart: string 
	"Do nothing."</body>

<body package="xCAD" selector="icurrent">icurrent
	^icurrent</body>

<body package="xCAD" selector="iend">iend
	^iend</body>

<body package="xCAD" selector="istart">istart
	^istart</body>

<body package="xCAD" selector="speed">speed
	^speed</body>

<body package="xCAD" selector="subject">subject
	^animationData</body>

<body package="xCAD" selector="tcurrent">tcurrent
	^tcurrent</body>

<body package="xCAD" selector="tend">tend
	^tend</body>

<body package="xCAD" selector="tstart">tstart
	^tstart</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>change</category>

<body package="xCAD" selector="changedicurrent">changedicurrent
	| i |
	self adOpportunity.
	self updatetcurrent.
	i := icurrent value.
	i &gt; 0 ifTrue: [(cadInterface canUpdateForFrame: i)
			ifTrue: [cadInterface updateForFrame: i]
			ifFalse: [Dialog warn: 'At least one part does not belong to this simulation.']]</body>

<body package="xCAD" selector="changediend">changediend
	self updatetend</body>

<body package="xCAD" selector="changedistart">changedistart
	self updatetstart</body>

<body package="xCAD" selector="updatetcurrent">updatetcurrent
	^tcurrent value: self calctcurrent</body>

<body package="xCAD" selector="updatetend">updatetend
	^tend value: self calctend</body>

<body package="xCAD" selector="updatetstart">updatetstart
	^tstart value: self calctstart</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>menu items</category>

<body package="xCAD" selector="menuFrameFirst">menuFrameFirst
	self isUpToDate ifTrue: [icurrent value: 1]</body>

<body package="xCAD" selector="menuFrameInputState">menuFrameInputState
	self isUpToDate
		ifTrue: 
			[icurrent value: 0.
			cadInterface updateFromInputState]</body>

<body package="xCAD" selector="menuFrameLast">menuFrameLast
	self isUpToDate ifTrue: [icurrent value: animationData value nframe]</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>actions</category>

<body package="xCAD" selector="directionAction">directionAction
	| menu symbol |
	menu := self class directionMenu.
	animationData value isForward
		ifTrue: 
			[(menu atNameKey: #menuDirectionForwardID) beOn.
			(menu atNameKey: #menuDirectionBackwardID) beOff]
		ifFalse: 
			[(menu atNameKey: #menuDirectionForwardID) beOff.
			(menu atNameKey: #menuDirectionBackwardID) beOn].
	symbol := menu startUp.
	symbol isSymbol ifTrue: [self perform: symbol]</body>

<body package="xCAD" selector="frameAction">frameAction
	| menu symbol |
	menu := self class frameMenu.
	symbol := menu startUp.
	symbol isSymbol ifTrue: [self perform: symbol]</body>

<body package="xCAD" selector="menuDirectionBackward">menuDirectionBackward
	animationData value isForward: false</body>

<body package="xCAD" selector="menuDirectionForward">menuDirectionForward
	animationData value isForward: true</body>

<body package="xCAD" selector="play">play
	"Do not use Delay. It causes jerky animation."

	"In Linux86, high fps causes slow user interactions!!!"

	| series data nseries msStartOfAnimation msStartOfFrame |
	(self isUpToDate and: [animationProcess isNil]) 
		ifTrue: 
			[series := OrderedCollection new.
			data := animationData value.
			data istart &lt;= data iend 
				ifTrue: [data istart to: data iend do: [:i | series add: i]]
				ifFalse: 
					[data istart to: data nframe do: [:i | series add: i].
					1 to: data iend do: [:i | series add: i]].
			series := data isForward 
						ifTrue: [series asArray]
						ifFalse: [series asArray reverse].
			(cadInterface cadAnimateSeries: series) 
				ifTrue: 
					[ObjectMemory garbageCollect.
					nseries := series size.
					cadInterface hideHandles.
					msStartOfAnimation := msStartOfFrame := Time millisecondClockValue.
					animationProcess := 
							[[true] whileTrue: 
									[| msElapse msPerFrame iFrameElapse iframe |
									msElapse := Time millisecondClockValue - msStartOfAnimation.
									msPerFrame := 1000 // data framesPerSecond.	"Keep here so that fps can be 
									changes on the fly."
									iFrameElapse := msElapse // msPerFrame.
									iframe := series at: iFrameElapse \\ nseries + 1.
									cadInterface animateFrame: iframe.
									
									["This will limit the actual frame rate to 30 fps. Rapid fps seems to cause problems on Linux."

									Processor yield.
									Time millisecondClockValue - msStartOfFrame &lt; 33] 
											whileTrue.
									msStartOfFrame := Time millisecondClockValue]] 
									forkAt: Processor userBackgroundPriority.
					icurrent value: 0.
					(self builder componentAt: #icurrentID) disable]
				ifFalse: 
					[Dialog 
						warn: 'At least one part does not belong to this simulation.&lt;n&gt;Rerun simulation.' 
								expandMacros]]</body>

<body package="xCAD" selector="play1">play1
	"Do not use Delay. It causes jerky animation."

	| series data nseries count msStartOfFrame |
	(self isUpToDate and: [animationProcess isNil])
		ifTrue: 
			[series := OrderedCollection new.
			data := animationData value.
			data istart &lt;= data iend
				ifTrue: [data istart to: data iend do: [:i | series add: i]]
				ifFalse: 
					[data istart to: data nframe do: [:i | series add: i].
					1 to: data iend do: [:i | series add: i]].
			series := data isForward
						ifTrue: [series asArray]
						ifFalse: [series asArray reverse].
			(cadInterface cadAnimateSeries: series)
				ifTrue: 
					[ObjectMemory garbageCollect.
					nseries := series size.
					cadInterface hideHandles.
					count := 0.
					msStartOfFrame := Time millisecondClockValue.
					animationProcess := [[true]
								whileTrue: 
									[| iframe msPerFrame msStartOfNextFrame |
									iframe := series at: count \\ nseries + 1.
									cadInterface animateFrame: iframe.
									count := count + 1.
									msPerFrame := 1000 // data framesPerSecond.
									msStartOfNextFrame := msStartOfFrame + msPerFrame.
									
									[Processor yield.
									Time millisecondClockValue &lt; msStartOfNextFrame] whileTrue.
									msStartOfFrame := Time millisecondClockValue]]
								forkAt: Processor userBackgroundPriority.
					icurrent value: 0.
					(self builder componentAt: #icurrentID) disable]
				ifFalse: [Dialog warn: 'At least one part does not belong to this simulation.']]</body>

<body package="xCAD" selector="play2">play2
	"Do not use Delay. It causes jerky animation."

	| series data nseries msStartOfFrame |
	(self isUpToDate and: [animationProcess isNil])
		ifTrue: 
			[series := OrderedCollection new.
			data := animationData value.
			data istart &lt;= data iend
				ifTrue: [data istart to: data iend do: [:i | series add: i]]
				ifFalse: 
					[data istart to: data nframe do: [:i | series add: i].
					1 to: data iend do: [:i | series add: i]].
			series := data isForward
						ifTrue: [series asArray]
						ifFalse: [series asArray reverse].
			(cadInterface cadAnimateSeries: series)
				ifTrue: 
					[ObjectMemory garbageCollect.
					nseries := series size.
					cadInterface hideHandles.
					msStartOfFrame := Time millisecondClockValue.
					animationProcess := [[true]
								whileTrue: 
									[| msElapse msPerFrame iFrameElapse iframe |
									msElapse := Time millisecondClockValue - msStartOfFrame.
									msPerFrame := 1000 // data framesPerSecond.	"Keep here so that fps can be 
									changes on the fly."
									iFrameElapse := msElapse // msPerFrame.
									iframe := series at: iFrameElapse \\ nseries + 1.
									cadInterface animateFrame: iframe.
									Processor yield]]
								forkAt: Processor userBackgroundPriority.
					icurrent value: 0.
					(self builder componentAt: #icurrentID) disable]
				ifFalse: [Dialog warn: 'At least one part does not belong to this simulation.']]</body>

<body package="xCAD" selector="step">step
	| data increment iframe |
	self isUpToDate
		ifTrue: 
			[data := animationData value.
			increment := data isForward
						ifTrue: [1]
						ifFalse: [-1].
			iframe := icurrent value + increment.
			iframe := iframe - 1 \\ data nframe + 1.
			icurrent value: iframe]</body>

<body package="xCAD" selector="stop">stop
	"The garbage can cursor persists when this command is executed during garbage collection."
	"'Cursor normal show' forces a normal cursor."

	| sem |
	animationProcess == nil
		ifFalse: 
			[sem := Semaphore new.
			
			[animationProcess terminate.
			animationProcess := nil.
			sem signal]
				forkAt: animationProcess priority.
			sem wait.
			Cursor normal show.
			(self builder componentAt: #icurrentID) enable.
			icurrent value: animationData value istart.
			cadInterface unhideHandles]</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>validation</category>

<body package="xCAD" selector="validateRange:">validateRange: aController 
	| array |
	^self isUpToDate
		ifTrue: 
			[array := Array new: 5.
			array at: 1 put: 1.
			array at: 2 put: #&lt;=.
			array at: 3 put: aController.
			array at: 4 put: #&lt;=.
			array at: 5 put: animationData value nframe.
			self validateIntegerWithArguments: array]
		ifFalse: [false]</body>

<body package="xCAD" selector="validateSpeed:">validateSpeed: aController 
	| array |
	array := Array new: 5.
	array at: 1 put: 1.
	array at: 2 put: #&lt;=.
	array at: 3 put: aController.
	array at: 4 put: #&lt;=.
	array at: 5 put: 10000.
	^self validateIntegerWithArguments: array</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>testing</category>

<body package="xCAD" selector="isUpToDate">isUpToDate
	^cadInterface timeSeries notNil
		ifTrue: 
			[animationData value == cadInterface animationData
				ifFalse: 
					[timeSeries := cadInterface timeSeries.
					animationData value: cadInterface animationData].
			true]
		ifFalse: 
			[Dialog warn: 'Assembly has no simulation data.'.
			self closeAndUnschedule.
			false]</body>
</methods>

<methods>
<class-id>StCAD.CADAnimation</class-id> <category>ad</category>

<body package="xCAD" selector="adOpportunity">adOpportunity
	super adOpportunity.
	cadInterface cadApp adOpportunity</body>

<body package="xCAD" selector="changeAdTitle">changeAdTitle
	self builder window label: 'freeCAD Animation' , '          ' , self adTitle</body>
</methods>


<methods>
<class-id>StCAD.CADPaneController</class-id> <category>control</category>

<body package="xCAD" selector="activate">activate

	self hasControl</body>

<body package="xCAD" selector="checkAndResetDoubleClick1">checkAndResetDoubleClick1
	| event s tc redButtonReleasedEvent |
"	Transcript cr; show: 'CADPaneController&gt;checkAndResetDoubleClick '."
	(view notNil and: [(tc := view topComponent) isEventDriven])
		ifTrue: 
			[s := tc sensor.
"			Transcript cr; show: 'hasEvents: ' , s hasEvents printString."
			[s hasEvents]
				whileTrue: 
					[| ev |
					ev := s nextEvent.
"					Transcript cr; show: ev printString."
					ev class == DoubleClickEvent ifTrue: [doubleClickEvent := ev].
					ev class == RedButtonReleasedEvent ifTrue: [redButtonReleasedEvent := ev]]].
	redButtonReleasedEvent notNil ifTrue: [s addMetaInput: redButtonReleasedEvent].
	^doubleClickEvent == nil
		ifTrue: [nil]
		ifFalse: 
			[event := doubleClickEvent.
			doubleClickEvent := nil.
			event]</body>

<body package="xCAD" selector="deactivate">deactivate
</body>

<body package="xCAD" selector="privateControlLoopBody">privateControlLoopBody
	"Copyright (C) 1993-1996 Polymorphic Software, Inc. All Rights Reserved"
	"Reimplement the control loop 
	so that we can provide 
	mouse button transition information."

	| previousState state |
	state := self buttonPressed.
	state ifTrue: ["Signal start of control with button down. 
		Assume the button just went down."
		self doubleClickEventPeek
			ifTrue: 
				[| ev |
				ev := self checkAndResetDoubleClick.
				controlBlock value: ev value value: ev key.
				[self sensor anyButtonPressed]
					whileTrue: []]
			ifFalse: [controlBlock value: self sensor cursorPoint value: #down]].
	
	[previousState := state.
	self poll.
	state := self buttonPressed.
	controlBlock value: self sensor cursorPoint value: (state
			ifTrue: [previousState
					ifTrue: [#down]
					ifFalse: [#wentDown]]
			ifFalse: [previousState
					ifTrue: [#wentUp]
					ifFalse: [#up]]).
	self isControlActive] whileTrue.
	state ifTrue: ["Signal end of control with button down."
		controlBlock value: self sensor cursorPoint value: #up]</body>
</methods>

<methods>
<class-id>StCAD.CADPaneController</class-id> <category>event driven</category>

<body package="xCAD" selector="redButtonPressedEvent:">redButtonPressedEvent: event 
	view keyboardProcessor notNil 
		ifTrue: [(view keyboardProcessor requestActivationFor: self) ifFalse: [^self]].
	super redButtonPressedEvent: event.
	"Below is a hack to overcome missed RedButtonReleasedEvent in VW7.1"
	event initiator ungrabMouseEventFor: self</body>
</methods>


<methods>
<class-id>StCAD.CADPlotDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#FullSpec 
		#window: 
		#(#WindowSpec 
			#label: 'Plotting Dialog                        freeCAD' 
			#min: #(#Point 640 480 ) 
			#max: #(#Point 640 480 ) 
			#bounds: #(#Rectangle 192 144 832 624 ) 
			#isEventDriven: true ) 
		#component: 
		#(#SpecCollection 
			#collection: #(
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 29 53 310 408 ) 
					#name: #xListID 
					#model: #xList 
					#selectionType: #highlight ) 
				#(#SequenceViewSpec 
					#layout: #(#Rectangle 332 53 613 408 ) 
					#name: #yListID 
					#model: #yList 
					#multipleSelections: true 
					#useModifierKeys: true 
					#selectionType: #highlight ) 
				#(#LabelSpec 
					#layout: #(#Point 122 12 ) 
					#label: 'Select X Axis' 
					#style: #default ) 
				#(#LabelSpec 
					#layout: #(#Point 405 12 ) 
					#label: 'Multi Select Y Axis' 
					#style: #default ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 193 431 249 456 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 290 431 346 456 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#ActionButtonSpec 
					#layout: #(#Rectangle 387 431 443 456 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADPlotDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:withSpec:">openOn: aCADPlot withSpec: aSymbol 
	| newDialog |
	newDialog := super new.
	newDialog cadPlot value: aCADPlot.
	^newDialog openInterface: aSymbol</body>
</methods>


<methods>
<class-id>StCAD.CADPlotDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	cadPlot := nil asValue.
	xList := SelectionInList new.
	yList := MultiSelectionInList new</body>

<body package="xCAD" selector="postOpenWith:">postOpenWith: aBuilder 
	super postOpenWith: aBuilder.
	xList list: cadPlot value geoItem value dataTypes asList.
	yList list: cadPlot value geoItem value dataTypes.
	self reset</body>

<body package="xCAD" selector="reset">reset
	| plotTypes xaxis yaxis |
	plotTypes := cadPlot value plotTypes.
	plotTypes isNil
		ifTrue: 
			[xList selection: #time.
			yList selections: (Array with: #time)]
		ifFalse: [plotTypes isEmpty not
				ifTrue: 
					[xaxis := (plotTypes at: 1) x.
					xList selection: xaxis.
					yaxis := plotTypes collect: [:plotType | plotType y].
					yList selections: yaxis]]</body>
</methods>

<methods>
<class-id>StCAD.CADPlotDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="cadPlot">cadPlot
	^cadPlot</body>

<body package="xCAD" selector="xList">xList
	^xList</body>

<body package="xCAD" selector="yList">yList
	^yList</body>
</methods>

<methods>
<class-id>StCAD.CADPlotDialog</class-id> <category>private</category>

<body package="xCAD" selector="closeAccept">closeAccept
	accept value ifTrue: [(self requestForWindowClose and: [self hasInputValid])
			ifTrue: 
				[self updateDomainObjects.
				close value: true.
				builder window checkForEvents]
			ifFalse: [accept value: false]]</body>

<body package="xCAD" selector="hasInputValid">hasInputValid
	xList selection isNil
		ifTrue: 
			[Dialog warn: 'Please select an X axis.'.
			^false].
	yList selections isNil
		ifTrue: 
			[Dialog warn: 'Please select at least one Y axis.'.
			^false].
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| xaxis yaxiss descriptors dd plotTypes |
	xaxis := xList selection.
	yaxiss := yList selections.
	plotTypes := yaxiss collect: [:yaxis | Point x: xaxis y: yaxis].
	descriptors := plotTypes
				collect: 
					[:plotType | 
					dd := BG_ChartDataSetDescription new.
					dd name: plotType y.
					dd adaptor: ((PluggableAdaptor new)
							getBlock: [:data | (data perform: plotType x)
									@ (data perform: plotType y)]
							putBlock: [:b :v | ]
							updateBlock: [:b :a :p | false]; yourself).
					dd].
	cadPlot value plotView grid x title: xaxis.
	cadPlot value plotView grid x unit: ''.
	cadPlot value plotView grid y title: ' '.	"Looks better when there is a space."
	cadPlot value plotView grid y unit: ''.
	cadPlot value plotView descriptors: descriptors.
	cadPlot value plotTypes: plotTypes.
	cadPlot value dataSeries changed: #value</body>
</methods>


<methods>
<class-id>StCAD.RotationZDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Rotational Motion Function'</body>

<body package="xCAD" selector="examples">examples
	| examples |
	examples := OrderedCollection new.
	examples add: #linear -&gt; '(Cdeg + VELdeg*time)*pi/180.0d'.
	examples 
		add: #quadratic -&gt; '(Cdeg + VELdeg*time + ACCdeg*time^2)*pi/180.0d'.
	examples add: #harmonic 
				-&gt; '(Cdeg + AMPdeg*sin((VELdeg*time - PHASEdeg)*pi/180.0d))*pi/180.0d'.
	examples add: #exponential -&gt; '(Cdeg*exp(time/TIMEC))*pi/180.0d'.
	examples add: #'smooth step' 
				-&gt; '(L1deg + (L2deg - L1deg)*((1/2) + (1/pi)*arctan(SLOPE*(time - T0))))*pi/180.0d'.
	examples add: #'smooth square impulse' 
				-&gt; '((H/pi)*(arctan(SLOPE*(time - T1)) - arctan(SLOPE*(time - T2))))*pi/180.0d'.
	examples add: #'smooth ramp top impulse' 
				-&gt; '(((1/pi)*(arctan(1000*(time - T1)) - arctan(1000*(time - T2))))*(((H2 - H1)/(T2 - T1))*(time - T1) + H1))*pi/180.0d'.
	^examples</body>

<body package="xCAD" selector="getBlock">getBlock
	^
	[:cadModel | 
	| phiIJ |
	phiIJ := cadModel value phiIJ.
	self units: phiIJ units.
	phiIJ funcText]</body>

<body package="xCAD" selector="getBlock1">getBlock1
	^[:cadModel | cadModel value phiIJ cadString]</body>

<body package="xCAD" selector="userInputLabel">userInputLabel
	^'Enter angle in radians as function of time in seconds'</body>
</methods>

<methods>
<class-id>StCAD.RotationZDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	cadItem value phiIJ: self userFunction</body>

<body package="xCAD" selector="updateDomainObjects1">updateDomainObjects1
	self halt.
	cadItem value phiIJ: self parserResult</body>

<body package="xCAD" selector="userFunction">userFunction
	^StCAD.StMath.BasicUserFunction
		with: self eqnTextValue
		myUnit: units angle
		units: units</body>
</methods>


<methods>
<class-id>StCAD.CADAmbientLightingDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Color Dialog' 
			#min: #(#{Core.Point} 369 212 ) 
			#max: #(#{Core.Point} 369 212 ) 
			#bounds: #(#{Graphics.Rectangle} 518 404 887 616 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 0 0 71 25 ) 
							#model: #accept 
							#label: 'OK' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 108 0 179 25 ) 
							#model: #reset 
							#label: 'Reset' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 217 0 288 25 ) 
							#model: #cancel 
							#label: 'Cancel' 
							#style: #default 
							#defaultable: true ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 41 145 329 170 ) 
						#name: #Composite1 ) ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} -122 0.6 0 0 118 0.6 130 0 ) 
					#name: #aJunColorChoiceHSBID 
					#flags: 0 
					#majorKey: #{Jun.JunColorChoiceHSB} 
					#minorKey: #windowSpec 
					#clientKey: #aJunColorChoiceHSB ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.RadioButtonSpec} 
							#layout: #(#{Core.Point} 0 0 ) 
							#name: #RadioButton1 
							#model: #isOn 
							#label: 'On' 
							#select: true ) 
						#(#{UI.RadioButtonSpec} 
							#layout: #(#{Core.Point} 0 39 ) 
							#name: #RadioButton2 
							#model: #isOn 
							#label: 'Off' 
							#select: false ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 29 35 74 95 ) 
						#name: #Composite2 ) ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADAmbientLightingDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainLightingID 
				#value: #menuExplainLighting ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADFourierTransformDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#properties: #(#{UI.PropertyListDictionary} #sizeType #specifiedSize #positionType #positionSystemDefault #openType #advanced ) 
			#label: 'Fourier Transform' 
			#min: #(#{Core.Point} 349 202 ) 
			#max: #(#{Core.Point} 349 202 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 861 586 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 32 146 103 171 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 136 146 207 171 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 241 146 312 171 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 46 30 ) 
					#label: 'istart' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 112 23 292 58 ) 
					#model: #istart 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#type: #number 
					#formatString: '0' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 46 89 ) 
					#label: 'iend' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 112 82 292 117 ) 
					#model: #iend 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateRange: 
						#requestValueChangeSelector: 
						#validateRange: ) 
					#type: #number 
					#formatString: '0' ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.CADFourierTransformDialog class</class-id> <category>examples</category>

<body package="xCAD" selector="example1">example1
	"CADFourierTransformDialog example1."

	| dummy dialogResponse |
	Transcript
		cr;
		show: 'CADFourierTransformDialog class example1.'.
	dummy := Array with: 1 with: 100.
	Transcript
		cr;
		show: dummy printString.
	dialogResponse := CADFourierTransformDialog openOn: dummy.
	Transcript
		cr;
		show: dialogResponse printString.
	Transcript
		cr;
		show: dummy printString</body>
</methods>

<methods>
<class-id>StCAD.CADFourierTransformDialog class</class-id> <category>instance creation</category>

<body package="xCAD" selector="openOn:">openOn: object 
	| newDialog |
	newDialog := super new.
	newDialog subject value: object.
	newDialog limitOfStart: (object at: 1).
	newDialog limitOfEnd: (object at: 2).
	^newDialog openInterface</body>
</methods>


<methods>
<class-id>StCAD.CADFourierTransformDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	istartend := nil asValue.
	istart := self bufferedAdaptorForIndex: 1.
	iend := self bufferedAdaptorForIndex: 2</body>

<body package="xCAD" selector="subject">subject
	^istartend</body>
</methods>

<methods>
<class-id>StCAD.CADFourierTransformDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="iend">iend
	^iend</body>

<body package="xCAD" selector="istart">istart
	^istart</body>

<body package="xCAD" selector="limitOfEnd:">limitOfEnd: integer 
	limitOfEnd := integer</body>

<body package="xCAD" selector="limitOfStart:">limitOfStart: integer 
	limitOfStart := integer</body>
</methods>

<methods>
<class-id>StCAD.CADFourierTransformDialog</class-id> <category>validation</category>

<body package="xCAD" selector="validateRange:">validateRange: aController 
	| array |
	array := Array new: 5.
	array at: 1 put: limitOfStart.
	array at: 2 put: #&lt;=.
	array at: 3 put: aController.
	array at: 4 put: #&lt;=.
	array at: 5 put: limitOfEnd.
	^self validateIntegerWithArguments: array</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerDirectionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Marker in its GuideFrame                           freeCAD'</body>
</methods>


<methods>
<class-id>StCAD.CADAngleDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Angle Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 34 27 ) 
					#label: 'angle from Iz to Jz' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 158 24 339 55 ) 
					#model: #theIzJz 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 353 29 ) 
					#name: #Label1 
					#label: 'deg' ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADAngleDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aAngleJoint := nil asValue.
	theIzJz := self adaptorDegrees</body>
</methods>

<methods>
<class-id>StCAD.CADAngleDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptorDegrees">adaptorDegrees
	| plugAdap |
	plugAdap := PluggableAdaptor on: self subject.
	plugAdap 
		getBlock: [:model | model value theIzJz ifNotNil: [:angle | angle radiansToDegrees]]
		putBlock: [:model :value | model value theIzJz: value degreesToRadians]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="angle">angle
	^theIzJz</body>

<body package="xCAD" selector="subject">subject
	^aAngleJoint</body>

<body package="xCAD" selector="theIzJz">theIzJz
	^theIzJz</body>
</methods>


<methods>
<class-id>UI.BG_ChartLogScale</class-id> <category>CAD</category>

<body package="xCAD" selector="applyTo:">applyTo: aNumber 
	| rate |
	aNumber &lt;= 0 ifTrue: [^0].
	rate := (((self filter: aNumber) log: base) - (sourceMin log: base)) 
				/ self logSourceLength.
	^(increase ifTrue: [rate] ifFalse: [1 - rate]) * self destLength + destMin</body>

<body package="xCAD" selector="getScaleMin:max:">getScaleMin: min max: max 
	min &lt;= 0 
		ifTrue: 
			[^Array 
				with: 1.0d-30
				with: (base raisedTo: (max log: base) ceiling)
				with: 5]
		ifFalse: 
			[^Array 
				with: (base raisedTo: (min log: base) floor)
				with: (base raisedTo: (max log: base) ceiling)
				with: 5]</body>

<body package="xCAD" selector="maxOfCollection:">maxOfCollection: aCollection 
	| res |
	res := aCollection inject: nil
				into: 
					[:i :j | 
					i == nil 
						ifTrue: [j &gt; 0 ifTrue: [j] ifFalse: [i]]
						ifFalse: [j &gt; 0 ifTrue: [i max: j] ifFalse: [i]]].
	^res isNil ifTrue: [100] ifFalse: [res]</body>

<body package="xCAD" selector="minOfCollection:">minOfCollection: aCollection 
	| res |
	res := aCollection inject: nil
				into: 
					[:i :j | 
					i == nil 
						ifTrue: [j &gt; 0 ifTrue: [j] ifFalse: [i]]
						ifFalse: [j &gt; 0 ifTrue: [i min: j] ifFalse: [i]]].
	^res isNil ifTrue: [1] ifFalse: [res]</body>

<body package="xCAD" selector="zoomOut">zoomOut
	| factor |
	factor := 1.5.
	self autoMin: sourceMin / factor max: sourceMax * factor</body>
</methods>


<methods>
<class-id>Polymorphic.GFHandle</class-id> <category>CAD</category>

<body package="xCAD" selector="popupMenu">popupMenu
	| cadGO menu |
	cadGO := locator receiver.
	(menu := cadGO menu) notNil ifTrue: [menu startUp evaluateIfNoTarget: cadGO]</body>
</methods>


<methods>
<class-id>StCAD.CADTrackHandle</class-id> <category>accessing</category>

<body package="xCAD" selector="containsPoint:">containsPoint: aPoint 
	^(self hotRect expandByScalar: 2)
		containsPoint: aPoint</body>

<body package="xCAD" selector="displayBox">displayBox
	^(displayGO == nil
		ifTrue: [self hotRect]
		ifFalse: [displayGO displayBox translatedBy: self origin])
		expandByScalar: 2</body>

<body package="xCAD" selector="displayWith:">displayWith: aPen 
	displayGO == nil
		ifFalse: 
			[displayGO basicTranslateBy: self origin.
			displayGO displayWith: aPen.
			displayGO basicTranslateBy: self origin negated].
	aPen setLineWidthTo: 1; blackFill; white; centerHandleAt: self hotSpot sizeInPixel: HandleSize</body>

<body package="xCAD" selector="hotRect">hotRect
	"Hot rectangle to trigger the handle. Need be the origin."

	| center halfSide rect |
	center := self hotSpot.
	halfSide := HandleSize // 2.
	rect := center - halfSide corner: center + halfSide.
	^rect</body>

<body package="xCAD" selector="hotSpot">hotSpot
	"Center of hot rectangle to trigger the handle. Need not be the origin."

	^hotSpot == nil
		ifTrue: [self origin]
		ifFalse: [hotSpot value: self]</body>

<body package="xCAD" selector="hotSpot:">hotSpot: block 
	hotSpot := block</body>

<body package="xCAD" selector="origin">origin
	"Location of handle origin in drawing coordinates."

	^locator asPoint</body>

<body package="xCAD" selector="trackMouse:">trackMouse: anInterface 
	| owner frozenOwner rDoriginD rDfirstD rDoldD arguments |
	owner := self owner.
	frozenOwner := owner frozenCopy.
	rDoriginD := self origin.
	rDfirstD := rDoldD := anInterface cursorPointSnapped: snapToGrid limit: limit.
	arguments := Array new: 6.
	arguments at: 1 put: owner.
	arguments at: 2 put: frozenOwner.
	arguments at: 3 put: rDoriginD.
	arguments at: 4 put: rDfirstD.
	anInterface
		trackMouse: 
			[:rDnewD | 
			change == nil
				ifFalse: 
					[arguments at: 5 put: rDoldD.
					arguments at: 6 put: rDnewD.
					change evaluateWithArguments: arguments].
			anInterface repairDamage.
			rDoldD := rDnewD]
		uponRelease: []
		until: anInterface display buttonUpCheckBlock
		scroll: scrollFlag
		preScrollDo: nil
		snapToGrid: snapToGrid
		limit: limit</body>
</methods>


<methods>
<class-id>StCAD.CADSelectionTrackHandle</class-id> <category>calc</category>

<body package="xCAD" selector="storeMementoForInterface:">storeMementoForInterface: anInterface 
	| gos mems mem |
	(anInterface isNil or: [mementoType isNil])
		ifTrue: [^self].
	mems := (gos := anInterface selections) collect: [:each | each perform: mementoType].
	mem := GFMemento originator: self.
	1 to: mems size do: [:i | mem
			addActionReceiver: (gos at: i)
			selector: #restoreFrom:
			with: (mems at: i)].
	locator receiver storeMemento: mem for: self</body>

<body package="xCAD" selector="trackMouse:">trackMouse: anInterface 
	"	Transcript cr; show: 'CADSelectionTrackHandle&gt;trackMouse:'."
	| selections owner frozenOwner rDoriginD rDfirstD rDoldD arguments |
	selections := anInterface selections.
	owner := self owner.
	frozenOwner := owner frozenCopy.
	rDoriginD := self origin.
	rDfirstD := rDoldD := anInterface cursorPointSnapped: snapToGrid limit: limit.
	arguments := Array new: 7.
	arguments at: 1 put: owner.
	arguments at: 2 put: frozenOwner.
	arguments at: 3 put: rDoriginD.
	arguments at: 4 put: rDfirstD.
	anInterface
		trackMouse: 
			[:rDnewD | 
			change == nil
				ifFalse: 
					[arguments at: 5 put: rDoldD.
					arguments at: 6 put: rDnewD.
					selections
						do: 
							[:selection | 
							arguments at: 7 put: selection.
							change evaluateWithArguments: arguments]].
			anInterface repairDamage.
			rDoldD := rDnewD]
		uponRelease: nil
		until: anInterface display buttonUpCheckBlock
		scroll: scrollFlag
		preScrollDo: nil
		snapToGrid: snapToGrid
		limit: limit</body>
</methods>


<methods>
<class-id>StCAD.CADIndexedTrackHandle</class-id> <category>calc</category>

<body package="xCAD" selector="trackMouse:">trackMouse: anInterface 
	| owner frozenOwner rDoriginD rDfirstD rDoldD arguments |
	owner := self owner.
	frozenOwner := owner frozenCopy.
	rDoriginD := self origin.
	rDfirstD := rDoldD := anInterface cursorPointSnapped: snapToGrid limit: limit.
	arguments := Array new: 7.
	arguments at: 1 put: owner.
	arguments at: 2 put: frozenOwner.
	arguments at: 3 put: rDoriginD.
	arguments at: 4 put: rDfirstD.
	arguments at: 7 put: index.
	anInterface
		trackMouse: 
			[:rDnewD | 
			change == nil
				ifFalse: 
					[arguments at: 5 put: rDoldD.
					arguments at: 6 put: rDnewD.
					change evaluateWithArguments: arguments].
			anInterface repairDamage.
			rDoldD := rDnewD]
		uponRelease: nil
		until: anInterface display buttonUpCheckBlock
		scroll: scrollFlag
		preScrollDo: nil
		snapToGrid: snapToGrid
		limit: limit</body>
</methods>

<methods>
<class-id>StCAD.CADIndexedTrackHandle</class-id> <category>accessing</category>

<body package="xCAD" selector="index">index
	^index</body>

<body package="xCAD" selector="index:">index: i 
	index := i</body>

<body package="xCAD" selector="popupMenu">popupMenu
	locator receiver popupMenuIndexedTrackHandle: self</body>
</methods>


<methods>
<class-id>StCAD.CADCVCVDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Curve on Curve Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 42 27 ) 
					#label: 'coeff. of restitution' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 197 24 378 55 ) 
					#model: #coeffRestitution 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDoubleZeroAndGreater: 
						#requestValueChangeSelector: 
						#validateDoubleZeroAndGreater: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADCVCVDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	cvcv := nil asValue.
	coeffRestitution := self bufferedAdaptorFor: #coeffRestitution</body>
</methods>

<methods>
<class-id>StCAD.CADCVCVDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="coeffRestitution">coeffRestitution
	^coeffRestitution</body>

<body package="xCAD" selector="subject">subject
	^cvcv</body>
</methods>


<methods>
<class-id>Polymorphic.PsiEventModel</class-id> <category>CAD</category>

<body package="xCAD" selector="representBinaryOn:">representBinaryOn: bosWriter 
	self halt: 'Only GEO objects should be BOSS' expandMacros.
	^0</body>
</methods>


<methods>
<class-id>Polymorphic.GFGraphicObject class</class-id> <category>CAD</category>

<body package="xCAD" selector="createGOfor:">createGOfor: geo 
	^self new geoObject: geo</body>

<body package="xCAD" selector="geoClass">geoClass
	^self subclassResponsibility</body>
</methods>


<methods>
<class-id>Polymorphic.GFGraphicObject</class-id> <category>CAD</category>

<body package="xCAD" selector="cadUnits">cadUnits
	^container == nil
		ifTrue: [nil]
		ifFalse: [container cadUnits]</body>

<body package="xCAD" selector="isRevolute">isRevolute
	^false</body>

<body package="xCAD" selector="isZRotational">isZRotational
	^false</body>

<body package="xCAD" selector="isZTranslational">isZTranslational
	^false</body>

<body package="xCAD" selector="metaObject:">metaObject: metaObject 
	self removeActionsForEvent: #getMetaObject.
	metaObject notNil ifTrue: [self
			when: #getMetaObject
			ask: metaObject
			perform: #yourself]</body>
</methods>


<methods>
<class-id>Polymorphic.GFPolylineGO</class-id> <category>CAD</category>

<body package="xCAD" selector="displayWith:">displayWith: aPen 
	"Modified by askoh.com to handle primitive failures."
	"The central display routine. Display the image of the receiver, 
	using aPen. The receiver should make no assumptions 
	regarding 
	the state of the pen, and is not responsible for resetting the pen 
	to the previous state. 
	"

	
	[super displayWith: aPen.
	closed ifTrue: [aPen setFillColorTo: fillColor].
	self basicDisplayWith: aPen]
		on: Error do: [:ex | ex messageText = 'a primitive has failed'
			ifTrue: [ex return]
			ifFalse: [ex pass]]</body>
</methods>


<methods>
<class-id>StCAD.CADPolylineGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| rDlastPx rDcurPx rDpointsPx aPen color rDpointsPxClean cadGO sketch sketchRefFrame rSpointsS aGEO |
	rDlastPx := rDcurPx := anInterface cursorPoint.
	rDpointsPx := OrderedCollection new.
	(aPen := anInterface pen)
		setForeColorTo: (color := self defaultLineColor);
		displayLineFrom: rDlastPx to: rDcurPx.
	rDpointsPx add: rDcurPx.
	anInterface trackMouseUntilLBDoubleClick: 
			[:rDnewPx | 
			anInterface drawing 
				damageRegion: ((rDlastPx rectangleWith: rDcurPx) expandedByPoint: 2 @ 2).
			anInterface repairDamage.
			aPen setForeColorTo: color.
			rDpointsPx size &gt; 1 ifTrue: [aPen displayPolyline: rDpointsPx].
			aPen displayLineFrom: rDlastPx to: (rDcurPx := rDnewPx)]
		uponRelease: 
			[rDlastPx == rDcurPx ifFalse: [rDpointsPx add: rDcurPx copy].
			rDlastPx := rDcurPx].
	rDpointsPxClean := OrderedCollection new.
	rDpointsPxClean add: (rDpointsPx at: 1).
	2 to: rDpointsPx size
		do: 
			[:i | 
			(rDpointsPx at: i) ~= rDpointsPxClean last 
				ifTrue: [rDpointsPxClean add: (rDpointsPx at: i)]].
	rDpointsPxClean first ~= rDpointsPxClean last 
		ifTrue: 
			["Closed the polyline."

			rDpointsPxClean add: rDpointsPxClean first].
	cadGO := self withPoints: rDpointsPxClean.
	sketch := anInterface activeSketch.
	sketchRefFrame := sketch refFrame.
	rSpointsS := rDpointsPxClean collect: 
					[:rDpointPx | 
					sketchRefFrame xyPlaneIntersectLine: (anInterface projectorAt: rDpointPx)].
	aGEO := self metaClass new.
	aGEO rFpointsF: rSpointsS.
	sketch addGraphic: aGEO.
	cadGO geoObject: aGEO.
	cadGO damaged.
	^cadGO</body>

<body package="xCAD" selector="creationTool">creationTool
	^CADCreationTool
		icon: (GFTool stockIconFor: 'Polyline')
		cursor: self gfCursorClass crossHair
		class: self
		name: 'Polyline'</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Position/Angle' 
				#value: #posAngDialog ) ) #(1 ) nil ) decodeAsLiteralArray</body>

<body package="xCAD" selector="vertexMenu">vertexMenu
	"MenuEditor new openOnClass: self andSelector: #vertexMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Insert After' 
				#value: 
				#insertPointAfter: ) 
			#(#MenuItem 
				#rawLabel: 'Delete' 
				#value: 
				#deletePoint: ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="metaClass">metaClass
	^GEOPolyline</body>
</methods>


<methods>
<class-id>StCAD.CADPolylineGO</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	self points: (Array with: 0 @ 0)</body>

<body package="xCAD" selector="release">release
	| interface |
	interface := self interface.
	interface unbindGEO: self metaObject fromCAD: self.
	container remove: self.
	interface removeAllActionsWithReceiver: self.
	container removeAllActionsWithReceiver: self.
	super release</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| n handles |
	n := closed
				ifTrue: [points size - 1]
				ifFalse: [points size].
	handles := Array new: n.
	handles at: 1 put: self pointHandleAt1.
	2 to: n do: [:i | handles at: i put: (self pointHandleAt: i)].
	^handles</body>

<body package="xCAD" selector="defaultHandles1">defaultHandles1
	| n handles |
	n := closed
				ifTrue: [points size - 1]
				ifFalse: [points size].
	handles := Array new: n.
	1 to: n do: [:i | handles at: i put: (self pointHandleAt: i)].
	^handles</body>

<body package="xCAD" selector="defaultPositionHandle">defaultPositionHandle
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle1">defaultPositionHandle1
	"This is repeated for each CADGO for the time being."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| geo interface sketchRefFrame rSoldS rSnewS |
			geo := selection metaObject.
			interface := selection interface.
			sketchRefFrame := geo refFrame refFrame.
			rSoldS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			rSnewS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			geo translateSelfBy: rSnewS - rSoldS].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle2">defaultPositionHandle2
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="deletePoint:">deletePoint: i 
	| geoPolyline rfpointsf |
	geoPolyline := self metaObject.
	rfpointsf := geoPolyline rfpointsf.
	i == 1
		ifTrue: [Dialog warn: 'Cannot delete the first point.']
		ifFalse: 
			[rfpointsf removeAtIndex: i.
			geoPolyline rfpointsf: rfpointsf.
			geoPolyline changed.
			geoPolyline interface soleSelection: geoPolyline]</body>

<body package="xCAD" selector="dimension">dimension
	^2</body>

<body package="xCAD" selector="frozenCopy">frozenCopy
	"Used in handle tracking."

	| answer |
	answer := self shallowCopy.
	points := points deepCopy.
	origin := origin copy.
	extent := extent copy.
	^answer</body>

<body package="xCAD" selector="geoObject:">geoObject: geoObject 
	"Trigger #release to remove old cadGO from geoObject."

	| interface |
	geoObject triggerEvent: #release.
	interface := geoObject interface.
	interface bindGEO: geoObject toCAD: self.
	geoObject container cadObject add: self.
	self when: #damaged
		do: [self container visibleAreaMergeWith: self displayBox]</body>

<body package="xCAD" selector="insertPointAfter:">insertPointAfter: i 
	| geoPolyline rfpointsf newPoint |
	geoPolyline := self metaObject.
	rfpointsf := geoPolyline rfpointsf.
	newPoint := i == rfpointsf size
				ifTrue: [(rfpointsf at: i)
						* 2.0d - (rfpointsf at: i - 1)]
				ifFalse: [(rfpointsf at: i)
						+ (rfpointsf at: i + 1) / 2.0d].
	rfpointsf add: newPoint beforeIndex: i + 1.
	geoPolyline rfpointsf: rfpointsf.
	geoPolyline changed.
	geoPolyline interface soleSelection: geoPolyline</body>

<body package="xCAD" selector="metaClass">metaClass
	^self class metaClass</body>

<body package="xCAD" selector="pointAt:">pointAt: i 
	^points at: i</body>

<body package="xCAD" selector="pointHandleAt1">pointHandleAt1
	| pointHandle |
	pointHandle := CADIndexedTrackHandle
				on: self
				at: #pointAt:
				with: 1.
	pointHandle index: 1.
	pointHandle hotSpot: [:handle | handle origin].
	pointHandle setSense: nil
		change: 
			[:cadPoly :frozenCadPoly :rDoriginD :rDfirstD :rDoldD :rDnewD :index | 
			| interface geoPoly movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := cadPoly interface.
			geoPoly := cadPoly metaObject.
			movingFrame := geoPoly movingFrame.
			inPlaneFrame := geoPoly inPlaneFrame.
			riPoldiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	pointHandle mementoType: #positionMemento.
	pointHandle description: 'move polyline'.
	^pointHandle</body>

<body package="xCAD" selector="pointHandleAt:">pointHandleAt: i 
	| pointHandle |
	pointHandle := CADIndexedTrackHandle
				on: self
				at: #pointAt:
				with: i.
	pointHandle index: i.
	pointHandle hotSpot: [:handle | handle origin].
	pointHandle setSense: nil
		change: 
			[:cadPoly :frozenCadPoly :rDoriginD :rDfirstD :rDoldD :rDnewD :index | 
			| geoPoly interface rPendP |
			geoPoly := cadPoly metaObject.
			interface := cadPoly interface.
			rPendP := geoPoly refFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD + rDoriginD - rDfirstD).
			geoPoly rfpointfAt: index put: rPendP].
	pointHandle mementoType: #positionMemento.
	pointHandle description: 'move point'.
	^pointHandle</body>

<body package="xCAD" selector="popupMenuIndexedTrackHandle:">popupMenuIndexedTrackHandle: handle 
	self class vertexMenu startUp evaluateIfNoTarget: self with: handle index</body>

<body package="xCAD" selector="posAngDialog">posAngDialog
	self interface noSelections.
	CADPolylineDialog openOn: self metaObject</body>

<body package="xCAD" selector="positionMemento">positionMemento
	| geoRefFrame aMemento |
	geoRefFrame := self metaObject refFrame.
	aMemento := GFMemento originator: self.
	aMemento
		addActionReceiver: geoRefFrame
		selector: #rFfF:aAFf:
		arguments: (Array with: geoRefFrame rFfF copy with: geoRefFrame aAFf copy).
	^aMemento</body>

<body package="xCAD" selector="rDoriginPx">rDoriginPx
	| geo |
	geo := self metaObject.
	^geo refFrame rDoriginPx</body>

<body package="xCAD" selector="rotateHandle">rotateHandle
	| rotateHandle |
	rotateHandle := CADTrackHandle on: self at: #rDx1y0Px.
	rotateHandle hotSpot: [:handle | handle origin].
	rotateHandle setSense: nil
		change: 
			[:cadRect :frozenCadRect :rDx1y0Px :rDfirstPx :rDoldPx :rDnewPx | 
			| geoRect interface sketchRefFrame rSendS rSorgS rOrgEndS theta |
			geoRect := cadRect metaObject.
			interface := cadRect interface.
			sketchRefFrame := geoRect refFrame refFrame.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDx1y0Px + rDnewPx - rDfirstPx).
			rSorgS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: cadRect rDoriginPx).
			rOrgEndS := rSendS - rSorgS.
			theta := Double arcTan0to2piY: (rOrgEndS at: 2)
						overX: (rOrgEndS at: 1).
			geoRect theta: theta].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'move rotate position'.
	^rotateHandle</body>

<body package="xCAD" selector="rotateHandle1">rotateHandle1
	| rotateHandle |
	rotateHandle := CADTrackHandle on: self at: #rDoriginPx.
	rotateHandle hotSpot: [:handle | handle owner rDx1y0Px].
	rotateHandle setSense: nil
		change: 
			[:cadRect :frozenCadRect :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| geoRect interface sketchRefFrame rSendS rSminS rMinEndS theta |
			geoRect := cadRect metaObject.
			interface := cadRect interface.
			sketchRefFrame := geoRect refFrame refFrame.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: frozenCadRect rDx1y0Px + rDnewPx - rDfirstPx).
			rSminS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoriginPx).
			rMinEndS := rSendS - rSminS.
			theta := Double arcTan0to2piY: (rMinEndS at: 2)
						overX: (rMinEndS at: 1).
			geoRect theta: theta].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'move rotate position'.
	^rotateHandle</body>

<body package="xCAD" selector="standardMenu">standardMenu
	^self class standardMenu</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineGO</class-id> <category>calc</category>

<body package="xCAD" selector="basicUpdateProjection1:">basicUpdateProjection1: projectionFrame 
	| geoPolyline geoPoints cadPoints |
	geoPolyline := self metaObject.
	geoPoints := geoPolyline rOpointsO.
	cadPoints := geoPoints collect: [:geoPoint | projectionFrame rDpPxfromrOpO: geoPoint].
	points := cadPoints</body>

<body package="xCAD" selector="basicUpdateProjection:">basicUpdateProjection: projectionFrame 
	| geoPolyline geoPoints cadPoints |
	geoPolyline := self metaObject.
	(geoPolyline container isFace not or: [(geoPolyline refFrame
			axis: 3
			dotFrame: projectionFrame
			axis: 3)
			&lt; 0.0d])
		ifTrue: 
			[geoPoints := geoPolyline rOpointsO.
			cadPoints := geoPoints collect: [:geoPoint | projectionFrame rDpPxfromrOpO: geoPoint].
			points := cadPoints]
		ifFalse: [points := nil]</body>

<body package="xCAD" selector="checkClosed">checkClosed
	points notNil ifTrue: [super checkClosed]</body>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	((self displayBox containsPoint: rDpD)
		and: [self loopContainsPoint: rDpD])
		ifTrue: [set add: self]</body>

<body package="xCAD" selector="loopContainsPoint:">loopContainsPoint: rDpD 
	"
	Point is inside when there are odd number of edge intersections with positive x infinite ray from 
	point. Loop is projected loop. Interval ij is [)."

	| isInside xDpD yDpD |
	isInside := false.
	xDpD := rDpD x.
	yDpD := rDpD y.
	1 to: points size - 1
		do: 
			[:i | 
			| xyi xyj xi yi xj yj |
			xyi := points at: i.
			xyj := points at: i + 1.
			xi := xyi x.
			yi := xyi y.
			xj := xyj x.
			yj := xyj y.
			(((yi &lt;= yDpD and: [yDpD &lt; yj])
				or: [yj &lt;= yDpD and: [yDpD &lt; yi]])
				and: [xDpD &lt; (yDpD - yi * (xj - xi) / (yj - yi) + xi)])
				ifTrue: [isInside := isInside not]].
	^isInside</body>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	self basicUpdateProjection: projectionFrame.
	self displayWith: aPen</body>

<body package="xCAD" selector="quietlyRecalculateBoundingBox">quietlyRecalculateBoundingBox
	points isNil
		ifTrue: 
			[origin := 10000 @ 10000.
			extent := -20000 @ -20000]
		ifFalse: [super quietlyRecalculateBoundingBox]</body>

<body package="xCAD" selector="quietlyRecalculateBoundingBox1">quietlyRecalculateBoundingBox1
	points isNil
		ifTrue: 
			[origin := 0 @ 0.
			extent := 0 @ 0]
		ifFalse: [super quietlyRecalculateBoundingBox]</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	self basicUpdateProjection: projectionFrame.
	self quietlyRecalculateBoundingBox.
	self checkClosed</body>

<body package="xCAD" selector="recalculateBoundingBox">recalculateBoundingBox
	self quietlyRecalculateBoundingBox.
	self triggerEvent: #damaged</body>

<body package="xCAD" selector="updateFromGEO">updateFromGEO
	self damageDuring: [self updateProjection: self interface projectionFrame]</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	self basicUpdateProjection: projectionFrame.
	self recalculateBoundingBox.
	self checkClosed</body>
</methods>

<methods>
<class-id>StCAD.CADPolylineGO</class-id> <category>display</category>

<body package="xCAD" selector="displayWith:">displayWith: aPen 
	points notNil ifTrue: [super displayWith: aPen]</body>
</methods>


<methods>
<class-id>StCAD.CADRectangleGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying1:">createNotifying1: anInterface 
	| points rDstartD cadGO cursorLine sketch rSstartS rSendS aGEO sketchGO |
	points := Array new: 5.
	rDstartD := anInterface cursorPoint.
	points atAllPut: rDstartD.
	cadGO := self withPoints: points.
	cursorLine := anInterface projectorAt: rDstartD.
	sketch := anInterface activeSketch.
	rSstartS := rSendS := sketch refFrame xyPlaneIntersectLine: cursorLine.
	aGEO := GEORectangle minCorner: rSstartS maxCorner: rSendS.
	sketch addGraphic: aGEO.
	anInterface bindGEO: aGEO toCAD: cadGO.
	sketchGO := sketch cadObject.
	sketchGO add: cadGO.
	sketchGO resetVisibleArea.
	cadGO when: #damaged do: [cadGO container visibleAreaMergeWith: cadGO displayBox].
	cadGO growNotifying: anInterface.
	^cadGO</body>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| points rDstartD cadGO cursorLine sketch rSstartS rSendS aGEO |
	points := Array new: 5.
	rDstartD := anInterface cursorPoint.
	points atAllPut: rDstartD.
	cadGO := self withPoints: points.
	cursorLine := anInterface projectorAt: rDstartD.
	sketch := anInterface activeSketch.
	rSstartS := rSendS := sketch refFrame xyPlaneIntersectLine: cursorLine.
	aGEO := GEORectangle minCorner: rSstartS maxCorner: rSendS.
	sketch addGraphic: aGEO.
	cadGO geoObject: aGEO.
	cadGO growNotifying: anInterface.
	^cadGO</body>

<body package="xCAD" selector="creationTool">creationTool
	^CADCreationTool
		icon: (GFTool stockIconFor: 'Rectangle')
		cursor: self gfCursorClass crossHair
		class: self
		name: 'Rectangle'</body>
</methods>


<methods>
<class-id>StCAD.CADRectangleGO</class-id> <category>all</category>

<body package="xCAD" selector="bottomRight">bottomRight
	^points at: 2</body>

<body package="xCAD" selector="growNotifying:">growNotifying: anInterface 
	"Used in the creation of the receiver"

	| aHandle |
	aHandle := self growHandle.
	aHandle mementoType: nil.
	anInterface addHandle: aHandle.
	self class gfCursorClass crossHair change.
	aHandle invoke: anInterface.
	self class gfCursorClass normal change.
	anInterface removeHandle: aHandle</body>

<body package="xCAD" selector="maxCorner">maxCorner
	^points at: 3</body>

<body package="xCAD" selector="minCorner">minCorner
	^points at: 1</body>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADRectangleDialog openOn: self metaObject</body>

<body package="xCAD" selector="rDx1y0Px">rDx1y0Px
	^points at: 2</body>
</methods>

<methods>
<class-id>StCAD.CADRectangleGO</class-id> <category>handles</category>

<body package="xCAD" selector="defaultHandles">defaultHandles
	^Array
		with: self minCornerHandle
		with: self maxCornerHandle
		with: self rotateHandle</body>

<body package="xCAD" selector="growHandle">growHandle
	^self maxCornerHandle</body>

<body package="xCAD" selector="maxCornerHandle">maxCornerHandle
	| maxCornerHandle |
	maxCornerHandle := CADTrackHandle on: self at: #maxCorner.
	maxCornerHandle hotSpot: [:handle | handle origin].
	maxCornerHandle setSense: nil
		change: 
			[:cadRect :frozenCadRect :rDoriginD :rDfirstD :rDoldD :rDnewD | 
			| geoRect interface sketchRefFrame rSendS |
			geoRect := cadRect metaObject.
			interface := cadRect interface.
			sketchRefFrame := geoRect refFrame refFrame.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoriginD + rDnewD - rDfirstD).
			geoRect maxCorner: rSendS].
	maxCornerHandle mementoType: #positionMemento.
	maxCornerHandle description: 'move maxCorner position'.
	^maxCornerHandle</body>

<body package="xCAD" selector="minCornerHandle">minCornerHandle
	| minCornerHandle |
	minCornerHandle := CADTrackHandle on: self at: #minCorner.
	minCornerHandle hotSpot: [:handle | handle origin].
	minCornerHandle setSense: nil
		change: 
			[:cadRect :frozenCadRect :rDoriginD :rDfirstD :rDoldD :rDnewD | 
			| geoRect interface sketchRefFrame rSendS |
			geoRect := cadRect metaObject.
			interface := cadRect interface.
			sketchRefFrame := geoRect refFrame refFrame.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoriginD + rDnewD - rDfirstD).
			geoRect minCorner: rSendS].
	minCornerHandle mementoType: #positionMemento.
	minCornerHandle description: 'move minCorner position'.
	^minCornerHandle</body>
</methods>


<methods>
<class-id>StCAD.DXFPolylineGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="metaClass">metaClass
	^DXFPolyline</body>
</methods>


<methods>
<class-id>StCAD.DXFPolylineGO</class-id> <category>calc</category>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	"Do nothing."

	</body>
</methods>

<methods>
<class-id>StCAD.DXFPolylineGO</class-id> <category>debug</category>

<body package="xCAD" selector="color:">color: aColorValue 
	"Copyright (C) 1993-1995 Polymorphic Software, Inc.  All Rights Reserved"

	"Set the path color of the receiver"

	color := aColorValue</body>
</methods>

<methods>
<class-id>StCAD.DXFPolylineGO</class-id> <category>accessing</category>

<body package="xCAD" selector="geoObject:">geoObject: geoObject 
	super geoObject: geoObject.
	self color: geoObject aColor</body>
</methods>

<methods>
<class-id>StCAD.DXFPolylineGO</class-id> <category>displaying</category>

<body package="xCAD" selector="displayWith:">displayWith: aPen 
	| cFlag |
	cFlag := self metaObject cFlag.
	cFlag ifNil: [super displayWith: aPen]
		ifNotNil: 
			[(cFlag detect: [:aFlag | aFlag == false] ifNone: nil) 
				ifNil: [super displayWith: aPen]
				ifNotNil: 
					[1 to: cFlag size
						do: 
							[:i | 
							(cFlag at: i) 
								ifTrue: 
									[aPen 
										setStyle: lineStyle
										color: color
										width: self width.
									[aPen displayLineFrom: (points at: i) to: (points at: i + 1)] on: Error
										do: 
											[:ex | 
											ex messageText = 'a primitive has failed' 
												ifTrue: [ex return]
												ifFalse: [ex pass]]]]]]</body>
</methods>


<methods>
<class-id>StCAD.CADEllipseGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying1:">createNotifying1: anInterface 
	| points rDstartD cadGO cursorLine sketch rSstartS rSendS aGEO sketchGO |
	points := Array new: 5.
	rDstartD := anInterface cursorPoint.
	points atAllPut: rDstartD.
	cadGO := self withPoints: points.
	cursorLine := anInterface projectorAt: rDstartD.
	sketch := anInterface activeSketch.
	rSstartS := rSendS := sketch refFrame xyPlaneIntersectLine: cursorLine.
	aGEO := GEOEllipse
				origin: rSstartS
				xRadius: 0.0d
				yRadius: 0.0d.
	sketch addGraphic: aGEO.
	anInterface bindGEO: aGEO toCAD: cadGO.
	sketchGO := sketch cadObject.
	sketchGO add: cadGO.
	sketchGO resetVisibleArea.
	cadGO when: #damaged do: [cadGO container visibleAreaMergeWith: cadGO displayBox].
	cadGO growNotifying: anInterface.
	^cadGO</body>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| points rDstartD cadGO cursorLine sketch rSstartS aGEO |
	points := Array new: 5.
	rDstartD := anInterface cursorPoint.
	points atAllPut: rDstartD.
	cadGO := self withPoints: points.
	cursorLine := anInterface projectorAt: rDstartD.
	sketch := anInterface activeSketch.
	rSstartS := sketch refFrame xyPlaneIntersectLine: cursorLine.
	aGEO := self geoClass
				origin: rSstartS
				xRadius: 0.0d
				yRadius: 0.0d.
	sketch addGraphic: aGEO.
	cadGO geoObject: aGEO.
	cadGO growNotifying: anInterface.
	^cadGO</body>

<body package="xCAD" selector="creationTool">creationTool
	^CADCreationTool
		icon: (GFTool stockIconFor: 'Ellipse')
		cursor: self gfCursorClass crossHair
		class: self
		name: 'Ellipse'</body>

<body package="xCAD" selector="geoClass">geoClass
	^StCAD.StGeo.GEOEllipse</body>
</methods>


<methods>
<class-id>StCAD.CADEllipseGO</class-id> <category>all</category>

<body package="xCAD" selector="defaultHandles">defaultHandles
	^Array
		with: self rDoriginPxHandle
		with: self rDx1y1PxHandle
		with: self rotateHandle</body>

<body package="xCAD" selector="growHandle">growHandle
	^self rDx1y1PxHandle</body>

<body package="xCAD" selector="growNotifying:">growNotifying: anInterface 
	"Used in the creation of the receiver"

	| aHandle |
	aHandle := self growHandle.
	aHandle mementoType: nil.
	anInterface addHandle: aHandle.
	self class gfCursorClass crossHair change.
	aHandle invoke: anInterface.
	self class gfCursorClass normal change.
	anInterface removeHandle: aHandle</body>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADEllipseDialog openOn: self metaObject</body>

<body package="xCAD" selector="rDoriginPxHandle">rDoriginPxHandle
	| rDoriginPxHandle |
	rDoriginPxHandle := CADTrackHandle on: self at: #rDoriginPx.
	rDoriginPxHandle hotSpot: [:handle | handle origin].
	rDoriginPxHandle setSense: nil
		change: 
			[:cadEllipse :frozenCadEllipse :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| geoEllipse interface sketchRefFrame rSendS |
			geoEllipse := cadEllipse metaObject.
			interface := cadEllipse interface.
			sketchRefFrame := geoEllipse refFrame refFrame.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoriginPx + rDnewPx - rDfirstPx).
			geoEllipse origin: rSendS].
	rDoriginPxHandle mementoType: #positionMemento.
	rDoriginPxHandle description: 'move origin position'.
	^rDoriginPxHandle</body>

<body package="xCAD" selector="rDx1y0Px">rDx1y0Px
	^points at: 1</body>

<body package="xCAD" selector="rDx1y1Px">rDx1y1Px
	| geoEllipse x1y1 rOx1y1O |
	geoEllipse := self metaObject.
	x1y1 := StMFullColumn
				with: geoEllipse xRadius
				with: geoEllipse yRadius
				with: 0.0d.
	rOx1y1O := geoEllipse refFrame rOpOfromrfpf: x1y1.
	^self interface projectionFrame rDpPxfromrOpO: rOx1y1O</body>

<body package="xCAD" selector="rDx1y1PxHandle">rDx1y1PxHandle
	| rDx1y1PxHandle |
	rDx1y1PxHandle := CADTrackHandle on: self at: #rDx1y1Px.
	rDx1y1PxHandle hotSpot: [:handle | handle origin].
	rDx1y1PxHandle setSense: nil
		change: 
			[:cadEllipse :frozenCadEllipse :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| geoEllipse interface geoEllipseRefFrame rGendG |
			geoEllipse := cadEllipse metaObject.
			interface := cadEllipse interface.
			geoEllipseRefFrame := geoEllipse refFrame.
			rGendG := geoEllipseRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoriginPx + rDnewPx - rDfirstPx).
			geoEllipse xRadius: (rGendG at: 1)
				yRadius: (rGendG at: 2)].
	rDx1y1PxHandle mementoType: #positionMemento.
	rDx1y1PxHandle description: 'move maxCorner position'.
	^rDx1y1PxHandle</body>
</methods>


<methods>
<class-id>StCAD.CADDrawing</class-id> <category>accessing</category>

<body package="xCAD" selector="cornerToOriginOffset">cornerToOriginOffset
	^visibleArea origin negated</body>

<body package="xCAD" selector="damage:during:">damage: aGO during: aBlock 
	"Damage aGO during the evaluation of aBlock"

	| newGORect scrollArea oldScrollArea |
	aGO willDamage.
	aBlock value.
	newGORect := aGO damaged.
	scrollArea := self drawingRect.
	oldScrollArea := scrollArea copy.
	scrollArea quadrupleToContain: newGORect.
	(oldScrollArea origin = scrollArea origin and: [oldScrollArea corner = scrollArea corner])
		ifFalse: 
			["ScrollArea has expanded."
			self drawingRect: scrollArea.
			coordSystem setOrigin: scrollArea origin negated.
			coordSystem scale: 1 @ 1.
			coordSystem extent: scrollArea extent.	"Do not change view point, but scrollbars will be updated."
			self interface scrollTopCorner: 0 @ 0]</body>

<body package="xCAD" selector="damageAll">damageAll
	self damageRegion: self drawingRect</body>

<body package="xCAD" selector="drawingRect">drawingRect
	^visibleArea</body>

<body package="xCAD" selector="drawingRect:">drawingRect: aRect 
	visibleArea := aRect</body>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	graphicObjects do: [:aGO | aGO graphicsIntersecting: rDpD collectIn: set]</body>

<body package="xCAD" selector="initialize">initialize
	"Read documentation in CADApp"

	| basicLengthInPixel |
	showVisibleArea := false.
	visibleAreaLineColor := self class defaultLineColor.
	basicLengthInPixel := 800.
	visibleArea := basicLengthInPixel negated @ basicLengthInPixel negated corner: basicLengthInPixel @ basicLengthInPixel.
	coordSystem := CADCoordinateControl new.
	coordSystem drawing: self.
	coordSystem setOrigin: visibleArea origin negated.
	coordSystem scale: 1 @ 1.
	coordSystem extent: visibleArea extent.
	graphicObjects := SortedCollection new.
	displayGrid := false.
	gridColor := Color black</body>

<body package="xCAD" selector="installInInterface:">installInInterface: cadInterface 
	cadInterface projectWorldFrame</body>

<body package="xCAD" selector="preferredBounds">preferredBounds
	^self drawingRect</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	graphicObjects do: [:cadGO | cadGO quietlyUpdateProjection: projectionFrame]</body>

<body package="xCAD" selector="rSDPx">rSDPx
	^visibleArea origin negated</body>

<body package="xCAD" selector="rTopLeftOfDrawingToDrawingOriginInPixels">rTopLeftOfDrawingToDrawingOriginInPixels
	^visibleArea origin negated</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	graphicObjects do: [:cadGO | cadGO updateProjection: projectionFrame]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawing</class-id> <category>display</category>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	graphicObjects do: [:each | each projectOn: projectionFrame animateWith: aPen]</body>
</methods>


<methods>
<class-id>Polymorphic.GFLineGO</class-id> <category>CAD</category>

<body package="xCAD" selector="displayWith:">displayWith: aPen 
	"Modified by askoh.com to handle primitive failures."
	"The central display routine. Display the image of the receiver, 
	using aPen. The receiver should make no assumptions 
	regarding 
	the state of the pen, and is not responsible for resetting the pen 
	to the previous state. 
	"

	
	[super displayWith: aPen.
	aPen displayLineFrom: self lineStart to: self lineStop]
		on: Error do: [:ex | ex messageText = 'a primitive has failed'
			ifTrue: [ex return]
			ifFalse: [ex pass]]</body>
</methods>


<methods>
<class-id>StCAD.CADDependentLineGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| markerIGO ijHandle |
	markerIGO := anInterface markerGOat: anInterface cursorPoint.
	^markerIGO notNil
		ifTrue: 
			[ijHandle := self ijHandleOn: markerIGO.
			ijHandle mementoType: nil.
			anInterface addHandle: ijHandle.
			self class gfCursorClass crossHair change.
			ijHandle invoke: anInterface.
			self class gfCursorClass normal change.
			anInterface removeHandle: ijHandle.
			ijHandle cadConnection]
		ifFalse: 
			[self issueWarning: anInterface.
			nil]</body>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	self subclassResponsibility</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO class</class-id> <category>handle</category>

<body package="xCAD" selector="ijHandleOn:">ijHandleOn: markerIGO 
	| ijHandle |
	ijHandle := CADConnectionHandle on: markerIGO at: #rDoriginPx.
	ijHandle
		setFindTargetAction: 
			[:interface :point | 
			| markerGO |
			markerGO := interface markerGOat: point.
			(markerGO isNil or: [markerGO == markerIGO or: [markerGO container == markerIGO container]])
				ifTrue: [nil]
				ifFalse: [markerGO]].
	ijHandle setTargetPositionAction: [:toGO | toGO rDoriginPx].
	ijHandle setLocatorGenerationAction: [:toGO :point | GFLocator on: toGO at: #rDoriginPx].
	ijHandle
		setConnectAction: 
			[:startLocator :stopLocator | 
			| markerI markerJ interface assembly ijName geoIJ |
			markerI := startLocator receiver metaObject.
			markerJ := stopLocator receiver metaObject.
			interface := markerI interface.
			assembly := (markerI fullpath size &lt;= markerJ fullpath size
						ifTrue: [markerI]
						ifFalse: [markerJ]) assembly.
			ijName := self askInterface: interface promptUserForNameIn: assembly.
			ijName isEmpty not
				ifTrue: 
					[| cadIJ |
					geoIJ := self geoClass markerI: markerI markerJ: markerJ.
					geoIJ name: ijName.
					self askAssembly: assembly add: geoIJ.
					cadIJ := interface createUpdateSelectGOfor: geoIJ.
					cadIJ promptForFunction.
					cadIJ]].
	ijHandle setConnectedAction: [:connectionGO :toGO | connectionGO interface soleSelection: connectionGO metaObject].
	^ijHandle</body>
</methods>


<methods>
<class-id>StCAD.CADDependentLineGO</class-id> <category>handles</category>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| rDID rDJD rIJD |
	rDID := startConstraint locator receiver rDoriginPx.
	rDJD := stopConstraint locator receiver rDoriginPx.
	rIJD := rDJD - rDID.
	^rIJD r &lt; 5
		ifTrue: [Array with: self handleLabel]
		ifFalse: [Array
				with: self handleI
				with: self handleJ
				with: self handleLabel]</body>

<body package="xCAD" selector="handleI">handleI
	| handle |
	handle := GFHandle on: self at: #handleIposition.
	handle displayImage: (GFTextGO text: 'i').
	^handle</body>

<body package="xCAD" selector="handleIposition">handleIposition
	| rDID rDJD rIJD theta dx dy |
	rDID := startConstraint locator receiver rDoriginPx.
	rDJD := stopConstraint locator receiver rDoriginPx.
	rIJD := rDJD - rDID.
	theta := rIJD theta.
	dx := (4 * theta cos) rounded.
	dy := (4 * theta sin) rounded.
	^rDID - (dx @ dy)</body>

<body package="xCAD" selector="handleJ">handleJ
	| handle |
	handle := GFHandle on: self at: #handleJposition.
	handle displayImage: (GFTextGO text: 'j').
	^handle</body>

<body package="xCAD" selector="handleJposition">handleJposition
	| rDID rDJD rIJD theta dx dy |
	rDID := startConstraint locator receiver rDoriginPx.
	rDJD := stopConstraint locator receiver rDoriginPx.
	rIJD := rDJD - rDID.
	theta := rIJD theta.
	dx := (4 * theta cos) rounded.
	dy := (4 * theta sin) rounded.
	^rDJD + (dx @ dy)</body>

<body package="xCAD" selector="handleLabel:">handleLabel: string 
	| handle |
	handle := GFHandle on: self at: #center.
	handle displayImage: (GFTextGO text: string).
	handle releaseAction: [self promptForFunction].
	^handle</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO</class-id> <category>releasing</category>

<body package="xCAD" selector="release">release
	| interface |
	interface := self interface.
	interface unbindGEO: self metaObject fromCAD: self.
	container remove: self.
	interface removeAllActionsWithReceiver: self.
	container removeAllActionsWithReceiver: self.
	super release</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="aTreeViewPopupMenu">aTreeViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addItemLabel: 'Rename'
		value: [interface treeView controller inplaceEdit].
	answerMenu addLine.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="cadPlot">cadPlot
	self interface cadApp openPlotOn: self metaObject withSpec: #windowSpec</body>

<body package="xCAD" selector="dimension">dimension
	^1</body>

<body package="xCAD" selector="geoObject:">geoObject: geoObject 
	"Trigger #release to remove old cadGO from geoObject."

	| interface markerIGO markerJGO markerIGOLocator markerJGOLocator |
	geoObject triggerEvent: #release.
	interface := geoObject interface.
	interface bindGEO: geoObject toCAD: self.
	geoObject container cadObject add: self.
	self when: #damaged do: [self container visibleAreaMergeWith: self displayBox].
	markerIGO := geoObject aMarkerI cadObject.
	markerIGO isNil
		ifTrue: 
			[markerIGO := interface createGOfor: geoObject aMarkerI.
			markerIGO updateProjection: interface projectionFrame].
	markerJGO := geoObject aMarkerJ cadObject.
	markerJGO isNil
		ifTrue: 
			[markerJGO := interface createGOfor: geoObject aMarkerJ.
			markerJGO updateProjection: interface projectionFrame].
	markerIGOLocator := GFLocator on: markerIGO at: #rDoriginPx.
	markerJGOLocator := GFLocator on: markerJGO at: #rDoriginPx.
	self start: markerIGOLocator asPoint stop: markerJGOLocator asPoint.
	self setStartConstraint: (GFPositionConstraint
			location: markerIGOLocator
			receiver: self
			sending: #constrainStartPoint:).
	self setStopConstraint: (GFPositionConstraint
			location: markerJGOLocator
			receiver: self
			sending: #constrainStopPoint:).
	markerIGO when: #damaged evaluate: self startConstraint.
	markerJGO when: #damaged evaluate: self stopConstraint</body>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	| data depth |
	(((start rectangleWith: stop)
		expandByScalar: 4)
		containsPoint: rDpD)
		ifTrue: 
			[data := self metaObject dataIntersectLine: (self interface projectorAt: rDpD)
						tolerance: self metrePerPixel * 4.
			(data at: 1)
				ifTrue: 
					[depth := data at: 3.
					set add: self -&gt; depth]]</body>

<body package="xCAD" selector="metrePerPixel">metrePerPixel
	^self interface metrePerPixel</body>

<body package="xCAD" selector="promptForFunction">promptForFunction
	"Do nothing."</body>

<body package="xCAD" selector="standardMenu">standardMenu
	^self class standardMenu</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO</class-id> <category>display</category>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	startConstraint evaluate.
	stopConstraint evaluate.
	self displayWith: aPen</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	startConstraint evaluate.
	stopConstraint evaluate</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	self damaged</body>
</methods>

<methods>
<class-id>StCAD.CADDependentLineGO</class-id> <category>error handling</category>

<body package="xCAD" selector="doesNotUnderstand:">doesNotUnderstand: aMessage 
	^self metaObject perform: aMessage selector withArguments: aMessage arguments</body>
</methods>


<methods>
<class-id>StCAD.CADMotionGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="askAssembly:add:">askAssembly: assembly add: geoIJ 
	assembly addMotion: geoIJ</body>

<body package="xCAD" selector="askInterface:promptUserForNameIn:">askInterface: interface promptUserForNameIn: assembly 
	^interface promptUserForMotionNameIn: assembly</body>
</methods>

<methods>
<class-id>StCAD.CADMotionGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADLineGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| rDstartD rDendD cadGO cursorLine sketch rSstartS rSendS aGEO |
	rDstartD := rDendD := anInterface cursorPoint.
	cadGO := self start: rDstartD stop: rDendD.
	cursorLine := anInterface projectorAt: rDstartD.
	sketch := anInterface activeSketch.
	rSstartS := rSendS := sketch refFrame xyPlaneIntersectLine: cursorLine.
	aGEO := GEOLine start: rSstartS end: rSendS.
	sketch addGraphic: aGEO.
	anInterface bindGEO: aGEO toCAD: cadGO.
	anInterface drawing add: cadGO.
	cadGO growNotifying: anInterface.
	anInterface drawing remove: cadGO.
	^cadGO</body>
</methods>


<methods>
<class-id>StCAD.CADLineGO</class-id> <category>calc</category>

<body package="xCAD" selector="growNotifying:">growNotifying: anInterface 
	"Used in the creation of the receiver"

	| aHandle |
	aHandle := self stopHandle.
	aHandle mementoType: nil.
	anInterface addHandle: aHandle.
	self class gfCursorClass crossHair change.
	aHandle invoke: anInterface.
	self class gfCursorClass normal change.
	anInterface removeHandle: aHandle</body>

<body package="xCAD" selector="positionMemento">positionMemento
	| aMemento aGEOLine |
	aMemento := GFMemento originator: self.
	aGEOLine := self metaObject.
	aMemento
		addActionReceiver: aGEOLine
		selector: #start:end:
		with: aGEOLine startPoint copy
		with: aGEOLine endPoint copy.
	^aMemento</body>

<body package="xCAD" selector="updateFromGEO">updateFromGEO
	self damageDuring: [self updateProjection: self interface projectionFrame]</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	| geoLine rDstartD rDstopD |
	geoLine := self metaObject.
	rDstartD := projectionFrame rDpPxfromrOpO: geoLine rOstartO.
	rDstopD := projectionFrame rDpPxfromrOpO: geoLine rOendO.
	self start: rDstartD stop: rDstopD</body>
</methods>

<methods>
<class-id>StCAD.CADLineGO</class-id> <category>handles</category>

<body package="xCAD" selector="defaultHandles">defaultHandles
	^Array with: self startHandle with: self stopHandle</body>

<body package="xCAD" selector="defaultPositionHandle">defaultPositionHandle
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle1">defaultPositionHandle1
	"This is repeated for each CADGO for the time being."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| geo interface sketchRefFrame rSoldS rSnewS |
			geo := selection metaObject.
			interface := selection interface.
			sketchRefFrame := geo refFrame container.
			rSoldS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			rSnewS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			geo translateSelfBy: rSnewS - rSoldS].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle2">defaultPositionHandle2
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="startHandle">startHandle
	| startHandle |
	startHandle := CADTrackHandle on: self at: #startPoint.
	startHandle hotSpot: [:handle | handle origin].
	startHandle setSense: nil
		change: 
			[:cadLine :frozenCadLine :rDoriginD :rDfirstD :rDoldD :rDnewD | 
			| geoLine interface sketchRefFrame rSstartS |
			geoLine := cadLine metaObject.
			interface := cadLine interface.
			sketchRefFrame := geoLine refFrame container.
			rSstartS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			geoLine start: rSstartS].
	startHandle mementoType: #positionMemento.
	startHandle description: 'move start position'.
	^startHandle</body>

<body package="xCAD" selector="stopHandle">stopHandle
	| stopHandle |
	stopHandle := CADTrackHandle on: self at: #stopPoint.
	stopHandle hotSpot: [:handle | handle origin].
	stopHandle setSense: nil
		change: 
			[:cadLine :frozenCadLine :rDoriginD :rDfirstD :rDoldD :rDnewD | 
			| geoLine interface sketchRefFrame rSendS |
			geoLine := cadLine metaObject.
			interface := cadLine interface.
			sketchRefFrame := geoLine refFrame container.
			rSendS := sketchRefFrame xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			geoLine end: rSendS].
	stopHandle mementoType: #positionMemento.
	stopHandle description: 'move stop position'.
	^stopHandle</body>
</methods>

<methods>
<class-id>StCAD.CADLineGO</class-id> <category>initialize-release</category>

<body package="xCAD" selector="release">release
	| interface |
	interface := self interface.
	interface unbindGEO: self metaObject fromCAD: self.
	container remove: self.
	interface removeAllActionsWithReceiver: self.
	container removeAllActionsWithReceiver: self.
	super release</body>
</methods>

<methods>
<class-id>StCAD.CADLineGO</class-id> <category>copying</category>

<body package="xCAD" selector="frozenCopy">frozenCopy
	"Used in handle tracking."

	^self copy</body>
</methods>


<methods>
<class-id>StCAD.CADMotionOnJointGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| cadJoint |
	cadJoint := self findJointIn: anInterface.
	^cadJoint notNil 
		ifTrue: 
			[| markerI markerJ interface assembly motionName geoMotion |
			markerI := cadJoint startObject metaObject.
			markerJ := cadJoint stopObject metaObject.
			interface := markerI interface.
			assembly := interface geoRootItem.
			motionName := interface promptUserForMotionNameIn: assembly.
			motionName isEmpty not 
				ifTrue: 
					[| cadMotion |
					geoMotion := self geoClass markerI: markerI markerJ: markerJ.
					geoMotion name: motionName.
					assembly addMotion: geoMotion.
					cadMotion := interface createUpdateSelectGOfor: geoMotion.
					cadMotion promptForFunction.
					cadMotion]
				ifFalse: 
					[self issueWarning: anInterface.
					nil]]
		ifFalse: 
			[self issueWarning: anInterface.
			nil]</body>
</methods>


<methods>
<class-id>StCAD.CADTranslationalMotionGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="findJointIn:">findJointIn: anInterface 
	^anInterface zTranslationalJointAt: anInterface cursorPoint</body>

<body package="xCAD" selector="issueWarning:">issueWarning: interface 
	(Dialog confirm: 'Select a Translational or Cylindrical joint.\Do you wish to cancel the Motion Tool?' withCRs)
		ifTrue: [interface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADTranslationalMotionGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOTranslationalMotion</body>
</methods>


<methods>
<class-id>StCAD.CADTranslationalMotionGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'tmo'</body>
</methods>

<methods>
<class-id>StCAD.CADTranslationalMotionGO</class-id> <category>all</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	TranslationZDialog openOn: self</body>
</methods>

<methods>
<class-id>StCAD.CADTranslationalMotionGO</class-id> <category>accessing</category>

<body package="xCAD" selector="zIJ">zIJ
	| cadUnits zIJ geoTime zIJ1 set |
	cadUnits := self cadUnits.
	zIJ := self metaObject zIJ.
	^zIJ isNil
		ifTrue: [StCAD.StMath.BasicUserFunction
				with: ''
				myUnit: cadUnits length
				units: cadUnits]
		ifFalse: [zIJ isUserFunction
				ifTrue: [zIJ]
				ifFalse: 
					["For backward compatibility"
					geoTime := self geoTime.
					zIJ1 := (zIJ substitute: geoTime with: geoTime / cadUnits time)
								/ cadUnits length.
					set := Set new.
					set add: geoTime.
					zIJ1 := zIJ1 expandUntil: set.
					zIJ1 := zIJ1 simplifyUntil: set.
					StCAD.StMath.BasicUserFunction
						with: zIJ1 cadString
						myUnit: cadUnits length
						units: cadUnits]]</body>
</methods>


<methods>
<class-id>StCAD.CADGeneralMotionGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	(Dialog 
		confirm: 'Select a marker and drag to connect to another marker.\Do you wish to cancel the GeneralMotion Tool?' 
				withCRs) 
			ifTrue: [anInterface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADGeneralMotionGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^StCAD.StGeo.GEOGeneralMotion</body>
</methods>


<methods>
<class-id>StCAD.CADGeneralMotionGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'gmo'</body>
</methods>

<methods>
<class-id>StCAD.CADGeneralMotionGO</class-id> <category>accessing</category>

<body package="xCAD" selector="angleIJJ">angleIJJ
	| cadUnits angleIJJ |
	cadUnits := self cadUnits.
	angleIJJ := self metaObject angleIJJ.
	^angleIJJ collect: 
			[:angleIJJi | 
			angleIJJi isNil 
				ifTrue: 
					[StCAD.StMath.BasicUserFunction 
						with: ''
						myUnit: cadUnits length
						units: cadUnits]
				ifFalse: [angleIJJi]]</body>

<body package="xCAD" selector="promptForFunction">promptForFunction
	GeneralMotionDialog openOn: self</body>

<body package="xCAD" selector="rIJI">rIJI
	| cadUnits rIJI |
	cadUnits := self cadUnits.
	rIJI := self metaObject rIJI.
	^rIJI collect: 
			[:rIJIi | 
			rIJIi isNil 
				ifTrue: 
					[StCAD.StMath.BasicUserFunction 
						with: ''
						myUnit: cadUnits length
						units: cadUnits]
				ifFalse: [rIJIi]]</body>

<body package="xCAD" selector="rotOrder">rotOrder
	| rotOrder rotOrderi |
	rotOrder := self metaObject rotOrder.
	^rotOrder isNil 
		ifTrue: 
			[Array 
				with: 1
				with: 2
				with: 3]
		ifFalse: 
			[1 to: 3
				do: 
					[:i | 
					rotOrderi := rotOrder at: i.
					rotOrderi isNil ifTrue: [rotOrder at: i put: i]].
			rotOrder]</body>
</methods>


<methods>
<class-id>StCAD.CADKineIJGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	(Dialog confirm: 'Select a marker and drag to connect to another marker.\Do you wish to cancel the KinematicIJ Tool?' withCRs)
		ifTrue: [anInterface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADKineIJGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="askAssembly:add:">askAssembly: assembly add: geoIJ 
	assembly addKineIJ: geoIJ</body>

<body package="xCAD" selector="askInterface:promptUserForNameIn:">askInterface: interface promptUserForNameIn: assembly 
	^interface promptUserForKineIJNameIn: assembly</body>

<body package="xCAD" selector="geoClass">geoClass
	^GEOKineIJ</body>
</methods>

<methods>
<class-id>StCAD.CADKineIJGO class</class-id> <category>handle</category>

<body package="xCAD" selector="ijHandleOn:">ijHandleOn: markerIGO 
	| ijHandle |
	ijHandle := CADConnectionHandle on: markerIGO at: #rDoriginPx.
	ijHandle setFindTargetAction: 
			[:interface :point | 
			| markerGO |
			markerGO := interface markerGOat: point.
			(markerGO isNil or: [markerGO == markerIGO]) 
				ifTrue: [nil]
				ifFalse: [markerGO]].
	ijHandle setTargetPositionAction: [:toGO | toGO rDoriginPx].
	ijHandle 
		setLocatorGenerationAction: [:toGO :point | GFLocator on: toGO at: #rDoriginPx].
	ijHandle setConnectAction: 
			[:startLocator :stopLocator | 
			| markerI markerJ interface assembly ijName geoIJ |
			markerI := startLocator receiver metaObject.
			markerJ := stopLocator receiver metaObject.
			interface := markerI interface.
			assembly := (markerI fullpath size &lt;= markerJ fullpath size 
						ifTrue: [markerI]
						ifFalse: [markerJ]) assembly.
			ijName := self askInterface: interface promptUserForNameIn: assembly.
			ijName isEmpty not 
				ifTrue: 
					[| cadIJ |
					geoIJ := self geoClass markerI: markerI markerJ: markerJ.
					geoIJ name: ijName.
					self askAssembly: assembly add: geoIJ.
					cadIJ := interface createUpdateSelectGOfor: geoIJ.
					cadIJ promptForFunction.
					cadIJ]].
	ijHandle setConnectedAction: 
			[:connectionGO :toGO | 
			connectionGO interface soleSelection: connectionGO metaObject].
	^ijHandle</body>

<body package="xCAD" selector="kineIJHandleOn:">kineIJHandleOn: markerIGO 
	| kineIJHandle |
	kineIJHandle := CADConnectionHandle on: markerIGO at: #rDoriginPx.
	kineIJHandle
		setFindTargetAction: 
			[:interface :point | 
			| markerGO |
			markerGO := interface markerGOat: point.
			(markerGO isNil or: [markerGO == markerIGO])
				ifTrue: [nil]
				ifFalse: [markerGO]].
	kineIJHandle setTargetPositionAction: [:toGO | toGO rDoriginPx].
	kineIJHandle setLocatorGenerationAction: [:toGO :point | GFLocator on: toGO at: #rDoriginPx].
	kineIJHandle
		setConnectAction: 
			[:startLocator :stopLocator | 
			| markerI markerJ interface assembly kineIJName geoKineIJ |
			markerI := startLocator receiver metaObject.
			markerJ := stopLocator receiver metaObject.
			interface := markerI interface.
			assembly := (markerI fullpath size &lt;= markerJ fullpath size
						ifTrue: [markerI]
						ifFalse: [markerJ]) assembly.
			kineIJName := interface promptUserForKineIJNameIn: assembly.
			kineIJName isEmpty not
				ifTrue: 
					[geoKineIJ := self geoClass markerI: markerI markerJ: markerJ.
					geoKineIJ name: kineIJName.
					assembly addKineIJ: geoKineIJ.
					interface createUpdateSelectGOfor: geoKineIJ.
					geoKineIJ cadObject]].
	kineIJHandle setConnectedAction: [:connectionGO :toGO | connectionGO interface soleSelection: connectionGO metaObject].
	^kineIJHandle</body>
</methods>


<methods>
<class-id>StCAD.CADKineIJGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'kin'</body>
</methods>


<methods>
<class-id>StCAD.CADRobotAxisGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| cadJoint |
	cadJoint := self findJointIn: anInterface.
	^cadJoint notNil 
		ifTrue: 
			[| markerI markerJ interface assembly aRobotAxisName aGEORobotAxis |
			markerI := cadJoint startObject metaObject.
			markerJ := cadJoint stopObject metaObject.
			interface := markerI interface.
			assembly := interface geoRootItem.
			aRobotAxisName := interface promptUserForRobotAxisNameIn: assembly.
			aRobotAxisName isEmpty not 
				ifTrue: 
					[| aCADRobotAxisGO |
					aGEORobotAxis := self geoClass markerI: markerI markerJ: markerJ.
					aGEORobotAxis name: aRobotAxisName.
					assembly addKineIJ: aGEORobotAxis.
					aCADRobotAxisGO := interface createUpdateSelectGOfor: aGEORobotAxis.
					aCADRobotAxisGO]
				ifFalse: 
					[self issueWarning: anInterface.
					nil]]
		ifFalse: 
			[self issueWarning: anInterface.
			nil]</body>

<body package="xCAD" selector="findJointIn:">findJointIn: anInterface 
	^anInterface aRevoluteJointAt: anInterface cursorPoint</body>

<body package="xCAD" selector="issueWarning:">issueWarning: interface 
	(Dialog 
		confirm: 'Select a Revolute joint.\Do you wish to cancel the RobotAxis Tool?' 
				withCRs) 
			ifTrue: [interface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADRobotAxisGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEORobotAxis</body>
</methods>


<methods>
<class-id>StCAD.CADRobotAxisGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'rob'</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueItemGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="askAssembly:add:">askAssembly: assembly add: geoIJ 
	assembly addForceTorque: geoIJ</body>

<body package="xCAD" selector="askInterface:promptUserForNameIn:">askInterface: interface promptUserForNameIn: assembly 
	^interface promptUserForForceTorqueNameIn: assembly</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueItemGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueItemGO</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	"Private - Initialize to default values"

	super initialize.
	width := 2</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueInLineGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^StCAD.StGeo.ForceTorqueInLine</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	(Dialog confirm: 'Select a marker and drag to connect to another marker.\Do you wish to cancel the InLineForceTorque Tool?' withCRs)
		ifTrue: [anInterface setDefaultTool]</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueInLineGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'fti'</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	ForceTorqueInLineDialog openOn: self</body>

<body package="xCAD" selector="tensionFunc">tensionFunc
	| cadUnits tensionFunc geoTime tensionFunc1 set |
	cadUnits := self cadUnits.
	tensionFunc := self metaObject tensionFunc.
	^tensionFunc isNil
		ifTrue: [StCAD.StMath.BasicUserFunction
				with: ''
				myUnit: cadUnits force
				units: cadUnits]
		ifFalse: [tensionFunc isUserFunction
				ifTrue: [tensionFunc]
				ifFalse: 
					["For backward compatibility"
					geoTime := self geoTime.
					tensionFunc1 := (tensionFunc substitute: geoTime with: geoTime / cadUnits time)
								/ cadUnits force.
					set := Set new.
					set add: geoTime.
					tensionFunc1 := tensionFunc1 expandUntil: set.
					tensionFunc1 := tensionFunc1 simplifyUntil: set.
					StCAD.StMath.BasicUserFunction
						with: tensionFunc1 cadString
						myUnit: cadUnits force
						units: cadUnits]]</body>

<body package="xCAD" selector="twistFunc">twistFunc
	| cadUnits twistFunc geoTime twistFunc1 set |
	cadUnits := self cadUnits.
	twistFunc := self metaObject twistFunc.
	^twistFunc isNil
		ifTrue: [StCAD.StMath.BasicUserFunction
				with: ''
				myUnit: cadUnits force
				units: cadUnits]
		ifFalse: [twistFunc isUserFunction
				ifTrue: [twistFunc]
				ifFalse: 
					["For backward compatibility"
					geoTime := self geoTime.
					twistFunc1 := (twistFunc substitute: geoTime with: geoTime / cadUnits time)
								/ cadUnits force.
					set := Set new.
					set add: geoTime.
					twistFunc1 := twistFunc1 expandUntil: set.
					twistFunc1 := twistFunc1 simplifyUntil: set.
					StCAD.StMath.BasicUserFunction
						with: twistFunc1 cadString
						myUnit: cadUnits force
						units: cadUnits]]</body>
</methods>


<methods>
<class-id>StCAD.CADJointGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	(Dialog confirm: 'Select a marker and drag to connect to another marker.\Do you wish to cancel the Joint Tool?' withCRs)
		ifTrue: [anInterface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="askAssembly:add:">askAssembly: assembly add: geoIJ 
	assembly addJoint: geoIJ</body>

<body package="xCAD" selector="askInterface:promptUserForNameIn:">askInterface: interface promptUserForNameIn: assembly 
	^interface promptUserForJointNameIn: assembly</body>
</methods>


<methods>
<class-id>StCAD.CADConstantVelocityJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOConstantVelocityJoint</body>
</methods>


<methods>
<class-id>StCAD.CADConstantVelocityJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'cvl'</body>
</methods>


<methods>
<class-id>StCAD.CADRevCylJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEORevCylJoint</body>
</methods>

<methods>
<class-id>StCAD.CADRevCylJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADRevCylJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADRevCylDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADRevCylJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'rvcy'</body>
</methods>


<methods>
<class-id>StCAD.CADFixedJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOFixedJoint</body>
</methods>


<methods>
<class-id>StCAD.CADFixedJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'fix'</body>
</methods>


<methods>
<class-id>StCAD.CADTranslationalJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOTranslationalJoint</body>
</methods>


<methods>
<class-id>StCAD.CADTranslationalJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'trn'</body>
</methods>

<methods>
<class-id>StCAD.CADTranslationalJointGO</class-id> <category>testing</category>

<body package="xCAD" selector="isZTranslational">isZTranslational
	^true</body>
</methods>


<methods>
<class-id>StCAD.CADParallelGearJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOParallelGearJoint</body>
</methods>

<methods>
<class-id>StCAD.CADParallelGearJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADParallelGearJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADParallelGearDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADParallelGearJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'gear'</body>
</methods>


<methods>
<class-id>StCAD.CADCylSphJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOCylSphJoint</body>
</methods>

<methods>
<class-id>StCAD.CADCylSphJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADCylSphJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADCylSphDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADCylSphJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'cysh'</body>
</methods>


<methods>
<class-id>StCAD.CADRackPinJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEORackPinJoint</body>
</methods>

<methods>
<class-id>StCAD.CADRackPinJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADRackPinJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'rpn'</body>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADRackPinDialog openOn: geoObject</body>
</methods>


<methods>
<class-id>StCAD.CADPerpendicularJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOPerpendicularJoint</body>
</methods>


<methods>
<class-id>StCAD.CADPerpendicularJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'ppn'</body>
</methods>


<methods>
<class-id>StCAD.CADParallelAxesJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOParallelAxesJoint</body>
</methods>


<methods>
<class-id>StCAD.CADParallelAxesJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'prl'</body>
</methods>


<methods>
<class-id>StCAD.CADAngleJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOAngleJoint</body>
</methods>

<methods>
<class-id>StCAD.CADAngleJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADAngleJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'ang'</body>
</methods>

<methods>
<class-id>StCAD.CADAngleJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADAngleDialog openOn: geoObject</body>
</methods>


<methods>
<class-id>StCAD.CADNoRotationJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEONoRotationJoint</body>
</methods>


<methods>
<class-id>StCAD.CADNoRotationJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'nrt'</body>
</methods>


<methods>
<class-id>StCAD.CADRotationalMotionGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="findJointIn:">findJointIn: anInterface 
	^anInterface zRotationalJointAt: anInterface cursorPoint</body>

<body package="xCAD" selector="issueWarning:">issueWarning: interface 
	(Dialog confirm: 'Select a Revolute or Cylindrical joint.\Do you wish to cancel the Motion Tool?' withCRs)
		ifTrue: [interface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADRotationalMotionGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEORotationalMotion</body>
</methods>


<methods>
<class-id>StCAD.CADRotationalMotionGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'rmo'</body>
</methods>

<methods>
<class-id>StCAD.CADRotationalMotionGO</class-id> <category>all</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	RotationZDialog openOn: self</body>
</methods>

<methods>
<class-id>StCAD.CADRotationalMotionGO</class-id> <category>accessing</category>

<body package="xCAD" selector="phiIJ">phiIJ
	| cadUnits phiIJ geoTime phiIJ1 set |
	cadUnits := self cadUnits.
	phiIJ := self metaObject phiIJ.
	^phiIJ isNil
		ifTrue: [StCAD.StMath.BasicUserFunction
				with: ''
				myUnit: cadUnits angle
				units: cadUnits]
		ifFalse: [phiIJ isUserFunction
				ifTrue: [phiIJ]
				ifFalse: 
					["For backward compatibility"
					geoTime := self geoTime.
					phiIJ1 := (phiIJ substitute: geoTime with: geoTime / cadUnits time)
								/ cadUnits angle.
					set := Set new.
					set add: geoTime.
					phiIJ1 := phiIJ1 expandUntil: set.
					phiIJ1 := phiIJ1 simplifyUntil: set.
					StCAD.StMath.BasicUserFunction
						with: phiIJ1 cadString
						myUnit: cadUnits angle
						units: cadUnits]]</body>
</methods>


<methods>
<class-id>StCAD.CADCVCVJointGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="createNotifying:">createNotifying: anInterface 
	| faceIGO ijHandle |
	faceIGO := anInterface faceGOat: anInterface cursorPoint.
	faceIGO notNil
		ifTrue: 
			[ijHandle := self ijHandleOn: faceIGO.
			ijHandle mementoType: nil.
			anInterface addHandle: ijHandle.
			self class gfCursorClass crossHair change.
			ijHandle invoke: anInterface.
			self class gfCursorClass normal change.
			anInterface removeHandle: ijHandle.
			^ijHandle cadConnection]
		ifFalse: 
			[(Dialog confirm: 'Select a face and drag to connect to another face.\Do you wish to cancel the Contact Tool?' withCRs)
				ifTrue: [anInterface setDefaultTool].
			^nil]</body>
</methods>

<methods>
<class-id>StCAD.CADCVCVJointGO class</class-id> <category>handle</category>

<body package="xCAD" selector="ijHandleOn:">ijHandleOn: faceIGO 
	| ijHandle |
	ijHandle := CADConnectionHandle on: faceIGO at: #rDvertex1Px.
	ijHandle
		setFindTargetAction: 
			[:interface :point | 
			| faceGO |
			faceGO := interface faceGOat: point.
			(faceGO isNil or: [faceGO == faceIGO or: [faceGO container == faceIGO container]])
				ifTrue: [nil]
				ifFalse: [faceGO]].
	ijHandle setTargetPositionAction: [:toGO | toGO rDvertex1Px].
	ijHandle setLocatorGenerationAction: [:toGO :point | GFLocator on: toGO at: #rDvertex1Px].
	ijHandle
		setConnectAction: 
			[:startLocator :stopLocator | 
			| faceI faceJ interface assembly ijName geoIJ |
			faceI := startLocator receiver metaObject.
			faceJ := stopLocator receiver metaObject.
			interface := faceI interface.
			assembly := (faceI fullpath size &lt;= faceJ fullpath size
						ifTrue: [faceI]
						ifFalse: [faceJ]) assembly.
			ijName := self askInterface: interface promptUserForNameIn: assembly.
			ijName isEmpty not
				ifTrue: 
					[| cadIJ |
					geoIJ := self geoClass faceI: faceI faceJ: faceJ.
					geoIJ name: ijName.
					self askAssembly: assembly add: geoIJ.
					cadIJ := interface createUpdateSelectGOfor: geoIJ.
					cadIJ promptForFunction.
					cadIJ]].
	ijHandle setConnectedAction: [:connectionGO :toGO | connectionGO interface soleSelection: connectionGO metaObject].
	^ijHandle</body>
</methods>

<methods>
<class-id>StCAD.CADCVCVJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOCVCVJoint</body>
</methods>

<methods>
<class-id>StCAD.CADCVCVJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADCVCVJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'cvcv'</body>
</methods>

<methods>
<class-id>StCAD.CADCVCVJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADCVCVDialog openOn: geoObject</body>
</methods>


<methods>
<class-id>StCAD.CADCylindricalJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOCylindricalJoint</body>
</methods>


<methods>
<class-id>StCAD.CADCylindricalJointGO</class-id> <category>testing</category>

<body package="xCAD" selector="isZRotational">isZRotational
	^true</body>

<body package="xCAD" selector="isZTranslational">isZTranslational
	^true</body>
</methods>

<methods>
<class-id>StCAD.CADCylindricalJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'cyl'</body>
</methods>


<methods>
<class-id>StCAD.CADPointInLineJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOPointInLineJoint</body>
</methods>


<methods>
<class-id>StCAD.CADPointInLineJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'pil'</body>
</methods>


<methods>
<class-id>StCAD.CADRevoluteJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEORevoluteJoint</body>
</methods>


<methods>
<class-id>StCAD.CADRevoluteJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'rev'</body>
</methods>

<methods>
<class-id>StCAD.CADRevoluteJointGO</class-id> <category>testing</category>

<body package="xCAD" selector="isRevolute">isRevolute
	^true</body>

<body package="xCAD" selector="isZRotational">isZRotational
	^true</body>
</methods>


<methods>
<class-id>StCAD.CADAllowZRotationGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="findJointIn:">findJointIn: anInterface 
	^anInterface zRotationalJointAt: anInterface cursorPoint</body>

<body package="xCAD" selector="issueWarning:">issueWarning: interface 
	(Dialog confirm: 'Select a Revolute or Cylindrical joint.\Do you wish to cancel the Motion Tool?' withCRs)
		ifTrue: [interface setDefaultTool]</body>
</methods>

<methods>
<class-id>StCAD.CADAllowZRotationGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOAllowZRotation</body>
</methods>


<methods>
<class-id>StCAD.CADAllowZRotationGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'aro'</body>
</methods>


<methods>
<class-id>StCAD.CADScrewJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOScrewJoint</body>
</methods>

<methods>
<class-id>StCAD.CADScrewJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADScrewJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADScrewDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADScrewJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'scr'</body>
</methods>


<methods>
<class-id>StCAD.CADDrawingInterface class</class-id> <category>class initialization</category>

<body package="xCAD" selector="initialize">initialize
	"CADDrawingInterface initialize."

	"GEO is should not be aware of objects outside of its domain."

	"CADDrawingInterface does the translation."

	GEOtoCADdict := IdentityDictionary new.
	GEOtoCADdict at: GEOLine put: CADLineGO.
	GEOtoCADdict at: GEOPolyline put: CADPolylineGO.
	GEOtoCADdict at: DXFPolyline put: DXFPolylineGO.
	GEOtoCADdict at: GEOEquationCurve put: CADEquationCurveGO.
	GEOtoCADdict at: GEORectangle put: CADRectangleGO.
	GEOtoCADdict at: GEOCurveMarker put: CADCurveMarkerGO.
	GEOtoCADdict at: GEOMarker put: CADMarkerGO.
	GEOtoCADdict at: GEOMassMarker put: CADMassMarkerGO.
	GEOtoCADdict at: GEOWorldFrame2 put: CADWorldFrameGO.
	GEOtoCADdict at: GEOPlane put: CADPlaneGO.
	GEOtoCADdict at: GEOSketch put: CADSketchGO.
	GEOtoCADdict at: GEOAssembly put: CADAssemblyGO.
	GEOtoCADdict at: GEOPart put: CADPartGO.
	GEOtoCADdict at: GEOSolidModel put: CADSolidModelGO.
	GEOtoCADdict at: GEOWEFace put: CADFaceGO.
	GEOtoCADdict at: GEORectangle put: CADRectangleGO.
	GEOtoCADdict at: GEOEllipse put: CADEllipseGO.
	GEOtoCADdict at: GEOCircle put: CADCircleGO.
	GEOtoCADdict at: GEOAngleJoint put: CADAngleJointGO.
	GEOtoCADdict at: GEOCylindricalJoint put: CADCylindricalJointGO.
	GEOtoCADdict at: GEOPointInLineJoint put: CADPointInLineJointGO.
	GEOtoCADdict at: GEOPointInPlaneJoint put: CADPointInPlaneJointGO.
	GEOtoCADdict at: GEOLineInPlaneJoint put: CADLineInPlaneJointGO.
	GEOtoCADdict at: GEOConstantVelocityJoint put: CADConstantVelocityJointGO.
	GEOtoCADdict at: GEOScrewJoint put: CADScrewJointGO.
	GEOtoCADdict at: GEORackPinJoint put: CADRackPinJointGO.
	GEOtoCADdict at: GEOPerpendicularJoint put: CADPerpendicularJointGO.
	GEOtoCADdict at: GEOParallelAxesJoint put: CADParallelAxesJointGO.
	GEOtoCADdict at: GEOParallelGearJoint put: CADParallelGearJointGO.
	GEOtoCADdict at: GEOGearJoint put: CADGearJointGO.
	GEOtoCADdict at: GEONoRotationJoint put: CADNoRotationJointGO.
	GEOtoCADdict at: GEOFixedJoint put: CADFixedJointGO.
	GEOtoCADdict at: GEOPlanarJoint put: CADPlanarJointGO.
	GEOtoCADdict at: GEORevoluteJoint put: CADRevoluteJointGO.
	GEOtoCADdict at: GEOCVCVJoint put: CADCVCVJointGO.
	GEOtoCADdict at: GEOKineIJ put: CADKineIJGO.
	GEOtoCADdict at: GEORobotAxis put: CADRobotAxisGO.
	GEOtoCADdict at: GEORevCylJoint put: CADRevCylJointGO.
	GEOtoCADdict at: GEOCylSphJoint put: CADCylSphJointGO.
	GEOtoCADdict at: GEOSphericalJoint put: CADSphericalJointGO.
	GEOtoCADdict at: GEOSphSphJoint put: CADSphSphJointGO.
	GEOtoCADdict at: GEOTranslationalJoint put: CADTranslationalJointGO.
	GEOtoCADdict at: GEOUniversalJoint put: CADUniversalJointGO.
	GEOtoCADdict at: GEOGeneralMotion put: CADGeneralMotionGO.
	GEOtoCADdict at: GEOAllowZRotation put: CADAllowZRotationGO.
	GEOtoCADdict at: GEORotationalMotion put: CADRotationalMotionGO.
	GEOtoCADdict at: GEOTranslationalMotion put: CADTranslationalMotionGO.
	GEOtoCADdict at: StCAD.StGeo.ForceTorqueGeneral
		put: StCAD.ForceTorqueGeneralGO.
	GEOtoCADdict at: StCAD.StGeo.ForceTorqueInLine
		put: StCAD.ForceTorqueInLineGO.
	GEOtoCADdict at: StCAD.PDMS.Frame put: StCAD.PDMS.FrameGO.
	GEOtoCADdict at: StCAD.MOSES.Frame put: StCAD.MOSES.FrameGO.
	GEOtoCADdict at: StCAD.POVRay.Frame put: StCAD.POVRay.FrameGO.
	GEOtoCADdict at: StCAD.StGeo.GEOGravity put: StCAD.CADGravityGO.
	GEOtoCADdict at: CADSM.Geo.CADSMGeoAmbientLighting put: StCAD.CADLightingGO.
	GEOtoCADdict at: CADSM.Geo.CADSMGeoParallelLighting put: StCAD.CADLightingGO.
	GEOtoCADdict at: CADSM.UI.DXF.DXFBLOCK put: StCAD.CADDXFBLOCKGO.
	GEOtoCADdict at: CADSM.NMT.CADSMNMTModel put: StCAD.CADNMTGO</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface class</class-id> <category>accessing</category>

<body package="xCAD" selector="defaultPalette">defaultPalette
	"Copyright (C) 1993-1995 Polymorphic Software, Inc. All Rights Reserved"
	"Answer the default palette of the tools I can use."

	| palette selectionTool |
	selectionTool := CADSelectionTool new.
	palette := GFToolPalette new.
	palette addCategory: ((GFCategory icon: (GFTool stockIconFor: 'Zorder')
			name: 'Z-Ordering Tools')
			defaultTool: selectionTool;
			addTool: GFGOActionTool bringToFront;
			addTool: GFGOActionTool sendToBack; yourself); addCategory: ((GFCategory icon: (GFTool stockIconFor: 'Lines')
			name: 'Line Tools')
			defaultTool: selectionTool;
			addTool: CADLineGO creationTool;
			addTool: CADLineGO arrowCreationTool; yourself); addCategory: ((GFCategory icon: (GFTool stockIconFor: 'ClosedGOs')
			name: 'Closed Path Tools')
			defaultTool: selectionTool;
			addTool: GFRectangleGO creationTool;
			addTool: GFRoundedRectangleGO creationTool;
			addTool: GFEllipseGO creationTool;
			addTool: GFImageGO creationTool; yourself); addCategory: ((GFCategory icon: (GFTool stockIconFor: 'Paths')
			name: 'Path Tools')
			defaultTool: selectionTool;
			addTool: GFBezierGO creationTool;
			addTool: GFPolylineGO creationTool;
			addTool: GFOrthogonalPathGO creationTool;
			addTool: GFOrthogonalPathGO arrowCreationTool;
			addTool: GFSplineGO creationTool; yourself); addCategory: ((GFCategory icon: (GFTool stockIconFor: 'Components')
			name: 'Host Widgets')
			defaultTool: selectionTool;
			addTool: GFTextGO creationTool;
			addTool: GFHostWidgetGO buttonCreationTool;
			addTool: GFHostWidgetGO textFieldCreationTool;
			addTool: GFHostWidgetGO paragraphCreationTool;
			addTool: GFHostWidgetGO listCreationTool; yourself).
	^palette</body>

<body package="xCAD" selector="drawingClass">drawingClass
	"Copyright (C) 1993-1995 Polymorphic Software, Inc. All Rights Reserved"

	^CADDrawing</body>

<body package="xCAD" selector="eventsTriggered">eventsTriggered
	"Always run 'PsiEventModel resetEventsTriggered' when events are added or removed."

	eventsTriggered isNil
		ifTrue: 
			[(eventsTriggered := Set new) addAll: self superclass eventsTriggered.
			eventsTriggered add: #deselect.
			eventsTriggered add: #noActiveSketch.
			eventsTriggered add: #getCADUnits.
			eventsTriggered add: #getMbDUnits.
			eventsTriggered add: #getMbDSystem].
	^eventsTriggered</body>
</methods>


<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	palette := self class defaultPalette.
	palette setInterface: self.
	selections := OrderedCollection new.
	handles := OrderedCollection new.
	drawing := self class drawingClass new.
	drawing container: self.
	display := CADDoubleBufferingGraphicsDisplaySystem new.
	display interface: self.
	hideHandles := 0.
	memento := GFBoundedStack bound: 15.
	selectedGEOs := GEOSelections new.
	worldFrame := GEOWorldFrame2 new.
	worldFrame refFrame: self.
	worldFrame fixedAtRef.
	projectionFrame := GEOProjectionFrame2 new.
	projectionFrame refFrame: worldFrame.
	projectionFrame fixedAtRef.
	projectionFrame pixelPerMetre: 800 / 10.0d.
	projectionFrame 
		when: #changed
		ask: self
		perform: #projectWorld.
	self projectWorldFrame</body>

<body package="xCAD" selector="updateRequest">updateRequest
	^mbdProcess isNil
		ifTrue: [true]
		ifFalse: [mbdProcess suspendedContext isNil
				ifTrue: [true]
				ifFalse: 
					[Dialog warn: 'Stop simulation before closing.' for: cadApp builder window.
					false]]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>calc</category>

<body package="xCAD" selector="a3DCenter">a3DCenter
	^(geoRootItem == nil or: [geoRootItem rOcenterO == nil])
		ifTrue: [(StMFullColumn zero: 3)]
		ifFalse: [geoRootItem rOcenterO]</body>

<body package="xCAD" selector="drawCircle">drawCircle
	self hasValidActiveSketch
		ifTrue: [self selectTool: CADCircleGO creationTool]
		ifFalse: [Dialog warn: 'There must be an active sketch to draw on.\Select or create one first.' withCRs]</body>

<body package="xCAD" selector="drawEllipse">drawEllipse
	self hasValidActiveSketch
		ifTrue: [self selectTool: CADEllipseGO creationTool]
		ifFalse: [Dialog warn: 'There must be an active sketch to draw on.\Select or create one first.' withCRs]</body>

<body package="xCAD" selector="drawingRect">drawingRect
	^drawing drawingRect</body>

<body package="xCAD" selector="drawLine">drawLine
	self selectTool: CADLineGO creationTool</body>

<body package="xCAD" selector="drawPolyline">drawPolyline
	self hasValidActiveSketch
		ifTrue: [self selectTool: CADPolylineGO creationTool]
		ifFalse: [Dialog warn: 'There must be an active sketch to draw on.\Select or create one first.' withCRs]</body>

<body package="xCAD" selector="drawRectangle">drawRectangle
	self hasValidActiveSketch
		ifTrue: [self selectTool: CADRectangleGO creationTool]
		ifFalse: [Dialog warn: 'There must be an active sketch to draw on.\Select or create one first.' withCRs]</body>

<body package="xCAD" selector="fitAssemblyInPane">fitAssemblyInPane
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	Do paneBoundsInDrawingCoordinates first before reseting 
	drawing visibleArea."

	| paneRect fullRect ratio pixelPerMetre |
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing 
		visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy
				into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0</body>

<body package="xCAD" selector="fitAssemblyInPane1">fitAssemblyInPane1
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	"

	| fullRect paneRect ratio pixelPerMetre |
	drawing visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self repairDamage</body>

<body package="xCAD" selector="fitAssemblyInPane2">fitAssemblyInPane2
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	Do paneBoundsInDrawingCoordinates first before reseting 
	drawing visibleArea."

	| paneRect fullRect ratio pixelPerMetre |
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing 
		visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy
				into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self repairDamage.
	self projectWorld</body>

<body package="xCAD" selector="fixedScaleMenu">fixedScaleMenu


	"Private"
	^Menu new
		addItemLabel: '0%' value: #halt;
		addItemLabel: '25%' value: (MessageSend receiver: self selector: #scale: argument: 25);
		addItemLabel: '50%' value: (MessageSend receiver: self selector: #scale: argument: 50);
		addItemLabel: '75%' value: (MessageSend receiver: self selector: #scale: argument: 75);
		addItemLabel: '100%' value: (MessageSend receiver: self selector: #scale: argument: 100);
		addItemLabel: '125%' value: (MessageSend receiver: self selector: #scale: argument: 125);
		addItemLabel: '150%' value: (MessageSend receiver: self selector: #scale: argument: 150);
		addItemLabel: '200%' value: (MessageSend receiver: self selector: #scale: argument: 200);
		yourself</body>

<body package="xCAD" selector="fullProjectedRectangle">fullProjectedRectangle
	drawing 
		visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy
				into: [:rect :each | rect mergeWith: each displayBox]).
	^drawing displayBox scaledBy: 1.0d / projectionFrame pixelPerMetre</body>

<body package="xCAD" selector="gridMenu">gridMenu
"Copyright (C) 1993-1995 Polymorphic Software, Inc.  All Rights Reserved"

	| menu |
	menu := (Menu new)
		addItemLabel: 'Use Grid' value: #halt;
		addItemLabel: 'Snap Selections' value: (MessageSend receiver: self selector: #snapSelectionsToGrid);
		addItemLabel: 'Display Grid' value: (MessageSend receiver: self selector: #toggleDisplayGrid);
		addItemLabel: 'Set Grid Size...' value: (MessageSend receiver: self selector: #setGridSize);
		addItemLabel: 'Grid Color...' value: (MessageSend receiver: self selector: #setGridColor).
	(menu someMenuItemLabeled: 'Use Grid') indication: [self drawing usesGrid ].
	(menu someMenuItemLabeled: 'Display Grid') indication: [self drawing displayGrid ].
	^menu</body>

<body package="xCAD" selector="mementoForNewGO:">mementoForNewGO: aGO 
	"Answer the memento used to remove aGO from the drawing"

	| aMemento |
	aMemento := GFMemento originator: self.
	aMemento addActionSelector: #removeHandlesFor: with: aGO.
	aMemento addActionSelector: #removeGO: with: aGO.
	aMemento addActionReceiver: aGO selector: #release.
	aGO isHostWidgetGO ifTrue: [aMemento addActionReceiver: aGO selector: #removeHostWidget].
	aMemento addActionSelector: #removeGEO: with: aGO metaObject.
	^aMemento</body>

<body package="xCAD" selector="menu">menu
	| menu |
	menu := Menu new.
"	menu addItemLabel: '&amp;Halt' value: (MessageSend receiver: self selector: #halt)."
	menu addItemLabel: '&amp;Undo' value: (MessageSend receiver: self selector: #undo).
	menu addItemLabel: 'Cu&amp;t' value: (MessageSend receiver: self selector: #cut).
	^menu</body>

<body package="xCAD" selector="newMousePoint:">newMousePoint: aPoint 
	"aPoint is in projection frame coordinates."

	self triggerEvent: #mousePointChanged with: aPoint</body>

<body package="xCAD" selector="paneRect">paneRect
	^display paneRect</body>

<body package="xCAD" selector="rotateWorldHandle">rotateWorldHandle
	"
	Show rotate handle at 100@0 from screen center. 
	Draw line from center to right as reference. 
	Track mouse, use angle from center to cursor and reference for rotation. 
	_ Rotate projection frame about 3D center in the reverse direction. 
	Use memento for possible undo. 
	block := 
	[:deg | 
	| radius theta tip lineGO string text | 
	radius := 200. 
	theta := deg negated asDouble degreesToRadians. 
	tip := (Point r: radius theta: theta) rounded. 
	lineGO := CADLineGO start: 0 @ 0 stop: tip. 
	lines addLast: lineGO. 
	string := deg asString , 'deg'. 
	text := GFTextGO text: string. 
	text translateBy: tip. 
	text disableInteraction. 
	lines addLast: text]. 
	"

	| rotateHandle lines block compositeGO |
	rotateHandle := CADTrackHandle on: projectionFrame at: #rDPPx.
	rotateHandle hotSpot: [:handle | handle origin + (100 @ 0)].
	rotateHandle setSense: nil
		change: 
			[:projFrame :frozenProjFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector zP thetaO axiszPO newFrame |
			radialVector := 100 @ 0 + rDnewPx - rDfirstPx.
			radialVector isZero
				ifFalse: 
					[zP := StMFullColumn
								with: 0.0d
								with: 0.0d
								with: 1.0d.
					thetaO := radialVector theta asDouble.
					axiszPO := frozenProjFrame aAOP timesFullColumn: zP.
					newFrame := frozenProjFrame copy.
					newFrame
						rotateAt: frozenProjFrame rOfO
						axisF: axiszPO negated
						theta: thetaO.
					projFrame copyrFfFandAFfFrom: newFrame]].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'rotate world'.
	lines := OrderedCollection new.
	block := 
			[:deg | 
			| radius theta tip lineGO |
			radius := 100.
			theta := deg negated asDouble degreesToRadians.
			tip := (Point r: radius theta: theta) rounded.
			lineGO := CADLineGO start: 0 @ 0 stop: tip.
			lines addLast: lineGO].
	block value: 0.
	compositeGO := GFCompositeGO graphicObjects: lines.
	compositeGO hideVisibleAreaIndicator.
	compositeGO disableInteraction.
	rotateHandle displayImage: compositeGO.
	^rotateHandle</body>

<body package="xCAD" selector="scrollTopCorner:">scrollTopCorner: delta 
	display scrollTopCorner: delta</body>

<body package="xCAD" selector="selectPlane:">selectPlane: aA 
	| anyPart geoPlane |
	(selectedGEOs isEmpty not
		and: 
			[anyPart := selectedGEOs soleSelection.
			anyPart isPart or: [anyPart isAssembly]])
		ifTrue: 
			[geoPlane := GEOPlane new.
			geoPlane container: anyPart.
			geoPlane refFrame
				refFrame: anyPart refFrame
				rFfF: (StMFullColumn zero: 3)
				aAFf: aA.
			self createUpdateSelectGOfor: geoPlane]
		ifFalse: [Dialog warn: 'Select a part or assembly. Then select a plane.']</body>

<body package="xCAD" selector="selectXrightYupPlane">selectXrightYupPlane
	self selectPlane: (StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 1.0d 0.0d) #(0.0d 0.0d 1.0d)))</body>

<body package="xCAD" selector="selectXrightZdownPlane">selectXrightZdownPlane
	self selectPlane: (StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 0.0d 1.0d) #(0.0d -1.0d 0.0d)))</body>

<body package="xCAD" selector="selectYupZleftPlane">selectYupZleftPlane
	self selectPlane: (StMFullMatrix newWithElements: #(#(0.0d 0.0d 1.0d) #(0.0d 1.0d 0.0d) #(-1.0d 0.0d 0.0d)))</body>

<body package="xCAD" selector="showHandle:">showHandle: aHandle 
	"Show a specific handle regardless of the hideHandles count"

	display displayHandles: (Array with: aHandle)</body>

<body package="xCAD" selector="tiltRotateWorld">tiltRotateWorld
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	Do paneBoundsInDrawingCoordinates first before reseting 
	drawing visibleArea."

	| paneRect fullRect ratio pixelPerMetre tiltHandle rotateHandle |
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing 
		visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy
				into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self noSelections.
	tiltHandle := self tiltWorldHandle.
	self addHandle: tiltHandle.
	rotateHandle := self rotateWorldHandle.
	self addHandle: rotateHandle</body>

<body package="xCAD" selector="tiltRotateWorld1">tiltRotateWorld1
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	"

	| tiltHandle rotateHandle fullRect paneRect ratio pixelPerMetre | self halt.
	drawing visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self noSelections.
	tiltHandle := self tiltWorldHandle.
	self addHandle: tiltHandle.
	rotateHandle := self rotateWorldHandle.
	self addHandle: rotateHandle</body>

<body package="xCAD" selector="tiltRotateWorld2">tiltRotateWorld2
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	Do paneBoundsInDrawingCoordinates first before reseting 
	drawing visibleArea."

	| paneRect fullRect ratio pixelPerMetre tiltHandle rotateHandle |
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self noSelections.
	tiltHandle := self tiltWorldHandle.
	self addHandle: tiltHandle.
	rotateHandle := self rotateWorldHandle.
	self addHandle: rotateHandle</body>

<body package="xCAD" selector="tiltRotateWorld3">tiltRotateWorld3
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	Do paneBoundsInDrawingCoordinates first before reseting 
	drawing visibleArea."

	| paneRect fullRect ratio pixelPerMetre tiltHandle rotateHandle |
	paneRect := self paneBoundsInDrawingCoordinates.
	drawing 
		visibleArea: (drawing injectFigures: drawing firstGO displayBox deepCopy
				into: [:rect :each | rect mergeWith: each displayBox]).
	fullRect := drawing displayBox.
	drawing drawingRect: (paneRect extent negated corner: paneRect extent).
	ratio := paneRect extent / fullRect extent.
	ratio := ratio x min: ratio y.
	pixelPerMetre := self pixelPerMetre * (ratio * 0.75d).
	projectionFrame rFfF: self a3DCenter pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self projectWorld.
	self noSelections.
	tiltHandle := self tiltWorldHandle.
	self addHandle: tiltHandle.
	rotateHandle := self rotateWorldHandle.
	self addHandle: rotateHandle</body>

<body package="xCAD" selector="tiltWorldHandle">tiltWorldHandle
	"
	Show tilt handle at screen center. 
	Draw circles for 90deg and 180deg tilt away from screen normal. 
	Track mouse, use vector from center to cursor for tilt direction 
	and magnitude. 
	_ Tilt projection frame about 3D center in the reverse direction. 
	"

	| tiltHandle pixelPerDegree |
	tiltHandle := CADTrackHandle on: projectionFrame at: #rDPPx.
	tiltHandle hotSpot: [:handle | handle origin].
	pixelPerDegree := 1.
	tiltHandle setSense: nil
		change: 
			[:projFrame :frozenProjFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector tiltVector axisO thetaO newFrame |
			radialVector := rDnewPx - rDfirstPx.
			radialVector isZero
				ifFalse: 
					[tiltVector := radialVector y negated @ radialVector x.
					axisO := frozenProjFrame aAOP timesFullColumn: (frozenProjFrame rPpPfromrDpPx: tiltVector).
					thetaO := (radialVector r / pixelPerDegree) degreesToRadians.
					newFrame := frozenProjFrame copy.
					newFrame
						rotateAt: frozenProjFrame rOfO
						axisF: axisO
						theta: thetaO.
					projFrame copyrFfFandAFfFrom: newFrame]].
	tiltHandle mementoType: #positionMemento.
	tiltHandle description: 'tilt world'.	"	circles := OrderedCollection new. 
	block := 
	[:deg | 
	| radius rect ellipse string text | 
	radius := (deg * pixelPerDegree) rounded. 
	rect := radius negated @ radius negated corner: radius @ radius. 
	ellipse := GFEllipseGO ellipse: rect. 
	ellipse fillColor: nil. 
	ellipse disableInteraction. 
	circles addLast: ellipse. 
	string := deg asString , 'deg'. 
	text := GFTextGO text: string. 
	text translateBy: 0 @ radius. 
	text disableInteraction. 
	circles addLast: text]. 
	block value: 90. 
	block value: 180. 
	compositeGO := GFCompositeGO graphicObjects: circles. 
	compositeGO hideVisibleAreaIndicator. 
	compositeGO disableInteraction. 
	tiltHandle displayImage: compositeGO. 
	"
	^tiltHandle</body>

<body package="xCAD" selector="viewWorldFrom:">viewWorldFrom: aA 
	"
	Find center of 3D space. 
	Shift projection frame to point at 3D center. 
	Shift projection frame origin to screen center. 
	Scale projection to fit 3D world into screen window. 
	"

	self storeMemento: projectionFrame positionMemento for: projectionFrame.
	projectionFrame rFfF: self a3DCenter aAFf: aA.
	self projectWorld</body>

<body package="xCAD" selector="viewXrightYleftZup">viewXrightYleftZup
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: 1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewXrightYup">viewXrightYup
	self viewWorldFrom: (StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d -1.0d 0.0d) #(0.0d 0.0d -1.0d)))</body>

<body package="xCAD" selector="viewXrightZdown">viewXrightZdown
	self viewWorldFrom: (StMFullMatrix newWithElements: #(#(1.0d 0.0d 0.0d) #(0.0d 0.0d -1.0d) #(0.0d 1.0d 0.0d)))</body>

<body package="xCAD" selector="viewYupQuadmpm">viewYupQuadmpm
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: 1.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: 1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupQuadmpp">viewYupQuadmpp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: 1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupQuadppm">viewYupQuadppm
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: -1.0d
						with: 1.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: -1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupQuadppp">viewYupQuadppp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: -1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: -1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupXleft">viewYupXleft
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 0.0d
						with: 0.0d
						with: 1.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupXright">viewYupXright
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 0.0d
						with: 0.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupZleft">viewYupZleft
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: 0.0d
						with: 0.0d
						with: -1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewYupZright">viewYupZright
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: 0.0d
						with: 0.0d
						with: 1.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupQuadmmp">viewZupQuadmmp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: 1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupQuadmpp">viewZupQuadmpp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: -1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: -1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupQuadpmp">viewZupQuadpmp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: 1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: 1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupQuadppp">viewZupQuadppp
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: -1.0d
						with: -1.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: 1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupXleft">viewZupXleft
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 0.0d
						with: -1.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupXright">viewZupXright
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 0.0d
						with: 1.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupYleft">viewZupYleft
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: 1.0d
						with: 0.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: 0.0d
						with: -1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>

<body package="xCAD" selector="viewZupYright">viewZupYright
	| aA |
	aA := StMFullMatrix
				rotationMatrixFromOrigin: (StMFullColumn zero: 3)
				zPoint: (StMFullColumn
						with: -1.0d
						with: 0.0d
						with: 0.0d)
				xPoint: (StMFullColumn
						with: 0.0d
						with: 1.0d
						with: 0.0d).
	self viewWorldFrom: aA</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>accessing</category>

<body package="xCAD" selector="activeSketch">activeSketch
	^activeSketch</body>

<body package="xCAD" selector="activeSketch1:">activeSketch1: sketch 
	| wrapper sketchedFeature sketchedFeature2 wrapper2 |
	activeSketch := sketch.
	sketchedFeature := sketch container.
	wrapper := GEONotDoneFeature new.
	wrapper container: sketchedFeature container.
	wrapper become: sketchedFeature.
	sketchedFeature2 := wrapper.
	wrapper2 := sketchedFeature.
	sketchedFeature2 sketch: sketch.
	wrapper2 feature: sketchedFeature2.
	self noSelections.
	sketch part clearSolidModel.
	self createUpdateSelectGOfor: sketch</body>

<body package="xCAD" selector="activeSketch:">activeSketch: sketch 
	| wrapper sketchedFeature sketchedFeature2 wrapper2 |
	self hasValidActiveSketch 
		ifTrue: 
			[activeSketch == sketch 
				ifFalse: 
					[Dialog 
						warn: 'Complete the part with an active sketch before selecting another sketch.'].
			self createUpdateSelectGOfor: activeSketch]
		ifFalse: 
			[self noSelections.
			activeSketch := sketch.
			sketchedFeature := sketch container.
			wrapper := GEONotDoneFeature new.
			wrapper container: sketchedFeature container.
			wrapper become: sketchedFeature.
			sketchedFeature2 := wrapper.
			wrapper2 := sketchedFeature.
			sketchedFeature2 sketch: sketch.
			wrapper2 feature: sketchedFeature2.
			sketch part clearSolidModel.
			self createUpdateSelectGOfor: sketch]</body>

<body package="xCAD" selector="addAnyPart:">addAnyPart: geo 
	self geoRootItem: geo</body>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addItemLabel: '&amp;Undo' value: [interface undo].
	^answerMenu</body>

<body package="xCAD" selector="animationData">animationData
	^geoRootItem animationData</body>

<body package="xCAD" selector="aRevoluteJointAt:">aRevoluteJointAt: rDpD 
	| depthSortedGOs |
	depthSortedGOs := self graphicsIntersecting: rDpD.
	depthSortedGOs := depthSortedGOs select: [:assoc | assoc key isRevolute].
	^depthSortedGOs isEmpty not 
		ifTrue: [depthSortedGOs first key]
		ifFalse: 
			[self soleSelection 
				ifNotNil: [:a | a cadObject isRevolute ifTrue: [a cadObject] ifFalse: [nil]]]</body>

<body package="xCAD" selector="assemblyList">assemblyList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem assemblyList: collection].
	^collection</body>

<body package="xCAD" selector="bindGEO:toCAD:">bindGEO: aGEO toCAD: aCAD 
	aGEO cadObject: aCAD.
	aGEO
		when: #changed
		ask: aCAD
		perform: #updateFromGEO.
	aGEO
		when: #release
		ask: aCAD
		perform: #release.
	(aGEO canTriggerEvent: #refFrameChanged)
		ifTrue: [aGEO
				when: #refFrameChanged
				ask: aCAD
				perform: #updateFromGEO].
	aCAD metaObject: aGEO</body>

<body package="xCAD" selector="cadApp">cadApp
	^cadApp</body>

<body package="xCAD" selector="cadApp:">cadApp: aCADApp 
	cadApp := aCADApp</body>

<body package="xCAD" selector="cadClassFor:">cadClassFor: geoClass 
	^GEOtoCADdict at: geoClass</body>

<body package="xCAD" selector="cadUnits">cadUnits
	| answer |
	answer := self triggerEvent: #getCADUnits.
	answer == nil
		ifTrue: 
			[answer := StCAD.StMath.StMUnits new.
			self cadUnits: answer].
	^answer</body>

<body package="xCAD" selector="cadUnits:">cadUnits: cadUnits 
	self removeActionsForEvent: #getCADUnits.
	cadUnits notNil ifTrue: [self
			when: #getCADUnits
			ask: cadUnits
			perform: #yourself]</body>

<body package="xCAD" selector="centerPaneAtDrawingPoint:">centerPaneAtDrawingPoint: rDpD 
	| rDpanecenterD |
	rDpanecenterD := self paneBoundsInDrawingCoordinates center.
	self scrollTopCorner: rDpD - rDpanecenterD.
	self projectWorld</body>

<body package="xCAD" selector="connectorList">connectorList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem connectorList: collection].
	^collection</body>

<body package="xCAD" selector="cursorPointSnapped:limit:">cursorPointSnapped: snap limit: limit 
	^self
		snaprDpPx: display rDcursorPx
		if: snap
		limit: limit</body>

<body package="xCAD" selector="cutAssembly:">cutAssembly: geo 
	self cutPart: geo</body>

<body package="xCAD" selector="cutGEOs:">cutGEOs: geos 
	geos do: [:geo | geo cut]</body>

<body package="xCAD" selector="cutPart:">cutPart: geo 
	geoRootItem == nil ifTrue: [^self].
	geoRootItem := nil.
	selectedGEOs emptySelf.
	activeSketch := nil</body>

<body package="xCAD" selector="faceGOat:">faceGOat: rDpD 
	| depthSortedGOs |
	depthSortedGOs := self graphicsIntersecting: rDpD.
	depthSortedGOs := depthSortedGOs select: [:assoc | assoc key isKindOf: CADFaceGO].
	^depthSortedGOs isEmpty not
		ifTrue: [depthSortedGOs first key]
		ifFalse: [nil]</body>

<body package="xCAD" selector="forceTorqueList">forceTorqueList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem forceTorqueList: collection].
	^collection</body>

<body package="xCAD" selector="fullpath">fullpath
	^OrderedCollection with: self</body>

<body package="xCAD" selector="geoRootItem">geoRootItem
	^geoRootItem</body>

<body package="xCAD" selector="geoRootItem:">geoRootItem: aGEO 
	memento := GFBoundedStack bound: 15.
	aGEO container: self.
	geoRootItem := aGEO.
	geoRootItem refFrame refFrame: worldFrame</body>

<body package="xCAD" selector="geoTime">geoTime
	^geoRootItem geoTime</body>

<body package="xCAD" selector="graphicObjectAt1:">graphicObjectAt1: rDpD 
	| selectedAsso |
	depthSortedGOsUnderCursor := self graphicsIntersecting: rDpD.
	^depthSortedGOsUnderCursor isEmpty not
		ifTrue: 
			["Give priority to selected GO's."
			selectedAsso := depthSortedGOsUnderCursor detect: [:asso | selections includes: asso key]
						ifNone: nil.
			selectedAsso notNil
				ifTrue: [selectedAsso key]
				ifFalse: [depthSortedGOsUnderCursor first key]]
		ifFalse: [nil]</body>

<body package="xCAD" selector="graphicObjectAt2:">graphicObjectAt2: rDpD 
	depthSortedGOsUnderCursor := self graphicsIntersecting: rDpD.
	^depthSortedGOsUnderCursor isEmpty not
		ifTrue: [depthSortedGOsUnderCursor first key]
		ifFalse: [nil]</body>

<body package="xCAD" selector="graphicObjectAt:">graphicObjectAt: rDpD 
	| selectedAsso |
	depthSortedGOsUnderCursor := self graphicsIntersecting: rDpD.
	^depthSortedGOsUnderCursor isEmpty not
		ifTrue: 
			["Give priority to selected GO's."
			selectedAsso := depthSortedGOsUnderCursor detect: [:asso | selections includes: asso key]
						ifNone: nil.
			selectedAsso notNil
				ifTrue: [selectedAsso key]
				ifFalse: [depthSortedGOsUnderCursor first key]]
		ifFalse: [nil]</body>

<body package="xCAD" selector="graphicsIntersecting1:">graphicsIntersecting1: rDpD 
	"Sort according to depth (increasing z in ProjectionFrame)."

	| set geoLine dStartIntsec answer |
	set := IdentitySet new.
	drawing graphicsIntersecting: rDpD collectIn: set.
	geoLine := self projectorAt: rDpD.
	set := set collect: [:aGO | (aGO respondsTo: #isGFGraphicObject)
					ifTrue: 
						[dStartIntsec := aGO metaObject plane distXYPlaneIntersectLine: geoLine.
						aGO -&gt; dStartIntsec]
					ifFalse: ["Already aGO -&gt; depth."
						aGO]].
	answer := set asSortedCollection: [:x :y | "Make CADMarkerGO top priority. Otherwise depth sort."
				(x key isMemberOf: CADMarkerGO)
					ifTrue: [(y key isMemberOf: CADMarkerGO)
							ifTrue: [x value &lt;= y value]
							ifFalse: [true]]
					ifFalse: [(y key isMemberOf: CADMarkerGO)
							ifTrue: [false]
							ifFalse: [x value &lt;= y value]]].	"	Transcript cr; show: answer printString."
	^answer</body>

<body package="xCAD" selector="graphicsIntersecting:">graphicsIntersecting: rDpD 
	"Sort according to depth (increasing z in ProjectionFrame)."

	| set geoLine dStartIntsec answer |
	set := IdentitySet new.
	drawing graphicsIntersecting: rDpD collectIn: set.
	geoLine := self projectorAt: rDpD.
	set := set collect: [:aGO | (aGO respondsTo: #isGFGraphicObject)
					ifTrue: 
						[dStartIntsec := aGO metaObject plane distXYPlaneIntersectLine: geoLine.
						aGO -&gt; dStartIntsec]
					ifFalse: ["Already aGO -&gt; depth."
						aGO]].
	answer := set asSortedCollection: [:x :y | x key dimension ~= y key dimension
					ifTrue: ["Dimension sort."
						x key dimension &lt;= y key dimension]
					ifFalse: ["Depth sort."
						x value &lt;= y value]].
	^answer</body>

<body package="xCAD" selector="handles">handles
	^handles</body>

<body package="xCAD" selector="interface">interface
	^self</body>

<body package="xCAD" selector="jointList">jointList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem jointList: collection].
	^collection</body>

<body package="xCAD" selector="kineIJList">kineIJList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem kineIJList: collection].
	^collection</body>

<body package="xCAD" selector="markerGOat:">markerGOat: rDpD 
	| depthSortedGOs |
	depthSortedGOs := self graphicsIntersecting: rDpD.
	depthSortedGOs := depthSortedGOs select: [:assoc | assoc key isKindOf: CADMarkerGO].
	^depthSortedGOs isEmpty not
		ifTrue: [depthSortedGOs first key]
		ifFalse: [nil]</body>

<body package="xCAD" selector="markerList">markerList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a fullName &lt;= b fullName].
	geoRootItem == nil ifFalse: [geoRootItem markerList: collection].
	^collection</body>

<body package="xCAD" selector="markersIn:">markersIn: geos 
	| set |
	set := IdentitySet new.
	geos isSequenceable
		ifTrue: [geos do: [:geo | geo addMarkersIn: set]]
		ifFalse: [geos addMarkersIn: set].
	^set asOrderedCollection</body>

<body package="xCAD" selector="massMarkerList">massMarkerList
	^(self partList collect: [:part | part massMarker])
		select: [:item | item notNil]</body>

<body package="xCAD" selector="mbdSystem">mbdSystem
	^self triggerEvent: #getMbDSystem</body>

<body package="xCAD" selector="mbdSystem:">mbdSystem: mbdSystem 
	self removeActionsForEvent: #getMbDSystem.
	mbdSystem notNil
		ifTrue: 
			[mbdSystem admSystem: self.
			self
				when: #getMbDSystem
				ask: mbdSystem
				perform: #yourself]</body>

<body package="xCAD" selector="mbdUnits">mbdUnits
	^self triggerEvent: #getMbDUnits</body>

<body package="xCAD" selector="mbdUnits:">mbdUnits: mbdUnits 
	self removeActionsForEvent: #getMbDUnits.
	mbdUnits notNil ifTrue: [self
			when: #getMbDUnits
			ask: mbdUnits
			perform: #yourself]</body>

<body package="xCAD" selector="metrePerPixel">metrePerPixel
	^projectionFrame metrePerPixel</body>

<body package="xCAD" selector="motionList">motionList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem motionList: collection].
	^collection</body>

<body package="xCAD" selector="noActiveSketch">noActiveSketch
	activeSketch := nil.
	self triggerEvent: #noActiveSketch</body>

<body package="xCAD" selector="paneBoundsInDrawingCoordinates">paneBoundsInDrawingCoordinates
	^display displayPane bounds</body>

<body package="xCAD" selector="paneBoundsInDrawingCoordinates1">paneBoundsInDrawingCoordinates1
	^self paneBoundsInScrollbarCoordinates translatedBy: drawing cornerToOriginOffset negated</body>

<body package="xCAD" selector="paneBoundsInScrollbarCoordinates">paneBoundsInScrollbarCoordinates
	^display displayPane bounds</body>

<body package="xCAD" selector="partList">partList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem partList: collection].
	^collection</body>

<body package="xCAD" selector="pixelPerMetre">pixelPerMetre
	^projectionFrame pixelPerMetre</body>

<body package="xCAD" selector="projectionFrame">projectionFrame
	^projectionFrame</body>

<body package="xCAD" selector="promptUserForAssemblyName">promptUserForAssemblyName
	| assemblyList assemblyName |
	assemblyList := self assemblyList.
	assemblyName := 'Assembly&lt;1p&gt;' expandMacrosWith: assemblyList size + 1.
	assemblyName := Dialog request: 'Enter a unique assembly name.' expandMacros initialAnswer: assemblyName.
	[(assemblyList detect: [:assembly | assembly name asSymbol = assemblyName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [assemblyName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique assembly name.' expandMacrosWith: assemblyName)
						initialAnswer: assemblyName
						onCancel: ['']].
	^assemblyName</body>

<body package="xCAD" selector="promptUserForForceTorqueNameIn:">promptUserForForceTorqueNameIn: geoAssembly 
	| forceTorqueList forceTorqueName |
	forceTorqueList := geoAssembly forceTorqueList.
	forceTorqueName := 'Force&lt;1p&gt;' expandMacrosWith: forceTorqueList size + 1.
	forceTorqueName := Dialog request: ('In assembly ''&lt;1s&gt;'', enter a unique forceTorque name.' expandMacrosWith: geoAssembly name)
				initialAnswer: forceTorqueName.
	[(forceTorqueList detect: [:forceTorque | forceTorque name asSymbol = forceTorqueName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [forceTorqueName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique forceTorque name.' expandMacrosWith: forceTorqueName)
						initialAnswer: forceTorqueName
						onCancel: ['']].
	^forceTorqueName</body>

<body package="xCAD" selector="promptUserForJointNameIn:">promptUserForJointNameIn: geoAssembly 
	| jointList jointName |
	jointList := geoAssembly jointList.
	jointName := 'Joint&lt;1p&gt;' expandMacrosWith: jointList size + 1.
	jointName := Dialog request: ('In assembly ''&lt;1s&gt;'', enter a unique joint name.' expandMacrosWith: geoAssembly name)
				initialAnswer: jointName.
	[(jointList detect: [:joint | joint name asSymbol = jointName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [jointName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique joint name.' expandMacrosWith: jointName)
						initialAnswer: jointName
						onCancel: ['']].
	^jointName</body>

<body package="xCAD" selector="promptUserForKineIJNameIn:">promptUserForKineIJNameIn: geoAssembly 
	| kineIJList kineIJName |
	kineIJList := geoAssembly kineIJList.
	kineIJName := 'KineIJ&lt;1p&gt;' expandMacrosWith: kineIJList size + 1.
	kineIJName := Dialog request: ('In assembly ''&lt;1s&gt;'', enter a unique kineIJ name.' expandMacrosWith: geoAssembly name)
				initialAnswer: kineIJName.
	[(kineIJList detect: [:kineIJ | kineIJ name asSymbol = kineIJName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [kineIJName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique kineIJ name.' expandMacrosWith: kineIJName)
						initialAnswer: kineIJName
						onCancel: ['']].
	^kineIJName</body>

<body package="xCAD" selector="promptUserForMarkerNameIn:">promptUserForMarkerNameIn: geoPart 
	| markers markerName |
	markers := geoPart markers.
	markerName := 'Marker&lt;1p&gt;' expandMacrosWith: markers size + 1.
	markerName := Dialog request: ('In part ''&lt;1s&gt;'', enter a unique marker name.' expandMacrosWith: geoPart name)
				initialAnswer: markerName.
	[(markers detect: [:marker | marker name asSymbol = markerName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [markerName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique marker name.' expandMacrosWith: markerName)
						initialAnswer: markerName
						onCancel: ['']].
	^markerName</body>

<body package="xCAD" selector="promptUserForMotionNameIn:">promptUserForMotionNameIn: geoAssembly 
	| motionList motionName |
	motionList := geoAssembly motionList.
	motionName := 'Motion&lt;1p&gt;' expandMacrosWith: motionList size + 1.
	motionName := Dialog request: ('In assembly ''&lt;1s&gt;'', enter a unique motion name.' expandMacrosWith: geoAssembly name)
				initialAnswer: motionName.
	[(motionList detect: [:motion | motion name asSymbol = motionName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [motionName := Dialog
						request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique motion name.' expandMacrosWith: motionName)
						initialAnswer: motionName
						onCancel: ['']].
	^motionName</body>

<body package="xCAD" selector="promptUserForPartName">promptUserForPartName
	| partList partName |
	partList := self partList.
	partName := 'Part' , (partList size + 1) asString.
	partName := Dialog request: 'Enter a unique part name.' initialAnswer: partName.
	[(partList detect: [:part | part name asSymbol = partName asSymbol]
		ifNone: [nil]) isNil]
		whileFalse: [partName := Dialog
						request: partName asString , ' is already taken.\Enter a unique part name.' withCRs
						initialAnswer: partName
						onCancel: ['']].
	^partName</body>

<body package="xCAD" selector="promptUserForPartNameIn:">promptUserForPartNameIn: geoAssembly 
	| partList partName |
	partList := geoAssembly partList.
	partName := 'Part&lt;1p&gt;' expandMacrosWith: partList size + 1.
	partName := Dialog 
				request: ('In assembly ''&lt;1s&gt;'', enter a unique part name.' 
						expandMacrosWith: geoAssembly name)
				initialAnswer: partName.
	
	[(partList detect: 
			[:part | 
			part name ifNil: [false] ifNotNil: [:a | a asSymbol = partName asSymbol]]
		ifNone: [nil]) isNil] 
			whileFalse: 
				[partName := Dialog 
							request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique part name.' 
									expandMacrosWith: partName)
							initialAnswer: partName
							onCancel: ['']].
	^partName</body>

<body package="xCAD" selector="promptUserForRobotAxisNameIn:">promptUserForRobotAxisNameIn: geoAssembly 
	| cRobotAxis aRobotAxisName |
	cRobotAxis := geoAssembly cRobotAxis.
	aRobotAxisName := 'RobotAxis&lt;1p&gt;' expandMacrosWith: cRobotAxis size + 1.
	aRobotAxisName := Dialog 
				request: ('In assembly ''&lt;1s&gt;'', enter a unique RobotAxis name.' 
						expandMacrosWith: geoAssembly name)
				initialAnswer: aRobotAxisName.
	
	[(cRobotAxis 
		detect: [:aRobotAxis | aRobotAxis name asSymbol = aRobotAxisName asSymbol]
		ifNone: [nil]) isNil] 
			whileFalse: 
				[aRobotAxisName := Dialog 
							request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique RobotAxis name.' 
									expandMacrosWith: aRobotAxisName)
							initialAnswer: aRobotAxisName
							onCancel: ['']].
	^aRobotAxisName</body>

<body package="xCAD" selector="promptUserForSketchNameIn:">promptUserForSketchNameIn: geoPart 
	| sketchList sketchName |
	sketchList := geoPart sketchList.
	^sketchList size &lt; 1
		ifTrue: 
			[sketchName := 'Sketch&lt;1p&gt;' expandMacrosWith: sketchList size + 1.
			sketchName := Dialog request: ('In part ''&lt;1s&gt;'', enter a unique sketch name.' expandMacrosWith: geoPart name)
						initialAnswer: sketchName.
			[(sketchList detect: [:sketch | sketch name asSymbol = sketchName asSymbol]
				ifNone: [nil]) isNil]
				whileFalse: [sketchName := Dialog
								request: ('''&lt;1s&gt;'' is already taken.&lt;n&gt;Enter a unique sketch name.' expandMacrosWith: sketchName)
								initialAnswer: sketchName
								onCancel: ['']].
			sketchName]
		ifFalse: 
			[Dialog warn: 'Currently, there is a limit of only one sketch per part.&lt;n&gt;This limit will be lifted in the future.' expandMacros.
			'']</body>

<body package="xCAD" selector="rDpPxfromrSpPx:">rDpPxfromrSpPx: rSpPx 
	^rSpPx - drawing rSDPx</body>

<body package="xCAD" selector="rTopLeftOfDrawingToDrawingOriginInPixels">rTopLeftOfDrawingToDrawingOriginInPixels
	^drawing rTopLeftOfDrawingToDrawingOriginInPixels</body>

<body package="xCAD" selector="selectedGEOs">selectedGEOs
	^selectedGEOs</body>

<body package="xCAD" selector="sketchList">sketchList
	| collection |
	collection := SortedCollection sortBlock: [:a :b | a name &lt;= b name].
	geoRootItem == nil ifFalse: [geoRootItem sketchList: collection].
	^collection</body>

<body package="xCAD" selector="snapMousePoint:if:limit1:">snapMousePoint: rSpPx if: snap limit1: limit 
	| rDpPx |
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	rDpPx := drawing
				snapToGrid: rDpPx
				if: snap
				limit: limit.
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	^rDpPx</body>

<body package="xCAD" selector="snapMousePoint:if:limit:">snapMousePoint: rSpPx if: snap limit: limit 
	| rDpPx |
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	rDpPx := drawing
				snapToGrid: rDpPx
				if: snap
				limit: limit.
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	^rDpPx</body>

<body package="xCAD" selector="snaprDpPx:if:limit:">snaprDpPx: rDpPx if: snap limit: limit 
	| rDpPxnew |
	rDpPxnew := drawing
				snapToGrid: rDpPx
				if: snap
				limit: limit.
	display mousePoint: rDpPxnew.
	self newMousePoint: rDpPxnew.
	^rDpPxnew</body>

<body package="xCAD" selector="snaprSpPx:if:limit:">snaprSpPx: rSpPx if: snap limit: limit 
	| rDpPx |
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	^self
		snaprDpPx: rDpPx
		if: snap
		limit: limit</body>

<body package="xCAD" selector="soleSelection">soleSelection
	^selectedGEOs soleSelection</body>

<body package="xCAD" selector="soleSelection:">soleSelection: aGEO 
	| cadGO |
	cadGO := aGEO cadObject.
	cadGO notNil ifTrue: [self setDefaultTool; selection: cadGO].
	selectedGEOs soleSelection: aGEO</body>

<body package="xCAD" selector="timeSeries">timeSeries
	^geoRootItem timeSeries</body>

<body package="xCAD" selector="treeView">treeView
	^cadApp widgetAt: #treeViewID</body>

<body package="xCAD" selector="unbindGEO:fromCAD:">unbindGEO: aGEO fromCAD: aCAD 
	self quietlyRemoveHandlesFor: aCAD.
	aCAD damaged.
	aGEO removeAllActionsWithReceiver: aCAD.
	aCAD removeAllActionsWithReceiver: aGEO</body>

<body package="xCAD" selector="uncutGEOs:">uncutGEOs: geos 
	geos do: [:geo | self createUpdateSelectGOfor: geo]</body>

<body package="xCAD" selector="undo">undo
	"Undo the last action"

	| mem |
	(memento == nil or: [memento isEmpty]) 
		ifTrue: 
			[Dialog warn: 'No more Undo'.
			^self].
	mem := memento pop.
	self hideHandlesWhile: [(mem at: 1) restoreFrom: (mem at: 2)].
	self redraw</body>

<body package="xCAD" selector="worldFrame">worldFrame
	^worldFrame</body>

<body package="xCAD" selector="zRotationalJointAt:">zRotationalJointAt: rDpD 
	| depthSortedGOs |
	depthSortedGOs := self graphicsIntersecting: rDpD.
	depthSortedGOs := depthSortedGOs 
				select: [:assoc | assoc key isZRotational].
	^depthSortedGOs isEmpty not 
		ifTrue: [depthSortedGOs first key]
		ifFalse: 
			[self soleSelection 
				ifNotNil: [:a | a cadObject isZRotational ifTrue: [a cadObject] ifFalse: [nil]]]</body>

<body package="xCAD" selector="zTranslationalJointAt:">zTranslationalJointAt: rDpD 
	| depthSortedGOs |
	depthSortedGOs := self graphicsIntersecting: rDpD.
	depthSortedGOs := depthSortedGOs 
				select: [:assoc | assoc key isZTranslational].
	^depthSortedGOs isEmpty not 
		ifTrue: [depthSortedGOs first key]
		ifFalse: 
			[self soleSelection 
				ifNotNil: [:a | a cadObject isZTranslational ifTrue: [a cadObject] ifFalse: [nil]]]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>GEO</category>

<body package="xCAD" selector="createExtrusion">createExtrusion
	| dummyExtrudedFeature sketchedFeature notDoneFeature |
	(activeSketch notNil and: [activeSketch graphics isEmpty not])
		ifTrue: 
			[dummyExtrudedFeature := GEOExtrudedFeature basicNew.
			(CADExtrudedFeatureDialog openOn: dummyExtrudedFeature)
				ifTrue: 
					[sketchedFeature := activeSketch container.
					notDoneFeature := sketchedFeature container.
					sketchedFeature become: GEOExtrudedFeature basicNew.
					sketchedFeature := notDoneFeature becomeFeature.
					sketchedFeature sketch: activeSketch.
					sketchedFeature zStart: dummyExtrudedFeature zStart.
					sketchedFeature zEnd: dummyExtrudedFeature zEnd.
					sketchedFeature isCut: false.
					sketchedFeature part buildSolidModel.
					self noActiveSketch.
					self soleSelection: sketchedFeature part]]
		ifFalse: [Dialog warn: 'Please select or create an active sketch before extruding.']</body>

<body package="xCAD" selector="createJoint:from:to:">createJoint: symbol from: mkri to: mkrj</body>

<body package="xCAD" selector="cut">cut
	"Connectors to cut geos are also cut."

	| cutGEOs connectorList markers |
	cutGEOs := selectedGEOs 
				collect: [:geo | geo isFace ifTrue: [geo part] ifFalse: [geo]].
	connectorList := self connectorList.
	markers := self markersIn: cutGEOs.
	connectorList do: 
			[:connector | 
			((cutGEOs includes: connector) not and: [connector isConnectedTo: markers]) 
				ifTrue: [cutGEOs add: connector]].
	cutGEOs := cutGEOs 
				reject: [:geo | (geo isMemberOf: GEOCurveMarker) or: [geo isMemberOf: GEOSketch]].
	self storeMemento: (self cutMementoFor: cutGEOs) for: self.
	self noSelections.	"Clear selections before cutting to avoid problems with handles."
	self cutGEOs: cutGEOs.
	self redraw.
	self triggerEvent: #select	"To update the treeview."</body>

<body package="xCAD" selector="cutMementoFor:">cutMementoFor: aCollection 
	| mem |
	mem := GFMemento originator: self.
	aCollection do: [:each | mem addActionReceiver: each selector: #uncut].
	mem addActionSelector: #uncutGEOs: with: aCollection; addActionSelector: #repairDamage.
	^mem</body>

<body package="xCAD" selector="deleteGEORootItem">deleteGEORootItem
	geoRootItem == nil ifTrue: [^self].
	self noSelections.
	geoRootItem release.
	geoRootItem := nil.
	activeSketch := nil.
	memento := GFBoundedStack bound: 15.
	self triggerEvent: #geoRootItemDeleted</body>

<body package="xCAD" selector="editMarkerSize">editMarkerSize
	| axisLength allMarkers cadFrame |
	axisLength := Dialog prompt: 'Enter new axis length' defaultExpression: CADFrameGO AxisLength printString.
	axisLength isNil ifTrue: [^self].
	(axisLength isReal and: [axisLength positive])
		ifTrue: 
			[CADFrameGO AxisLength: axisLength.
			allMarkers := self markerList , self massMarkerList.
			allMarkers do: [:marker | (cadFrame := marker cadObject) notNil ifTrue: [cadFrame axisLength: axisLength]].
			(cadFrame := worldFrame cadObject) notNil ifTrue: [cadFrame axisLength: axisLength].
			self projectWorld]
		ifFalse: [Dialog warn: 'Axis length must be a positive number.']</body>

<body package="xCAD" selector="fromFileAssemblyRoot1">fromFileAssemblyRoot1
	"Read assembly from a file for the root item."

	| prompt fileName bos geoAssembly originalDir newDir |
	prompt := 'Enter filename to read a Assembly.  Use wildcards (*.asm) to get list of relevant Assembly files.'.
	fileName := cadApp fileName.
	fileName := fileName isNil
				ifTrue: [Dialog requestFileName: prompt default: '*.asm']
				ifFalse: 
					[originalDir := Filename currentDirectory directory.
					newDir := fileName asFilename directory.
					newDir beCurrentDirectory.
					[Dialog requestFileName: prompt default: '*.asm']
						ensure: [originalDir beCurrentDirectory]].
	fileName isEmpty not
		ifTrue: 
			[cadApp fileName: fileName.
			bos := BinaryObjectStorage onOldNoScan: fileName asFilename readStream.
			[geoAssembly := bos contents at: 1]
				valueNowOrOnUnwindDo: [bos close].
			(geoAssembly notNil and: [geoAssembly isAssembly])
				ifTrue: 
					[self deleteGEORootItem.
					self geoRootItem: geoAssembly.
					self createUpdateSelectGOfor: geoAssembly.
					self repairDamage.
					cadApp isDirty: false]
				ifFalse: [Dialog warn: 'Error reading an assembly from file.']]</body>

<body package="xCAD" selector="fromFilePartRoot">fromFilePartRoot
	"Read part from a file for the root item."

	| prompt fileName bos geoPart originalDir newDir |
	prompt := 'Enter filename to read a Part.  Use wildcards (*.prt) to get list of relevant Part files.'.
	fileName := cadApp fileName.
	fileName := fileName isNil
				ifTrue: [Dialog requestFileName: prompt default: '*.prt']
				ifFalse: 
					[originalDir := Filename currentDirectory directory.
					newDir := fileName asFilename directory.
					newDir beCurrentDirectory.
					[Dialog requestFileName: prompt default: '*.prt']
						ensure: [originalDir beCurrentDirectory]].
	fileName isEmpty not
		ifTrue: 
			[cadApp fileName: fileName.
			bos := BinaryObjectStorage onOldNoScan: fileName asFilename readStream.
			[geoPart := bos contents at: 1]
				valueNowOrOnUnwindDo: [bos close].
			(geoPart notNil and: [geoPart isPart])
				ifTrue: 
					[self deleteGEORootItem.
					self geoRootItem: geoPart.
					self createUpdateSelectGOfor: geoPart.
					cadApp isDirty: false]
				ifFalse: [Dialog warn: 'Error reading a part from file.']]</body>

<body package="xCAD" selector="insertGravity">insertGravity
	(geoRootItem notNil and: [geoRootItem isAssembly]) 
		ifTrue: [CADGravityDialog openOn: geoRootItem gravity gXYZ]
		ifFalse: [Dialog warn: 'Motion simulation needs an assembly.']</body>

<body package="xCAD" selector="insertGravity1">insertGravity1
	| dummyGravity gravity |
	(geoRootItem notNil and: [geoRootItem isAssembly])
		ifTrue: 
			[dummyGravity := geoRootItem defaultGravity.
			gravity := geoRootItem gravity.
			dummyGravity gXYZ: gravity gXYZ copy.
			(CADGravityDialog openOn: dummyGravity gXYZ)
				ifTrue: [geoRootItem gravity: dummyGravity]]
		ifFalse: [Dialog warn: 'Motion simulation needs an assembly.']</body>

<body package="xCAD" selector="insertMarker">insertMarker
	"Create a marker on a selected plane."

	| plane name geoMarker |
	(selectedGEOs isEmpty not
		and: 
			[plane := selectedGEOs soleSelection.
			plane isPlanar])
		ifTrue: 
			[name := self promptUserForMarkerNameIn: plane anyPart.
			name isEmpty not
				ifTrue: 
					[geoMarker := GEOMarker new.
					geoMarker name: name.
					plane addMarker: geoMarker.
					self createUpdateSelectGOfor: geoMarker.
					plane isFace not ifTrue: [plane release]]]
		ifFalse: [Dialog warn: 'Select a face or a plane. Then insert a new marker.']</body>

<body package="xCAD" selector="insertMarker1">insertMarker1
	"Create a marker on a selected plane."

	| plane name geoMarker markerGO |
	plane := selectedGEOs soleSelection.
	plane isPlanar
		ifTrue: 
			[name := self promptUserForMarkerNameIn: plane anyPart.
			name isEmpty not
				ifTrue: 
					[geoMarker := GEOMarker new.
					geoMarker name: name.
					plane addMarker: geoMarker.
					markerGO := self createGOfor: geoMarker.
					markerGO updateProjection: projectionFrame.
					self soleSelection: geoMarker]]
		ifFalse: [Dialog warn: 'Marker must be on a plane or face.']</body>

<body package="xCAD" selector="insertMarker2">insertMarker2
	"Create a marker on a selected plane."

	| plane name geoMarker markerGO |
	plane := selectedGEOs soleSelection.
	plane isPlanar
		ifTrue: 
			[name := self promptUserForMarkerNameIn: plane anyPart.
			name isEmpty not
				ifTrue: 
					[geoMarker := GEOMarker new.
					geoMarker name: name.
					plane addMarker: geoMarker.
					markerGO := self createGOfor: geoMarker.
					markerGO updateProjection: projectionFrame.
					self soleSelection: geoMarker.
					plane isFace not ifTrue: [plane release]]]
		ifFalse: [Dialog warn: 'Marker must be on a plane or face.']</body>

<body package="xCAD" selector="insertMarker3">insertMarker3
	"Create a marker on a selected plane."

	| plane name geoMarker |
	plane := selectedGEOs soleSelection.
	plane isPlanar
		ifTrue: 
			[name := self promptUserForMarkerNameIn: plane anyPart.
			name isEmpty not
				ifTrue: 
					[geoMarker := GEOMarker new.
					geoMarker name: name.
					plane addMarker: geoMarker.
					self createUpdateSelectGOfor: geoMarker.
					plane isFace not ifTrue: [plane release]]]
		ifFalse: [Dialog warn: 'Marker must be on a plane or face.']</body>

<body package="xCAD" selector="insertPart">insertPart
	"Create a part and the initial sketch on a selected plane."

	"OK to use the plane's refFrame since the plane is always discarded."

	| plane assembly name geoPart |
	self hasValidActiveSketch 
		ifTrue: 
			[Dialog 
				warn: 'Complete the part with an active sketch. Then insert a new part.'.
			^self].
	(selectedGEOs isEmpty not and: 
			[plane := selectedGEOs soleSelection.
			plane isPlanar and: [plane container isAssembly]]) 
		ifTrue: 
			[assembly := plane assembly.
			name := self promptUserForPartNameIn: assembly.
			name isEmpty not 
				ifTrue: 
					[geoPart := GEOPart new.
					geoPart name: name.
					assembly addAnyPart: geoPart.
					self createUpdateSelectGOfor: geoPart.	"
					Now select a corresponding plane on the part."
					self selectPlane: plane refFrame aAFf.
					plane release]]
		ifFalse: 
			[Dialog warn: 'Select an assembly. Select a plane. Then insert a new part']</body>

<body package="xCAD" selector="insertPartFile">insertPartFile
	"Create a part and the initial sketch on a selected plane."
	"OK to use the plane's refFrame since the plane is always 
	discarded."

	| plane assembly name titleString filterArray filenameString newName bos geoPart prompt originalDir newDir |
	self hasValidActiveSketch
		ifTrue: 
			[Dialog warn: 'Complete the part with an active sketch. Then insert a new part.'.
			^self].
	(selectedGEOs isEmpty not
		and: 
			[plane := selectedGEOs soleSelection.
			plane isPlanar and: [plane container isAssembly]])
		ifTrue: 
			[assembly := plane assembly.
			name := self promptUserForPartNameIn: assembly.
			name isEmpty not
				ifTrue: 
					[(('win32*' match: OSHandle currentPlatformID)
						or: ['unix*linux*' match: OSHandle currentPlatformID])
						ifTrue: 
							[titleString := 'Insert a Part'.
							filterArray := OrderedCollection new.
							filterArray add: (CommonFileFilter filter: '*.prt' description: '*.prt  (Part)').
							filterArray add: (CommonFileFilter filter: '*.*' description: '*.*  (All)').
							filenameString := nil.
							filenameString := filenameString isNil
										ifTrue: ['']
										ifFalse: [filenameString].
							newName := CommonFileSelectionDialog
										openTitle: titleString
										filters: filterArray
										filename: filenameString
										mustExist: true]
						ifFalse: 
							[prompt := 'Enter filename to read a Part.  Use wildcards (*.prt) to get list of relevant Part files.'.
							newName := cadApp fileName isNil
										ifTrue: [Dialog requestFileName: prompt default: '*.prt']
										ifFalse: 
											[originalDir := Filename currentDirectory directory.
											newDir := cadApp fileName asFilename directory.
											newDir beCurrentDirectory.
											[Dialog requestFileName: prompt default: '*.prt']
												ensure: [originalDir beCurrentDirectory]]].
					(newName notNil and: [newName isEmpty not])
						ifTrue: 
							[bos := BinaryObjectStorage onOldNoScan: newName asFilename readStream.
							[geoPart := bos contents at: 1]
								valueNowOrOnUnwindDo: [bos close].
							(geoPart notNil and: [geoPart isPart])
								ifTrue: 
									[geoPart name: name.
									assembly addAnyPart: geoPart.
									geoPart refFrame rFfF: plane refFrame rFfF aAFf: plane refFrame aAFf.
									self createUpdateSelectGOfor: geoPart.
									plane release]
								ifFalse: [Dialog warn: 'Error reading an assembly from file.']]]]
		ifFalse: [Dialog warn: 'Select an assembly. Select a plane. Then insert a new part']</body>

<body package="xCAD" selector="insertSketch">insertSketch
	"Create a sketch on a selected plane."

	| plane part name newSketch newFeature |
	self hasValidActiveSketch
		ifTrue: 
			[Dialog warn: 'Complete the part with an active sketch before inserting another sketch.'.
			^self].
	(selectedGEOs isEmpty not
		and: 
			[plane := selectedGEOs soleSelection.
			plane isPlanar and: [plane container isPart]])
		ifTrue: 
			[part := plane part.
			name := self promptUserForSketchNameIn: part.
			name isEmpty
				ifFalse: 
					[newSketch := GEOSketch new.
					newSketch refFrame: plane refFrame copy.
					newSketch name: name.
					newFeature := GEOSketchedFeature new.
					newFeature sketch: newSketch.
					part addFeature: newFeature.
					self activeSketch: newSketch.
					plane release]]
		ifFalse: [Dialog warn: 'Select a part. Select a plane. Then insert a new sketch']</body>

<body package="xCAD" selector="newAssemblyRoot">newAssemblyRoot
	"Create a new assembly for the root item."

	| name geoAssembly |
	self deleteGEORootItem.
	name := self promptUserForAssemblyName.
	name isEmpty not
		ifTrue: 
			[cadApp fileName: name asString , '.asm'.
			cadApp isDirty: true.
			geoAssembly := GEOAssembly new.
			geoAssembly name: name.
			self geoRootItem: geoAssembly.
			self createUpdateSelectGOfor: geoAssembly.
			self repairDamage]</body>

<body package="xCAD" selector="newPartRoot">newPartRoot
	"Create a new part for the root item."

	| name geoPart |
	name := self promptUserForPartName.
	name isEmpty not
		ifTrue: 
			[cadApp fileName: name asString , '.prt'.
			cadApp isDirty: true.
			geoPart := GEOPart new.
			geoPart name: name.
			self deleteGEORootItem.
			self geoRootItem: geoPart.
			self createUpdateSelectGOfor: geoPart]</body>

<body package="xCAD" selector="noSelections">noSelections
	self hideHandles.
	selections do: [:each | each deselect].
	selections := OrderedCollection new.
	handles := OrderedCollection new.
	hideHandles := 0.
	selectedGEOs emptySelf.
	self triggerEvent: #deselect</body>

<body package="xCAD" selector="removeGEO:">removeGEO: aGEO 
	geoRootItem removeGEO: aGEO</body>

<body package="xCAD" selector="selectActiveSketch:">selectActiveSketch: sketch 
	self hasValidActiveSketch
		ifTrue: 
			[Dialog warn: 'Complete the part with an active sketch before selecting another sketch.'.
			^self].
	(Dialog
		choose: 'Selecting the sketch will delete its associated feature &lt;n&gt;and make it active for editing.' expandMacros
		labels: (Array with: 'continue' with: 'stop')
		values: #(true false)
		default: true)
		ifTrue: [self activeSketch: sketch]</body>

<body package="xCAD" selector="selections:">selections: aCollection 
	self noSelections.
	self addHandlesForAll: aCollection.
	self showHandles.
	aCollection do: [:aGO | selectedGEOs add: aGO metaObject].
	self triggerEvent: #select</body>

<body package="xCAD" selector="zoomIn">zoomIn
	"Use delay to make the menu item blink."

	(Delay forMilliseconds: 10) wait.
	self selectTool: (CADZoomInTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				name: 'Zoom In')</body>

<body package="xCAD" selector="zoomOut">zoomOut
	| rDpanePx rPcenterP rOcenterO pixelPerMetre |
	rDpanePx := self paneBoundsInDrawingCoordinates.
	projectionFrame := self projectionFrame.
	rPcenterP := projectionFrame 
				xyPlaneIntersectLine: (self projectorAt: rDpanePx center).
	rOcenterO := projectionFrame rOpOfromrfpf: rPcenterP.
	pixelPerMetre := self pixelPerMetre * 0.5d.
	projectionFrame rFfF: rOcenterO pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self noSelections.
	self setDefaultTool</body>

<body package="xCAD" selector="zoomOut1">zoomOut1
	| rDpanePx rPcenterP rOcenterO pixelPerMetre |
	rDpanePx := self paneBoundsInDrawingCoordinates.
	projectionFrame := self projectionFrame.
	rPcenterP := projectionFrame xyPlaneIntersectLine: (self projectorAt: rDpanePx center).
	rOcenterO := projectionFrame rOpOfromrfpf: rPcenterP.
	pixelPerMetre := self pixelPerMetre * 0.5d.
	projectionFrame rFfF: rOcenterO pixelPerMetre: pixelPerMetre.
	self centerPaneAtDrawingPoint: 0 @ 0.
	self displayAll.
	self noSelections.
	self setDefaultTool</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>projection</category>

<body package="xCAD" selector="projectionAxis">projectionAxis
	^projectionFrame aAOf timesFullColumn: (StMFullColumn 
				with: 0.0d
				with: 0.0d
				with: 1.0d)</body>

<body package="xCAD" selector="projectionVertical">projectionVertical
	^projectionFrame aAOf timesFullColumn: (StMFullColumn 
				with: 0.0d
				with: -1.0d
				with: 0.0d)</body>

<body package="xCAD" selector="projectorAt:">projectorAt: rDpPx 
	| rPpP rPpPz projector |
	rPpP := projectionFrame rPpPfromrDpPx: rDpPx.
	rPpPz := rPpP copy.
	rPpPz at: 3 put: 1.0d.
	projector := GEOLine start: rPpP end: rPpPz.
	projector refFrame: projectionFrame.
	^projector</body>

<body package="xCAD" selector="projectWorld">projectWorld
	drawing damageAll.
	drawing updateProjection: projectionFrame</body>

<body package="xCAD" selector="projectWorldFrame">projectWorldFrame
	| worldFrameGO |
	worldFrameGO := self createGOfor: worldFrame.
	worldFrameGO updateProjection: projectionFrame</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>modeling</category>

<body package="xCAD" selector="createGOfor:">createGOfor: geo 
	| cadClass |
	cadClass := self cadClassFor: geo class.
	^cadClass createGOfor: geo</body>

<body package="xCAD" selector="createGOsFor:">createGOsFor: geos 
	^geos collect: [:geo | self createGOfor: geo]</body>

<body package="xCAD" selector="createUpdateSelectGOfor:">createUpdateSelectGOfor: geo 
	| cadClass cadGO |
	cadClass := self cadClassFor: geo class.
	cadGO := cadClass createGOfor: geo.
	cadGO updateProjection: projectionFrame.
	self soleSelection: geo.
	^cadGO</body>

<body package="xCAD" selector="postBuildSolidModelFrom:">postBuildSolidModelFrom: geoPart 
	cadApp isDirty: true</body>

<body package="xCAD" selector="preBuildSolidModelFrom:">preBuildSolidModelFrom: geoPart 
	"Do nothing."</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>testing</category>

<body package="xCAD" selector="hasValidActiveSketch">hasValidActiveSketch
	^activeSketch notNil and: [self sketchList includes: activeSketch]</body>

<body package="xCAD" selector="isInterface">isInterface
	^true</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>output</category>

<body package="xCAD" selector="getString:">getString: string 
	^cadApp textCollector getString: string</body>

<body package="xCAD" selector="logContactForce:">logContactForce: double 
	self logString: #'ADM: \Contact force = %1' withArgument: (double * self mbdUnits force) asFloat printString</body>

<body package="xCAD" selector="logImpactVelocity:">logImpactVelocity: double 
	self logString: #'ADM: \Impact velocity = %1' withArgument: (double * self mbdUnits velocity) asFloat printString</body>

<body package="xCAD" selector="logSeparationDistance:">logSeparationDistance: double 
	self logString: #'ADM: \Curve-curve separation = %1' withArgument: (double * self mbdUnits length) asFloat printString</body>

<body package="xCAD" selector="logString:">logString: string 
	cadApp textCollector logString: string</body>

<body package="xCAD" selector="logString:withArgument:">logString: string withArgument: string1 
	cadApp textCollector logString: string withArgument: string1</body>

<body package="xCAD" selector="logString:withArguments:">logString: string withArguments: arrayOfStrings 
	cadApp textCollector logString: string withArguments: arrayOfStrings</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>control</category>

<body package="xCAD" selector="button1DoubleClick1:">button1DoubleClick1: rSpPx 
	| rDpPx tool |
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton1DoubleClick: rDpPx].
	^tool button1DoubleClick: rDpPx</body>

<body package="xCAD" selector="button1DoubleClick:">button1DoubleClick: rDpPx 
	| tool |
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton1DoubleClick: rDpPx].
	^tool button1DoubleClick: rDpPx</body>

<body package="xCAD" selector="button1Down1:">button1Down1: rSpPx 
	| rDpPx tool |
	self halt.
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton1Down: rDpPx].
	^[tool button1Down: rDpPx]
		on: NearParallelIntersectionError do: [:ex | ex return]</body>

<body package="xCAD" selector="button1Down:">button1Down: rDpPx 
	| tool |
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton1Down: rDpPx].
	^[tool button1Down: rDpPx]
		on: NearParallelIntersectionError do: [:ex | ex return]</body>

<body package="xCAD" selector="button2Down1:">button2Down1: rSpPx 
	| rDpPx tool |
	rDpPx := self rDpPxfromrSpPx: rSpPx.
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton2Down: rDpPx].
	^tool button2Down: rDpPx</body>

<body package="xCAD" selector="button2Down:">button2Down: rDpPx 
	| tool |
	display mousePoint: rDpPx.
	self newMousePoint: rDpPx.
	(tool := self activeTool) == nil ifTrue: [^self defaultButton2Down: rDpPx].
	^tool button2Down: rDpPx</body>

<body package="xCAD" selector="popupMenu">popupMenu
	| aGO |
	self soleSelection ifNil: 
			[self aGraphicViewPopupMenu 
				ifNotNil: [:aMenu | (aMenu startUpForView: self displayPane) evaluateIfNoTarget: self]]
		ifNotNil: 
			[:geoItem | 
			(aGO := geoItem cadObject) ifNotNil: 
					[:cadObject | 
					cadObject aGraphicViewPopupMenu 
						ifNotNil: [:aMenu | (aMenu startUpForView: self displayPane) evaluateIfNoTarget: aGO]]].
	self redraw</body>

<body package="xCAD" selector="popupMenu1">popupMenu1
	| pane drawingMenu cadObjectMenu aGO myPerformer |
	pane := self displayPane.
	drawingMenu := drawing menu 
				ifNotNil: [:menu | menu == #noMenu ifTrue: [nil] ifFalse: [menu]].
	cadObjectMenu := self soleSelection ifNotNil: 
					[:geoItem | 
					(aGO := geoItem cadObject) ifNotNil: 
							[:cadObject | 
							cadObject menu 
								ifNotNil: [:menu | menu == #noMenu ifTrue: [nil] ifFalse: [menu]]]].
	drawingMenu ifNotNil: 
			[cadObjectMenu ifNil: 
					[myPerformer := drawing triggerEvent: #getMenuPerformer ifNotHandled: [self].
					(drawingMenu startUpForView: pane) evaluateIfNoTarget: myPerformer]
				ifNotNil: 
					[cadObjectMenu addItemGroup: (Array 
								with: ((MenuItem labeled: self menuLabel) submenu: drawingMenu)).
					(cadObjectMenu startUpForView: pane) evaluateIfNoTarget: aGO].
			self redraw]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>DYN</category>

<body package="xCAD" selector="animateFrame2:">animateFrame2: integer 
	geoRootItem updateForFrame: integer.
	geoRootItem refFrame quietlyChanged.
	display projectAndAnimateFrame</body>

<body package="xCAD" selector="animateFrame3:">animateFrame3: integer 
	geoRootItem updateForFrame: integer.
	geoRootItem refFrame calcAll.
	display projectAndAnimateFrame</body>

<body package="xCAD" selector="animateFrame:">animateFrame: integer 
	geoRootItem updateForFrame: integer.
	geoRootItem refFrame quietlyChanged.
	display projectAndAnimateFrame</body>

<body package="xCAD" selector="cadAnimateSeries:">cadAnimateSeries: series 
	series do: [:i | (geoRootItem canUpdateForFrame: i)
			ifFalse: 
				[self halt.
				^false]].
	^true</body>

<body package="xCAD" selector="canUpdateForFrame:">canUpdateForFrame: integer 
	^geoRootItem canUpdateForFrame: integer</body>

<body package="xCAD" selector="createAllowZRotation">createAllowZRotation
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADAllowZRotationGO
			name: 'AllowZRotation')</body>

<body package="xCAD" selector="createDynamicForceTorqueGeneral">createDynamicForceTorqueGeneral
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: StCAD.ForceTorqueGeneralGO
			name: 'GeneralForceTorque')</body>

<body package="xCAD" selector="createDynamicsForceTorqueInLine">createDynamicsForceTorqueInLine
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: StCAD.ForceTorqueInLineGO
			name: 'InLineForce')</body>

<body package="xCAD" selector="createJointAngle">createJointAngle
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADAngleJointGO
				name: 'JointAngle')</body>

<body package="xCAD" selector="createJointConstantVelocityZ">createJointConstantVelocityZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADConstantVelocityJointGO
			name: 'JointConstantVelocityZ')</body>

<body package="xCAD" selector="createJointCurveOnCurve">createJointCurveOnCurve
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADCVCVJointGO
			name: 'JointCurveOnCurve')</body>

<body package="xCAD" selector="createJointCylindricalZ">createJointCylindricalZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADCylindricalJointGO
			name: 'JointCylindricalZ')</body>

<body package="xCAD" selector="createJointCylSph">createJointCylSph
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADCylSphJointGO
				name: 'JointCylSph')</body>

<body package="xCAD" selector="createJointFixed">createJointFixed
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADFixedJointGO
			name: 'JointFixed')</body>

<body package="xCAD" selector="createJointGear">createJointGear
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADGearJointGO
				name: 'JointGear')</body>

<body package="xCAD" selector="createJointLineInPlane">createJointLineInPlane
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADLineInPlaneJointGO
				name: 'JointLineInPlane')</body>

<body package="xCAD" selector="createJointLineInPlaneXY">createJointLineInPlaneXY
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADLineInPlaneJointGO
				name: 'JointLineInPlaneXY')</body>

<body package="xCAD" selector="createJointNoRotation">createJointNoRotation
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADNoRotationJointGO
			name: 'JointNoRotation')</body>

<body package="xCAD" selector="createJointParallelGear">createJointParallelGear
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADParallelGearJointGO
				name: 'JointParallelGear')</body>

<body package="xCAD" selector="createJointParallelZ">createJointParallelZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADParallelAxesJointGO
			name: 'JointParallelZ')</body>

<body package="xCAD" selector="createJointPerpendicularZ">createJointPerpendicularZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADPerpendicularJointGO
			name: 'JointPerpendicularZ')</body>

<body package="xCAD" selector="createJointPlanarXY">createJointPlanarXY
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADPlanarJointGO
			name: 'JointPlanarXY')</body>

<body package="xCAD" selector="createJointPointInLineZ">createJointPointInLineZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADPointInLineJointGO
			name: 'JointPointInLineZ')</body>

<body package="xCAD" selector="createJointPointInPlaneXY">createJointPointInPlaneXY
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADPointInPlaneJointGO
			name: 'JointPointInPlaneXY')</body>

<body package="xCAD" selector="createJointRackXAndPinionZ">createJointRackXAndPinionZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADRackPinJointGO
			name: 'JointRackXAndPinionZ')</body>

<body package="xCAD" selector="createJointRevCyl">createJointRevCyl
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADRevCylJointGO
				name: 'JointRevCyl')</body>

<body package="xCAD" selector="createJointRevoluteZ">createJointRevoluteZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADRevoluteJointGO
			name: 'JointRevoluteZ')</body>

<body package="xCAD" selector="createJointScrewZ">createJointScrewZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADScrewJointGO
			name: 'JointScrewZ')</body>

<body package="xCAD" selector="createJointSpherical">createJointSpherical
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADSphericalJointGO
			name: 'JointSpherical')</body>

<body package="xCAD" selector="createJointSphSph">createJointSphSph
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADSphSphJointGO
				name: 'JointSphSph')</body>

<body package="xCAD" selector="createJointTranslationalZ">createJointTranslationalZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADTranslationalJointGO
			name: 'JointTranslationalZ')</body>

<body package="xCAD" selector="createJointUniversalZ">createJointUniversalZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADUniversalJointGO
			name: 'JointUniversalZ')</body>

<body package="xCAD" selector="createKineIJ">createKineIJ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADKineIJGO
			name: 'KineIJ')</body>

<body package="xCAD" selector="createKinematicIJ">createKinematicIJ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADKineIJGO
			name: 'KinematicIJ')</body>

<body package="xCAD" selector="createMotionGeneral">createMotionGeneral
	self selectTool: (CADCreationTool 
				icon: (GFTool stockIconFor: 'Line')
				cursor: self gfCursorClass crossHair
				class: CADGeneralMotionGO
				name: 'MotionGeneral')</body>

<body package="xCAD" selector="createMotionRotationalZ">createMotionRotationalZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADRotationalMotionGO
			name: 'MotionRotationalZ')</body>

<body package="xCAD" selector="createMotionTranslationalZ">createMotionTranslationalZ
	self selectTool: (CADCreationTool
			icon: (GFTool stockIconFor: 'Line')
			cursor: self gfCursorClass crossHair
			class: CADTranslationalMotionGO
			name: 'MotionTranslationalZ')</body>

<body package="xCAD" selector="followPart:">followPart: aGEOPart 
	| simulationData mbdSystem aaSimulationData |
	simulationData := geoRootItem aSimulationData.
	self hideHandles.
	mbdSystem := MbDSystem new.
	self mbdSystem: mbdSystem.
	
	[aaSimulationData := simulationData copy.
	aaSimulationData tend: aaSimulationData tstart.
	geoRootItem aSimulationData: aaSimulationData.
	[mbdSystem perform: #followPart: with: aGEOPart] 
		on: SimulationStoppingError
		do: [:ex | ex return]] 
			ensure: 
				[geoRootItem aSimulationData: simulationData.
				self unhideHandles.
				self mbdSystem: nil]</body>

<body package="xCAD" selector="outputFor:">outputFor: analysisType 
	"Yield process at the end of output so that current process may be aborted safely."

	((analysisType == #DYNAMIC or: [analysisType == #'INITIAL CONDITIONS'])
		or: [analysisType == #STATIC])
		ifTrue: 
			[geoRootItem updateFromMbD.
			geoRootItem refFrame changed.
			self repairDamage]
		ifFalse: [analysisType == #INPUT
				ifTrue: [geoRootItem storeInputFromMbD]
				ifFalse: [analysisType == #DISCONTINUITY ifTrue: [geoRootItem storeDiscontinuityFromMbD]]].
	Processor yield</body>

<body package="xCAD" selector="performSimulation:">performSimulation: symbol 
	| choices values simulationData dummy mbdSystem elapsedSeconds initialState |
	choices := OrderedCollection new.
	values := OrderedCollection new.
	choices add: 'previous input state'.
	values add: [self updateFromInputState].
	choices add: 'initial assembled state'.
	values add: [self updateFromInitiallyAssembledState].
	choices add: 'current state'.
	values add: [].
	initialState := Dialog 
				choose: 'Which input state do you want \to use for the current simulation?' 
						withCRs
				fromList: choices
				values: values
				lines: 4
				cancel: nil.
	initialState notNil 
		ifTrue: 
			[simulationData := geoRootItem aSimulationData.
			dummy := simulationData == nil 
						ifTrue: [GEOSimulationData new]
						ifFalse: [simulationData copy].
			(CADSimulationDialog openOn: dummy) 
				ifTrue: 
					[initialState value.
					geoRootItem storeInputState.
					mbdProcess := 
							[cadApp textCollectorWindowRaise.
							self hideHandles.
							geoRootItem aSimulationData: dummy.
							mbdSystem := MbDSystem new.
							self mbdSystem: mbdSystem.
							self logString: #'ADM \\\Starting Simulation.'.
							elapsedSeconds := Time secondsToRun: 
											[[mbdSystem perform: symbol] on: SimulationStoppingError
												do: [:ex | ex return]].
							self logString: #'ADM \Elapsed time is %1 seconds.'
								withArgument: elapsedSeconds printString.
							self mbdSystem: nil.
							self unhideHandles] 
									forkAt: Processor userBackgroundPriority]]</body>

<body package="xCAD" selector="postMbDrun">postMbDrun
	geoRootItem deleteMbD</body>

<body package="xCAD" selector="preMbDrun">preMbDrun
	geoRootItem calcCharacteristicDimensions.
	geoRootItem deleteMbD.
	geoRootItem createMbD.
	geoRootItem mbdObject asFixed</body>

<body package="xCAD" selector="startDynamic">startDynamic
	self performSimulation: #runDYNAMIC</body>

<body package="xCAD" selector="startKinematic">startKinematic
	self performSimulation: #runKINEMATIC</body>

<body package="xCAD" selector="startQuasiStatic">startQuasiStatic
	"
	Convergence is fragile for quasistatic analysis.
	When there is no convergence, the aA matrices are no longer valid rotation matrices. So all geometry is no longer correct. Condition the aA matrices to avoid the problem.
	"

	self performSimulation: #runSTATICS.
	(geoRootItem refFrame)
		conditionA;
		changed.
	self repairDamage</body>

<body package="xCAD" selector="startQuasiStatic1">startQuasiStatic1
	| simulationData dummy mbdSystem elapsedSeconds |
	simulationData := geoRootItem aSimulationData.
	dummy := simulationData == nil
				ifTrue: [GEOSimulationData new]
				ifFalse: [simulationData copy].
	(CADSimulationDialog openOn: dummy)
		ifTrue: [mbdProcess := 
					[cadApp textCollectorWindowRaise.
					self hideHandles.
					geoRootItem aSimulationData: dummy.
					mbdSystem := MbDSystem new.
					self mbdSystem: mbdSystem.
					elapsedSeconds := (Time millisecondsToRun: [mbdSystem runSTATICS])
								// 1000.
					self logString: #'ADM \Elapsed time is %1 seconds.' withArgument: elapsedSeconds printString.
					self unhideHandles]
						forkAt: Processor userBackgroundPriority]</body>

<body package="xCAD" selector="startQuasiStatic2">startQuasiStatic2
	self performSimulation: #runSTATICS</body>

<body package="xCAD" selector="startTransient">startTransient
	self performSimulation: #runTRANSIENT</body>

<body package="xCAD" selector="startTransient1">startTransient1
	| simulationData dummy mbdSystem elapsedSeconds |
	simulationData := geoRootItem aSimulationData.
	dummy := simulationData == nil
				ifTrue: [GEOSimulationData new]
				ifFalse: [simulationData copy].
	(CADSimulationDialog openOn: dummy)
		ifTrue: [mbdProcess := 
					[cadApp textCollectorWindowRaise.
					self hideHandles.
					geoRootItem aSimulationData: dummy.
					mbdSystem := MbDSystem new.
					self mbdSystem: mbdSystem.
					elapsedSeconds := (Time millisecondsToRun: [mbdSystem runTRANSIENT])
								// 1000.
					self logString: #'ADM \Elapsed time is %1 seconds.' withArgument: elapsedSeconds printString.
					self unhideHandles]
						forkAt: Processor userBackgroundPriority]</body>

<body package="xCAD" selector="stopSimulation">stopSimulation
	"The garbage can cursor persists when this command is executed during garbage collection."
	"'Cursor normal show' forces a normal cursor."
	""

	| sem |
	mbdProcess == nil
		ifFalse: 
			[sem := Semaphore new.
			
			[mbdProcess terminate.
			mbdProcess := nil.
			sem signal]
				forkAt: mbdProcess priority.
			sem wait.
			Cursor normal show.
			self unhideHandles]</body>

<body package="xCAD" selector="updateForFrame1:">updateForFrame1: integer 
	geoRootItem updateForFrame: integer.
	geoRootItem refFrame changed.
	self repairDamage</body>

<body package="xCAD" selector="updateForFrame:">updateForFrame: integer 
	geoRootItem updateForFrame: integer.
	geoRootItem refFrame calcAll.
	drawing damageAll.
	drawing quietlyUpdateProjection: projectionFrame.
	self repairDamage</body>

<body package="xCAD" selector="updateFromInitiallyAssembledState">updateFromInitiallyAssembledState
	geoRootItem updateFromInitiallyAssembledState.
	geoRootItem refFrame changed.
	self repairDamage</body>

<body package="xCAD" selector="updateFromInputState">updateFromInputState
	geoRootItem updateFromInputState.
	geoRootItem refFrame changed.
	self repairDamage</body>

<body package="xCAD" selector="useCollisionTrialStepStats:">useCollisionTrialStepStats: stats 
	| mbdUnits impulse array |
	mbdUnits := self mbdUnits.
	impulse := mbdUnits force * mbdUnits time.
	array := Array new: 6.
	array at: 1 put: (stats at: #istep) printString.
	array at: 2 put: ((stats at: #t)
			* impulse) asFloat printString.
	array at: 3 put: (stats at: #order) printString.
	array at: 4 put: ((stats at: #h)
			* impulse) asFloat printString.
	array at: 5 put: (stats at: #corIterNo) printString.
	array at: 6 put: (stats at: #truncError) asFloat printString.
	self logString: #'ADM: \%1 , imp=%2 , o=%3 , dimp=%4 , it=%5 , e=%6' withArguments: array</body>

<body package="xCAD" selector="useDynTrialStepStats:">useDynTrialStepStats: stats 
	| mbdUnits time array |
	mbdUnits := self mbdUnits.
	time := mbdUnits time.
	array := Array new: 6.
	array at: 1 put: (stats at: #istep) printString.
	array at: 2 put: ((stats at: #t) * time) asFloat printString.
	array at: 3 put: (stats at: #order) printString.
	array at: 4 put: ((stats at: #h) * time) asFloat printString.
	array at: 5 put: (stats at: #corIterNo) printString.
	array at: 6
		put: ((stats at: #truncError) ifNotNil: [:a | a asFloat]) printString.
	self logString: #'ADM: \%1 , t=%2 , o=%3 , h=%4 , it=%5 , e=%6'
		withArguments: array</body>

<body package="xCAD" selector="useKineTrialStepStats:">useKineTrialStepStats: stats 
	self useDynTrialStepStats: stats</body>

<body package="xCAD" selector="zeroAllVelocities">zeroAllVelocities
	self partList do: [:part | part zeroVelocities]</body>
</methods>

<methods>
<class-id>StCAD.CADDrawingInterface</class-id> <category>rendering</category>

<body package="xCAD" selector="aParallelCameraWithBounds:">aParallelCameraWithBounds: aRect 
	^projectionFrame aParallelCameraWithBounds: aRect
		inPreferredRect: drawing drawingRect</body>

<body package="xCAD" selector="aPerspectiveCameraWithBounds:">aPerspectiveCameraWithBounds: aRect 
	^projectionFrame aPerspectiveCameraWithBounds: aRect</body>

<body package="xCAD" selector="removeDisplayList">removeDisplayList
	geoRootItem ifNotNil: [:aAssembly | aAssembly removeDisplayList]</body>

<body package="xCAD" selector="renderOn:">renderOn: aRenderingContext 
	worldFrame renderOn: aRenderingContext.
	geoRootItem notNil ifTrue: [geoRootItem renderOn: aRenderingContext]</body>
</methods>


<methods>
<class-id>StCAD.CADGearJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOGearJoint</body>
</methods>

<methods>
<class-id>StCAD.CADGearJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADGearJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADGearDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADGearJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'gear'</body>
</methods>


<methods>
<class-id>StCAD.CADUniversalJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOUniversalJoint</body>
</methods>


<methods>
<class-id>StCAD.CADUniversalJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'uni'</body>
</methods>


<methods>
<class-id>StCAD.CADSphSphDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Spherical Spherical Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 61 27 ) 
					#label: 'distance from I to J' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 186 24 367 55 ) 
					#model: #distanceIJ 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueGeneralGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^StCAD.StGeo.ForceTorqueGeneral</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueGeneralGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="issueWarning:">issueWarning: anInterface 
	(Dialog confirm: 'Select a marker and drag to connect to another marker.\Do you wish to cancel the GeneralForceTorque Tool?' withCRs)
		ifTrue: [anInterface setDefaultTool]</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueGeneralGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'ftg'</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueGeneralGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aFIeKe">aFIeKe
	| cadUnits aFIeKe geoTime newFIeKei set |
	cadUnits := self cadUnits.
	aFIeKe := self metaObject aFIeKe.
	^aFIeKe collect: [:aFIeKei | aFIeKei isNil
			ifTrue: [StCAD.StMath.BasicUserFunction
					with: ''
					myUnit: cadUnits force
					units: cadUnits]
			ifFalse: [aFIeKei isUserFunction
					ifTrue: [aFIeKei]
					ifFalse: 
						["For backward compatibility"
						geoTime := self geoTime.
						newFIeKei := (aFIeKei substitute: geoTime with: geoTime / cadUnits time)
									/ cadUnits force.
						set := Set new.
						set add: geoTime.
						newFIeKei := newFIeKei expandUntil: set.
						newFIeKei := newFIeKei simplifyUntil: set.
						StCAD.StMath.BasicUserFunction
							with: newFIeKei cadString
							myUnit: cadUnits force
							units: cadUnits]]]</body>

<body package="xCAD" selector="aTIeKe">aTIeKe
	| cadUnits aTIeKe geoTime newTIeKei set |
	cadUnits := self cadUnits.
	aTIeKe := self metaObject aTIeKe.
	^aTIeKe collect: [:aTIeKei | aTIeKei isNil
			ifTrue: [StCAD.StMath.BasicUserFunction
					with: ''
					myUnit: cadUnits torque
					units: cadUnits]
			ifFalse: [aTIeKei isUserFunction
					ifTrue: [aTIeKei]
					ifFalse: 
						["For backward compatibility"
						geoTime := self geoTime.
						newTIeKei := (aTIeKei substitute: geoTime with: geoTime / cadUnits time)
									/ cadUnits torque.
						set := Set new.
						set add: geoTime.
						newTIeKei := newTIeKei expandUntil: set.
						newTIeKei := newTIeKei simplifyUntil: set.
						StCAD.StMath.BasicUserFunction
							with: newTIeKei cadString
							myUnit: cadUnits torque
							units: cadUnits]]]</body>

<body package="xCAD" selector="promptForFunction">promptForFunction
	ForceTorqueGeneralDialog openOn: self</body>
</methods>


<methods>
<class-id>StCAD.ArrayedFunctionDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Title' 
			#min: #(#{Core.Point} 640 480 ) 
			#max: #(#{Core.Point} 640 480 ) 
			#bounds: #(#{Graphics.Rectangle} 351 240 991 720 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.0203125 0 0.593886 0 0.979687 0 0.89083 ) 
					#name: #eqnTextID 
					#model: #eqnText 
					#style: #system 
					#tabRequiresControl: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.25 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton1 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton2 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.75 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton3 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.0240175 ) 
					#name: #RadioButton1 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction1 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel1 
					#select: #function1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.0764192 ) 
					#name: #RadioButton2 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction2 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel2 
					#select: #function2 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.128821 ) 
					#name: #RadioButton3 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction3 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel3 
					#select: #function3 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.181223 ) 
					#name: #RadioButton4 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction4 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel4 
					#select: #function4 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.233624 ) 
					#name: #RadioButton5 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction5 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel5 
					#select: #function5 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.286026 ) 
					#name: #RadioButton6 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction6 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel6 
					#select: #function6 ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.556768 0.5 0.5 ) 
					#name: #userInputLabelID 
					#label: 'User Input Function' ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 26 157 ) 
					#name: #Label2 
					#label: 'Ref Frame' ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 94 158 ) 
					#name: #RadioButton7 
					#model: #markerk 
					#label: 'I' 
					#select: #I ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 133 158 ) 
					#name: #RadioButton8 
					#model: #markerk 
					#label: 'J' 
					#select: #J ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 174 158 ) 
					#name: #RadioButton9 
					#model: #markerk 
					#label: 'O' 
					#select: #O ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.0174672 0 0.967187 0 0.069869 ) 
					#name: #function1ID 
					#model: #function1 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.069869 0 0.967187 0 0.122271 ) 
					#name: #function2ID 
					#model: #function2 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.122271 0 0.967187 0 0.174672 ) 
					#name: #function3ID 
					#model: #function3 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.174672 0 0.967187 0 0.227074 ) 
					#name: #function4ID 
					#model: #function4 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.227074 0 0.967187 0 0.279476 ) 
					#name: #function5ID 
					#model: #function5 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.279476 0 0.967187 0 0.331878 ) 
					#name: #function6ID 
					#model: #function6 
					#isReadOnly: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 3 0.416666 0 1.0 35 0.416666 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.ArrayedFunctionDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'All' 
							#nameKey: #menuExplainAllID 
							#value: #menuExplainAll ) ) #(1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Function' 
				#nameKey: #menuFunctionID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Variable' 
				#nameKey: #menuVariableID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'GeoIJ' 
				#nameKey: #menuGeoIJID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Example' 
				#nameKey: #menuExampleID ) ) #(5 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.ArrayedFunctionDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="editFunction1">editFunction1
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function1 value</body>

<body package="xCAD" selector="editFunction2">editFunction2
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function2 value</body>

<body package="xCAD" selector="editFunction3">editFunction3
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function3 value</body>

<body package="xCAD" selector="editFunction4">editFunction4
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function4 value</body>

<body package="xCAD" selector="editFunction5">editFunction5
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function5 value</body>

<body package="xCAD" selector="editFunction6">editFunction6
	| symbol |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	eqnText value: function6 value</body>

<body package="xCAD" selector="getBlock">getBlock
	^[:cadModel | '']</body>
</methods>

<methods>
<class-id>StCAD.ArrayedFunctionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="editFunction">editFunction
	^editFunction</body>

<body package="xCAD" selector="function1">function1
	^function1</body>

<body package="xCAD" selector="function2">function2
	^function2</body>

<body package="xCAD" selector="function3">function3
	^function3</body>

<body package="xCAD" selector="function4">function4
	^function4</body>

<body package="xCAD" selector="function5">function5
	^function5</body>

<body package="xCAD" selector="function6">function6
	^function6</body>

<body package="xCAD" selector="markerk">markerk
	^markerk</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	(menu atNameKey: #menuFunctionID)
		submenu: [self menuFunction].
	(menu atNameKey: #menuVariableID)
		submenu: [self menuVariable].
	(menu atNameKey: #menuGeoIJID)
		submenu: [self menuGeoIJ].
	(menu atNameKey: #menuExampleID)
		submenu: [self menuExample].
	^menu</body>

<body package="xCAD" selector="menuExampleExplainTime">menuExampleExplainTime
	| labelString |
	labelString := 'Explain Time Examples'.
	self openExplainFile: 'StCADArrayedFunctionDialogMenuExampleExplainTime.sdoc' label: labelString</body>

<body package="xCAD" selector="menuGeoIJ">menuGeoIJ
	| geoIJkeys sc mb textEditorWrapper textEditorController |
	geoIJkeys := self functionParser geoIJs keys asArray.
	sc := SequenceableCollectionSorter on: geoIJkeys using: [:key1 :key2 | key1 &lt;= key2].
	sc sort.
	mb := MenuBuilder new.
	textEditorWrapper := builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	geoIJkeys
		do: 
			[:key | 
			| block |
			block := [textEditorController deselect; replaceSelectionWith: key; select].
			mb add: key -&gt; block].
	^mb menu</body>
</methods>

<methods>
<class-id>StCAD.ArrayedFunctionDialog</class-id> <category>private</category>

<body package="xCAD" selector="hasInputValid">hasInputValid
	^editFunction value isNil or: [self eqnTextValue isEmpty or: [self parserResult notNil]]</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueInLineDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Title' 
			#min: #(#{Core.Point} 640 305 ) 
			#max: #(#{Core.Point} 640 305 ) 
			#bounds: #(#{Graphics.Rectangle} 384 384 1024 689 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.02 0 0.54417 0 0.98 0 0.840989 ) 
					#name: #eqnTextID 
					#model: #eqnText 
					#style: #system 
					#tabRequiresControl: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.25 0 0.929329 0.5 0.5 ) 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.929329 0.5 0.5 ) 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.75 0 0.929329 0.5 0.5 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.0388693 ) 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction1 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel1 
					#select: #function1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.159011 ) 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction2 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel2 
					#select: #function2 ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.487632 0.5 0.5 ) 
					#name: #userInputLabelID 
					#label: 'User Input Function in SI units' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.024735 0 0.96875 0 0.120141 ) 
					#name: #function1ID 
					#model: #function1 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.144876 0 0.96875 0 0.240283 ) 
					#name: #function2ID 
					#model: #function2 
					#isReadOnly: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 14 0.25 0 1.0 46 0.25 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'All' 
							#nameKey: #menuExplainAllID 
							#value: #menuExplainAll ) ) #(1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Function' 
				#nameKey: #menuFunctionID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Intrinsic' 
							#nameKey: #menuFunctionIntrinsicID 
							#value: #menuFunctionIntrinsic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Displacement' 
							#nameKey: #menuFunctionDisplacementID 
							#value: #menuFunctionDisplacement ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Velocity' 
							#nameKey: #menuFunctionVelocityID 
							#value: #menuFunctionVelocity ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#enabled: false 
							#nameKey: #menuFunctionForceTorqueID 
							#value: #menuFunctionForceTorque 
							#hidden: true ) ) #(4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Variable' 
				#nameKey: #menuVariableID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'GeoIJ' 
				#nameKey: #menuGeoIJID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Example' 
				#nameKey: #menuExampleID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#nameKey: #menuExampleExplainID 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Time' 
										#value: #menuExampleExplainTime ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'SpringDamper' 
										#value: #menuExampleExplainSpringDamper ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Aerodynamic' 
										#value: #menuExampleExplainAerodynamic ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'InverseSquare' 
										#value: #menuExampleExplainInverseSquare ) ) #(4 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Time' 
							#nameKey: #menuExampleTimeID 
							#value: #menuExampleTime ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'SpringDamper' 
							#nameKey: #menuExampleSpringDamperID 
							#value: #menuExampleSpringDamper ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Aerodynamic' 
							#nameKey: #menuExampleAerodynamicID 
							#value: #menuExampleAerodynamic ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'InverseSquare' 
							#nameKey: #menuExampleInverseSquareID 
							#value: #menuExampleInverseSquare ) ) #(5 ) nil ) ) ) #(5 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineDialog class</class-id> <category>accessing</category>

<body package="xCAD" selector="radioLabel1">radioLabel1
	^'tension'</body>

<body package="xCAD" selector="radioLabel2">radioLabel2
	^'twistIJ'</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueInLineDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	| block |
	super initialize.
	editFunction := nil asValue.
	block := 
			[:getSymbol | 
			| plugAdap |
			plugAdap := PluggableAdaptor on: cadItem.
			plugAdap
				getBlock: (self perform: getSymbol)
				putBlock: [:model :value | ]
				updateBlock: [:model :aspect :parameter | false].
			BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger].
	function1 := block value: #getBlock1.
	function2 := block value: #getBlock2.
	markerk := self bufferedAdaptorFor: #markerK</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'In Line Force Torque Functions'</body>

<body package="xCAD" selector="getBlock1">getBlock1
	^
	[:cadModel | 
	| tensionFunc |
	tensionFunc := cadModel value tensionFunc.
	self units: tensionFunc units.
	tensionFunc funcText]</body>

<body package="xCAD" selector="getBlock2">getBlock2
	^
	[:cadModel | 
	| twistFunc |
	twistFunc := cadModel value twistFunc.
	self units: twistFunc units.
	twistFunc funcText]</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	(menu atNameKey: #menuFunctionIntrinsicID)
		submenu: [self menuFunction: #intrinsicFunctions].
	(menu atNameKey: #menuFunctionDisplacementID)
		submenu: [self menuFunction: #displacementFunctions].
	(menu atNameKey: #menuFunctionVelocityID)
		submenu: [self menuFunction: #velocityFunctions].
	(menu atNameKey: #menuVariableID)
		submenu: [self menuVariable].
	(menu atNameKey: #menuGeoIJID)
		submenu: [self menuGeoIJ].
	(menu atNameKey: #menuExampleTimeID)
		submenu: [self menuExample: #menuExampleTime].
	(menu atNameKey: #menuExampleSpringDamperID)
		submenu: [self menuExample: #menuExampleSpringDamper].
	^menu</body>

<body package="xCAD" selector="menuExampleAerodynamic">menuExampleAerodynamic
	| textEditorWrapper textEditorController |
	textEditorWrapper := self builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	textEditorController deselect; replaceSelectionWith: 'CD*vrIJ(self)^2'; select</body>

<body package="xCAD" selector="menuExampleExplainAerodynamic">menuExampleExplainAerodynamic
	| labelString |
	labelString := 'Explain Aerodynamic Example'.
	self openExplainFile: 'StCADForceTorqueInLineDialogMenuExampleExplainAerodynamic.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleExplainInverseSquare">menuExampleExplainInverseSquare
	| labelString |
	labelString := 'Explain Inverse Square Law Example'.
	self openExplainFile: 'StCADForceTorqueInLineDialogMenuExampleExplainInverseSquare.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleExplainSpringDamper">menuExampleExplainSpringDamper
	| labelString |
	labelString := 'Explain SpringDamper Example'.
	self openExplainFile: 'StCADForceTorqueInLineDialogMenuExampleExplainSpringDamper.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleInverseSquare">menuExampleInverseSquare
	| textEditorWrapper textEditorController |
	textEditorWrapper := self builder componentAt: #eqnTextID.
	textEditorController := textEditorWrapper widget controller.
	textEditorController deselect; replaceSelectionWith: '3.0d/rIJ(self)^2'; select</body>

<body package="xCAD" selector="menuExampleSpringDamper">menuExampleSpringDamper
	| examples |
	examples := OrderedCollection new.
	examples add: #linear -&gt; 'F0 + K*(rIJ(self) - L0) + C*vrIJ(self)'.
	examples add: #hardening -&gt; 'K*(rIJ(self) - L0) + E*(rIJ(self) - L0)^3 + C*vrIJ(self)'.
	examples add: #softening -&gt; 'FMAX*arctan((K/FMAX)*(rIJ(self) - L0)) + C*vrIJ(self)'.
	examples add: #'van der Pol' -&gt; '1.0d*(rIJ(self) - L0) - EPSILON*(1.0d - (rIJ(self) - L0)^2)*vrIJ(self)'.
	examples add: #'linear twist' -&gt; 'T0 + KT*angleIJz(self) + CT*omeIJKi(self, I, 3)'.
	^examples</body>

<body package="xCAD" selector="menuExplainAll">menuExplainAll
	| labelString |
	labelString := 'Explain In-Line ForceTorque Dialog'.
	self openExplainFile: 'StCADForceTorqueInLineDialogMenuExplainAll.sdoc' label: labelString</body>

<body package="xCAD" selector="radioLabel1">radioLabel1
	^self class radioLabel1</body>

<body package="xCAD" selector="radioLabel2">radioLabel2
	^self class radioLabel2</body>

<body package="xCAD" selector="userFunction">userFunction
	| myUnit |
	myUnit := editFunction value last &lt; $2
				ifTrue: [units force]
				ifFalse: [units torque].
	^StCAD.StMath.BasicUserFunction
		with: self eqnTextValue
		myUnit: myUnit
		units: units</body>

<body package="xCAD" selector="userInputLabel">userInputLabel
	^'Enter force and torque functions in SI units.'</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueInLineDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| symbol block text |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	block := [:func :unitSymbol | ((text := func value) notNil and: [text isEmpty not])
				ifTrue: [StCAD.StMath.BasicUserFunction
						with: text
						myUnit: (units perform: unitSymbol)
						units: units]
				ifFalse: [nil]].
	cadItem value tensionFunc: (block value: function1 value: #force).
	cadItem value twistFunc: (block value: function2 value: #torque)</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueGeneralDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'All' 
							#nameKey: #menuExplainAllID 
							#value: #menuExplainAll ) ) #(1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Function' 
				#nameKey: #menuFunctionID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Intrinsic' 
							#nameKey: #menuFunctionIntrinsicID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Displacement' 
							#nameKey: #menuFunctionDisplacementID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Velocity' 
							#nameKey: #menuFunctionVelocityID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'ForceTorque' 
							#enabled: false 
							#nameKey: #menuFunctionForceTorqueID 
							#hidden: true ) ) #(4 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Variable' 
				#nameKey: #menuVariableID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'GeoIJ' 
				#nameKey: #menuGeoIJID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Example' 
				#nameKey: #menuExampleID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Explain' 
							#nameKey: #menuExampleExplainID 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'Time' 
										#value: #menuExampleExplainTime ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'SpringDamper' 
										#value: #menuExampleExplainSpringDamper ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Bushing' 
										#value: #menuExampleExplainBushing ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Beam' 
										#value: #menuExampleExplainBeam ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'Aerodynamic' 
										#value: #menuExampleExplainAerodynamic ) ) #(5 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Time' 
							#nameKey: #menuExampleTimeID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'SpringDamper' 
							#nameKey: #menuExampleSpringDamperID 
							#submenu: #(#{UI.Menu} #(
									#(#{UI.MenuItem} 
										#rawLabel: 'ForceZ' 
										#nameKey: #menuExampleSpringDamperForceZID ) 
									#(#{UI.MenuItem} 
										#rawLabel: 'TorqueZ' 
										#nameKey: #menuExampleSpringDamperTorqueZID ) ) #(2 ) nil ) ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Bushing' 
							#nameKey: #menuExampleBushingID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Beam' 
							#nameKey: #menuExampleBeamID ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Aerodynamic' 
							#nameKey: #menuExampleAerodynamicID ) ) #(6 ) nil ) ) ) #(5 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.ForceTorqueGeneralDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	| block |
	super initialize.
	editFunction := nil asValue.
	block := 
			[:getSymbol | 
			| plugAdap |
			plugAdap := PluggableAdaptor on: cadItem.
			plugAdap
				getBlock: (self perform: getSymbol)
				putBlock: [:model :value | ]
				updateBlock: [:model :aspect :parameter | false].
			BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger].
	function1 := block value: #getBlock1.
	function2 := block value: #getBlock2.
	function3 := block value: #getBlock3.
	function4 := block value: #getBlock4.
	function5 := block value: #getBlock5.
	function6 := block value: #getBlock6.
	markerk := self bufferedAdaptorFor: #markerK</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueGeneralDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Force Torque Functions'</body>

<body package="xCAD" selector="getBlock1">getBlock1
	^
	[:cadModel | 
	| aFIeKei |
	aFIeKei := cadModel value aFIeKe at: 1.
	self units: aFIeKei units.
	aFIeKei funcText]</body>

<body package="xCAD" selector="getBlock2">getBlock2
	^
	[:cadModel | 
	| aFIeKei |
	aFIeKei := cadModel value aFIeKe at: 2.
	self units: aFIeKei units.
	aFIeKei funcText]</body>

<body package="xCAD" selector="getBlock3">getBlock3
	^
	[:cadModel | 
	| aFIeKei |
	aFIeKei := cadModel value aFIeKe at: 3.
	self units: aFIeKei units.
	aFIeKei funcText]</body>

<body package="xCAD" selector="getBlock4">getBlock4
	^
	[:cadModel | 
	| aTIeKei |
	aTIeKei := cadModel value aTIeKe at: 1.
	self units: aTIeKei units.
	aTIeKei funcText]</body>

<body package="xCAD" selector="getBlock5">getBlock5
	^
	[:cadModel | 
	| aTIeKei |
	aTIeKei := cadModel value aTIeKe at: 2.
	self units: aTIeKei units.
	aTIeKei funcText]</body>

<body package="xCAD" selector="getBlock6">getBlock6
	^
	[:cadModel | 
	| aTIeKei |
	aTIeKei := cadModel value aTIeKe at: 3.
	self units: aTIeKei units.
	aTIeKei funcText]</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	(menu atNameKey: #menuFunctionIntrinsicID)
		submenu: [self menuFunction: #intrinsicFunctions].
	(menu atNameKey: #menuFunctionDisplacementID)
		submenu: [self menuFunction: #displacementFunctions].
	(menu atNameKey: #menuFunctionVelocityID)
		submenu: [self menuFunction: #velocityFunctions].
	(menu atNameKey: #menuVariableID)
		submenu: [self menuVariable].
	(menu atNameKey: #menuGeoIJID)
		submenu: [self menuGeoIJ].
	(menu atNameKey: #menuExampleTimeID)
		submenu: [self menuExample: #menuExampleTime].
	(menu atNameKey: #menuExampleSpringDamperForceZID)
		submenu: [self menuExample: #menuExampleSpringDamperForceZ].
	(menu atNameKey: #menuExampleSpringDamperTorqueZID)
		submenu: [self menuExample: #menuExampleSpringDamperTorqueZ].
	(menu atNameKey: #menuExampleBushingID)
		submenu: [self menuExample: #menuExampleBushing].
	(menu atNameKey: #menuExampleBeamID)
		submenu: [self menuExample: #menuExampleBeam].
	(menu atNameKey: #menuExampleAerodynamicID)
		submenu: [self menuExample: #menuExampleAerodynamic].
	^menu</body>

<body package="xCAD" selector="menuExampleAerodynamic">menuExampleAerodynamic
	| examples |
	examples := OrderedCollection new.
	examples add: #Fx -&gt; 'CD*vIJKi(self, I, 1)*vIJ(self)'.
	examples add: #Fy -&gt; 'CD*vIJKi(self, I, 2)*vIJ(self)'.
	examples add: #Fz -&gt; 'CD*vIJKi(self, I, 3)*vIJ(self)'.
	^examples</body>

<body package="xCAD" selector="menuExampleBeam">menuExampleBeam
	| examples |
	examples := OrderedCollection new.
	examples add: #Fx -&gt; '(12*E*IYY/L^3)*rIJKi(self, I, 1) + (-6*E*IYY/L^2)*dAngleIJy(self)'.
	examples add: #Fy -&gt; '(12*E*IXX/L^3)*rIJKi(self, I, 2) + (6*E*IXX/L^2)*dAngleIJx(self)'.
	examples add: #Fz -&gt; '(E*A/L)*(rIJKi(self, I, 3) - L)'.
	examples add: #Tx -&gt; '(6*E*IXX/L^2)*rIJKi(self, I, 2) + (4*E*IXX/L)*dAngleIJx(self)'.
	examples add: #Ty -&gt; '(-6*E*IYY/L^2)*rIJKi(self, I, 1) + (4*E*IYY/L)*dAngleIJy(self)'.
	examples add: #Tz -&gt; '(G*JZZ/L)*angleIJz(self)'.
	^examples</body>

<body package="xCAD" selector="menuExampleBushing">menuExampleBushing
	| examples |
	examples := OrderedCollection new.
	examples add: #Fx -&gt; 'FX0 + KX*rIJKi(self, I, 1) + CX*vIJKi(self, I, 1)'.
	examples add: #Fy -&gt; 'FY0 + KY*rIJKi(self, I, 2) + CY*vIJKi(self, I, 2)'.
	examples add: #Fz -&gt; 'FZ0 + KZ*rIJKi(self, I, 3) + CZ*vIJKi(self, I, 3)'.
	examples add: #Tx -&gt; 'TX0 + KTX*dAngleIJx(self) + CTX*omeIJKi(self, I, 1)'.
	examples add: #Ty -&gt; 'TY0 + KTY*dAngleIJy(self) + CTY*omeIJKi(self, I, 2)'.
	examples add: #Tz -&gt; 'TZ0 + KTZ*angleIJz(self) + CTZ*omeIJKi(self, I, 3)'.
	^examples</body>

<body package="xCAD" selector="menuExampleExplainAerodynamic">menuExampleExplainAerodynamic
	| labelString |
	labelString := 'Explain Aerodynamic Example'.
	self openExplainFile: 'StCADForceTorqueGeneralDialogMenuExampleExplainAerodynamic.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleExplainBeam">menuExampleExplainBeam
	| labelString |
	labelString := 'Explain Beam Example'.
	self openExplainFile: 'StCADForceTorqueGeneralDialogMenuExampleExplainBeam.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleExplainBushing">menuExampleExplainBushing
	| labelString |
	labelString := 'Explain Bushing Example'.
	self openExplainFile: 'StCADForceTorqueGeneralDialogMenuExampleExplainBushing.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleExplainSpringDamper">menuExampleExplainSpringDamper
	| labelString |
	labelString := 'Explain SpringDamper Example'.
	self openExplainFile: 'StCADForceTorqueGeneralDialogMenuExampleExplainSpringDamper.sdoc' label: labelString</body>

<body package="xCAD" selector="menuExampleSpringDamperForceZ">menuExampleSpringDamperForceZ
	| examples |
	examples := OrderedCollection new.
	examples add: #linear -&gt; 'F0 + K*(rIJKi(self, I, 3) - L0) + C*vIJKi(self, I, 3)'.
	examples add: #hardening -&gt; 'K*(rIJKi(self, I, 3) - L0) + EPSILON*(rIJKi(self, I, 3) - L0)^3 + C*vIJKi(self, I, 3)'.
	examples add: #softening -&gt; 'FMAX*arctan((K/FMAX)*(rIJKi(self, I, 3) - L0)) + C*vIJKi(self, I, 3)'.
	examples add: #'van der Pol' -&gt; '(rIJKi(self, I, 3) - L0) - EPSILON*(1.0d - (rIJKi(self, I, 3) - L0)^2)*vIJKi(self, I, 3)'.
	^examples</body>

<body package="xCAD" selector="menuExampleSpringDamperTorqueZ">menuExampleSpringDamperTorqueZ
	| examples |
	examples := OrderedCollection new.
	examples add: #linear -&gt; 'T0 + KT*(angleIJz(self) - A0) + CT*omeIJKi(self, I, 3)'.
	examples add: #hardening -&gt; 'KT*(angleIJz(self) - A0) + EPSILON*(angleIJz(self) - A0)^3 + CT*omeIJKi(self, I, 3)'.
	examples add: #softening -&gt; 'TMAX*arctan((KT/TMAX)*(angleIJz(self) - A0)) + CT*omeIJKi(self, I, 3)'.
	examples add: #'van der Pol' -&gt; '(angleIJz(self) - A0) - EPSILON*(1.0d - (angleIJz(self) - A0)^2)*omeIJKi(self, I, 3)'.
	^examples</body>

<body package="xCAD" selector="menuExplainAll">menuExplainAll
	| labelString |
	labelString := 'Explain General ForceTorque Dialog'.
	self openExplainFile: 'StCADForceTorqueGeneralDialogMenuExplainAll.sdoc' label: labelString</body>

<body package="xCAD" selector="radioLabel1">radioLabel1
	^'Fx on I'</body>

<body package="xCAD" selector="radioLabel2">radioLabel2
	^'Fy on I'</body>

<body package="xCAD" selector="radioLabel3">radioLabel3
	^'Fz on I'</body>

<body package="xCAD" selector="radioLabel4">radioLabel4
	^'Tx on I'</body>

<body package="xCAD" selector="radioLabel5">radioLabel5
	^'Ty on I'</body>

<body package="xCAD" selector="radioLabel6">radioLabel6
	^'Tz on I'</body>

<body package="xCAD" selector="userFunction">userFunction
	| myUnit |
	myUnit := editFunction value last &lt; $4
				ifTrue: [units force]
				ifFalse: [units torque].
	^StCAD.StMath.BasicUserFunction
		with: self eqnTextValue
		myUnit: myUnit
		units: units</body>

<body package="xCAD" selector="userInputLabel">userInputLabel
	^'Enter force or torque components in SI units'</body>
</methods>

<methods>
<class-id>StCAD.ForceTorqueGeneralDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| symbol block text |
	(symbol := editFunction value) notNil ifTrue: [(self perform: symbol)
			value: self eqnTextValue].
	block := [:func :unitSymbol | ((text := func value) notNil and: [text isEmpty not])
				ifTrue: [StCAD.StMath.BasicUserFunction
						with: text
						myUnit: (units perform: unitSymbol)
						units: units]
				ifFalse: [nil]].
	cadItem value aFIeKe: (StCAD.StMath.StMFullColumn
			with: (block value: function1 value: #force)
			with: (block value: function2 value: #force)
			with: (block value: function3 value: #force)).
	cadItem value aTIeKe: (StCAD.StMath.StMFullColumn
			with: (block value: function4 value: #torque)
			with: (block value: function5 value: #torque)
			with: (block value: function6 value: #torque)).
	cadItem value markerK: markerk value</body>
</methods>


<methods>
<class-id>StCAD.GeneralMotionDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Title' 
			#min: #(#{Core.Point} 640 480 ) 
			#max: #(#{Core.Point} 640 480 ) 
			#bounds: #(#{Graphics.Rectangle} 384 288 1024 768 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.TextEditorSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.0203125 0 0.593886 0 0.979687 0 0.89083 ) 
					#name: #eqnTextID 
					#model: #eqnText 
					#style: #system 
					#tabRequiresControl: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.25 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton1 
					#model: #accept 
					#label: 'OK' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton2 
					#model: #reset 
					#label: 'Reset' 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.75 0 0.949782 0.5 0.5 ) 
					#name: #ActionButton3 
					#model: #cancel 
					#label: 'Cancel' 
					#defaultable: true ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.0240175 ) 
					#name: #RadioButton1 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction1 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel1 
					#select: #function1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.0764192 ) 
					#name: #RadioButton2 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction2 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel2 
					#select: #function2 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.128821 ) 
					#name: #RadioButton3 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction3 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel3 
					#select: #function3 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.181223 ) 
					#name: #RadioButton4 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction4 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel4 
					#select: #function4 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.233624 ) 
					#name: #RadioButton5 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction5 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel5 
					#select: #function5 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Graphics.LayoutOrigin} 0 0.040625 0 0.286026 ) 
					#name: #RadioButton6 
					#model: #editFunction 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#focusInSelector: #editFunction6 
						#requestFocusInSelector: #hasInputValid ) 
					#label: #radioLabel6 
					#select: #function6 ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{UI.AlignmentOrigin} 0 0.5 0 0.556768 0.5 0.5 ) 
					#name: #userInputLabelID 
					#label: 'User Input Function' ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.0174672 0 0.967187 0 0.069869 ) 
					#name: #function1ID 
					#model: #function1 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.069869 0 0.967187 0 0.122271 ) 
					#name: #function2ID 
					#model: #function2 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.122271 0 0.967187 0 0.174672 ) 
					#name: #function3ID 
					#model: #function3 
					#isReadOnly: true ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 3 0.416666 0 1.0 35 0.416666 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.174779 0 0.75 0 0.227876 ) 
					#name: #function4ID 
					#model: #function4 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.227876 0 0.75 0 0.278761 ) 
					#name: #function5ID 
					#model: #function5 
					#isReadOnly: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0.15625 0 0.278761 0 0.75 0 0.331858 ) 
					#name: #function6ID 
					#model: #function6 
					#isReadOnly: true ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 507 81 ) 
					#name: #RadioButton7 
					#model: #rot1 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'x' 
					#select: 1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 546 81 ) 
					#name: #RadioButton8 
					#model: #rot1 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'y' 
					#select: 2 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 587 81 ) 
					#name: #RadioButton9 
					#model: #rot1 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'z' 
					#select: 3 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 507 104 ) 
					#name: #RadioButton10 
					#model: #rot2 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'x' 
					#select: 1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 546 104 ) 
					#name: #RadioButton11 
					#model: #rot2 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'y' 
					#select: 2 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 587 104 ) 
					#name: #RadioButton12 
					#model: #rot2 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'z' 
					#select: 3 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 507 128 ) 
					#name: #RadioButton13 
					#model: #rot3 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'x' 
					#select: 1 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 587 128 ) 
					#name: #RadioButton15 
					#model: #rot3 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'z' 
					#select: 3 ) 
				#(#{UI.RadioButtonSpec} 
					#layout: #(#{Core.Point} 546 128 ) 
					#name: #RadioButton14 
					#model: #rot3 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestValueChangeSelector: #validateRotOrder: ) 
					#label: 'y' 
					#select: 2 ) ) ) )</body>
</methods>

<methods>
<class-id>StCAD.GeneralMotionDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainID 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'All' 
							#nameKey: #menuExplainAllID 
							#value: #menuExplainAll ) ) #(1 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Function' 
				#nameKey: #menuFunctionID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Variable' 
				#nameKey: #menuVariableID ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Example' 
				#nameKey: #menuExampleID ) ) #(4 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.GeneralMotionDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	| block |
	super initialize.
	editFunction := nil asValue.
	block := 
			[:getSymbol | 
			| plugAdap |
			plugAdap := PluggableAdaptor on: cadItem.
			plugAdap 
				getBlock: (self perform: getSymbol)
				putBlock: [:model :value | ]
				updateBlock: [:model :aspect :parameter | false].
			BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger].
	function1 := block value: #getBlock1.
	function2 := block value: #getBlock2.
	function3 := block value: #getBlock3.
	function4 := block value: #getBlock4.
	function5 := block value: #getBlock5.
	function6 := block value: #getBlock6.
	rot1 := block value: #getRot1.
	rot2 := block value: #getRot2.
	rot3 := block value: #getRot3</body>
</methods>

<methods>
<class-id>StCAD.GeneralMotionDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Full Motion Functions'</body>

<body package="xCAD" selector="getBlock1">getBlock1
	^
	[:cadModel | 
	| rIJIi |
	rIJIi := cadModel value rIJI at: 1.
	self units: rIJIi units.
	rIJIi funcText]</body>

<body package="xCAD" selector="getBlock2">getBlock2
	^
	[:cadModel | 
	| rIJIi |
	rIJIi := cadModel value rIJI at: 2.
	self units: rIJIi units.
	rIJIi funcText]</body>

<body package="xCAD" selector="getBlock3">getBlock3
	^
	[:cadModel | 
	| rIJIi |
	rIJIi := cadModel value rIJI at: 3.
	self units: rIJIi units.
	rIJIi funcText]</body>

<body package="xCAD" selector="getBlock4">getBlock4
	^
	[:cadModel | 
	| angleIJJi |
	angleIJJi := cadModel value angleIJJ at: 1.
	self units: angleIJJi units.
	angleIJJi funcText]</body>

<body package="xCAD" selector="getBlock5">getBlock5
	^
	[:cadModel | 
	| angleIJJi |
	angleIJJi := cadModel value angleIJJ at: 2.
	self units: angleIJJi units.
	angleIJJi funcText]</body>

<body package="xCAD" selector="getBlock6">getBlock6
	^
	[:cadModel | 
	| angleIJJi |
	angleIJJi := cadModel value angleIJJ at: 3.
	self units: angleIJJi units.
	angleIJJi funcText]</body>

<body package="xCAD" selector="getRot1">getRot1
	^[:cadModel | cadModel value rotOrder at: 1]</body>

<body package="xCAD" selector="getRot2">getRot2
	^[:cadModel | cadModel value rotOrder at: 2]</body>

<body package="xCAD" selector="getRot3">getRot3
	^[:cadModel | cadModel value rotOrder at: 3]</body>

<body package="xCAD" selector="menuBar">menuBar
	| menu |
	menu := self class menuBar.
	(menu atNameKey: #menuFunctionID) submenu: [self menuFunction].
	(menu atNameKey: #menuVariableID) submenu: [self menuVariable].
	(menu atNameKey: #menuExampleID) submenu: [self menuExample].
	^menu</body>

<body package="xCAD" selector="menuExplainAll">menuExplainAll
	| labelString |
	labelString := 'Explain General Motion Dialog'.
	self openExplainFile: 'StCADGeneralMotionDialogMenuExplainAll.sdoc'
		label: labelString</body>

<body package="xCAD" selector="radioLabel1">radioLabel1
	^'rIJI1'</body>

<body package="xCAD" selector="radioLabel2">radioLabel2
	^'rIJI2'</body>

<body package="xCAD" selector="radioLabel3">radioLabel3
	^'rIJI3'</body>

<body package="xCAD" selector="radioLabel4">radioLabel4
	^'rotIJJ1'</body>

<body package="xCAD" selector="radioLabel5">radioLabel5
	^'rotIJJ2'</body>

<body package="xCAD" selector="radioLabel6">radioLabel6
	^'rotIJJ3'</body>

<body package="xCAD" selector="rot1">rot1
	^rot1</body>

<body package="xCAD" selector="rot2">rot2
	^rot2</body>

<body package="xCAD" selector="rot3">rot3
	^rot3</body>

<body package="xCAD" selector="userFunction">userFunction
	| myUnit |
	myUnit := editFunction value last &lt; $4 
				ifTrue: [units length]
				ifFalse: [units angle].
	^StCAD.StMath.BasicUserFunction 
		with: self eqnTextValue
		myUnit: myUnit
		units: units</body>

<body package="xCAD" selector="userInputLabel">userInputLabel
	^'Enter displacement in meters and angles in raidans.'</body>
</methods>

<methods>
<class-id>StCAD.GeneralMotionDialog</class-id> <category>private</category>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| symbol block text |
	(symbol := editFunction value) notNil 
		ifTrue: [(self perform: symbol) value: self eqnTextValue].
	block := 
			[:func :unitSymbol | 
			((text := func value) notNil and: [text isEmpty not]) 
				ifTrue: 
					[StCAD.StMath.BasicUserFunction 
						with: text
						myUnit: (units perform: unitSymbol)
						units: units]
				ifFalse: [nil]].
	cadItem value rIJI: (StCAD.StMath.StMFullColumn 
				with: (block value: function1 value: #length)
				with: (block value: function2 value: #length)
				with: (block value: function3 value: #length)).
	cadItem value angleIJJ: (StCAD.StMath.StMFullColumn 
				with: (block value: function4 value: #angle)
				with: (block value: function5 value: #angle)
				with: (block value: function6 value: #angle)).
	cadItem value rotOrder: (Array 
				with: rot1 value
				with: rot2 value
				with: rot3 value)</body>
</methods>

<methods>
<class-id>StCAD.GeneralMotionDialog</class-id> <category>validation</category>

<body package="xCAD" selector="validateRotOrder:">validateRotOrder: aController 
	"Prevent rot1 and rot2 to be about the same axis. Same with rot2 and rot3."

	| block rot1value rot2value rot3value |
	block := 
			[:rot | 
			aController model == rot 
				ifTrue: 
					["Get the would be new value."

					aController view getReferenceValue]
				ifFalse: [rot value]].
	rot1value := block value: rot1.
	rot2value := block value: rot2.
	rot3value := block value: rot3.
	^(rot1value = rot2value or: [rot2value = rot3value]) not</body>
</methods>


<methods>
<class-id>StCAD.CADInPlaneJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADOffsetDialog openOn: geoObject</body>
</methods>


<methods>
<class-id>StCAD.CADPlanarJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOPlanarJoint</body>
</methods>


<methods>
<class-id>StCAD.CADPlanarJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'pln'</body>
</methods>


<methods>
<class-id>StCAD.CADLineInPlaneJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOLineInPlaneJoint</body>
</methods>


<methods>
<class-id>StCAD.CADLineInPlaneJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'lip'</body>
</methods>


<methods>
<class-id>StCAD.CADPointInPlaneJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOPointInPlaneJoint</body>
</methods>


<methods>
<class-id>StCAD.CADPointInPlaneJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'pip'</body>
</methods>


<methods>
<class-id>StCAD.CADConnectionHandle</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	snapToGrid := false.
	description := 'connection'.
	findTargetAction := self class gfMessageClass receiver: self selector: #graphicObjectIn:at:.
	targetPositionAction := self class gfMessageClass receiver: self selector: #connectionPositionOf:.
	connectAction := self class gfMessageClass receiver: CADDependentLineGO selector: #startLocation:stopLocation:.
	locatorGenerationAction := self class gfMessageClass receiver: self selector: #locatorFor:at:</body>
</methods>

<methods>
<class-id>StCAD.CADConnectionHandle</class-id> <category>trackmouse</category>

<body package="xCAD" selector="connectTo:in:">connectTo: target in: anInterface 
	| aConnectionGO targetLocator |
	targetLocator := locatorGenerationAction evaluateWith: target key with: target value.
	aConnectionGO := connectAction evaluateWith: locator with: targetLocator.
	^aConnectionGO</body>

<body package="xCAD" selector="trackMouse:">trackMouse: anInterface 
	| target |
	target := self findTarget: anInterface.
	target isNil ifTrue: [^anInterface showHandles].
	cadConnection := self connectTo: target in: anInterface.
	cadConnection isNil ifTrue: [^anInterface showHandles].
	connectedAction isNil ifFalse: [connectedAction evaluateIfNoTarget: self owner withArguments: (Array with: cadConnection with: target key)]</body>
</methods>

<methods>
<class-id>StCAD.CADConnectionHandle</class-id> <category>accessing</category>

<body package="xCAD" selector="cadConnection">cadConnection
	^cadConnection</body>
</methods>


<methods>
<class-id>StCAD.CADSphSphJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOSphSphJoint</body>
</methods>

<methods>
<class-id>StCAD.CADSphSphJointGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #promptForFunction ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADSphSphJointGO</class-id> <category>accessing</category>

<body package="xCAD" selector="promptForFunction">promptForFunction
	| geoObject |
	geoObject := self metaObject.
	CADSphSphDialog openOn: geoObject</body>
</methods>

<methods>
<class-id>StCAD.CADSphSphJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'sph2'</body>
</methods>


<methods>
<class-id>StCAD.CADSphericalJointGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="geoClass">geoClass
	^GEOSphericalJoint</body>
</methods>


<methods>
<class-id>StCAD.CADSphericalJointGO</class-id> <category>handles</category>

<body package="xCAD" selector="handleLabel">handleLabel
	^self handleLabel: 'sph'</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerBryantAnglesDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="dialogTitle">dialogTitle
	^'Position Marker in its GuideFrame                           freeCAD'</body>
</methods>


<methods>
<class-id>StCAD.CADParallelGearDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Parallel Gear Joint Dialog' 
			#min: #(#{Core.Point} 422 182 ) 
			#max: #(#{Core.Point} 422 182 ) 
			#bounds: #(#{Graphics.Rectangle} 512 384 934 566 ) 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 63 27 ) 
					#label: 'Gear ratio of I to J' 
					#style: #default ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 70 79 141 104 ) 
					#model: #accept 
					#label: 'OK' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 178 79 249 104 ) 
					#model: #reset 
					#label: 'Reset' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.ActionButtonSpec} 
					#layout: #(#{Graphics.Rectangle} 287 79 358 104 ) 
					#model: #cancel 
					#label: 'Cancel' 
					#style: #default 
					#defaultable: true ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 184 24 365 55 ) 
					#model: #ratio 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #windowSpec 
					#clientKey: #adButton ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADParallelGearDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	aParallelGearJoint := nil asValue.
	ratio := self bufferedAdaptorFor: #ratio</body>
</methods>

<methods>
<class-id>StCAD.CADParallelGearDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="ratio">ratio
	^ratio</body>

<body package="xCAD" selector="subject">subject
	^aParallelGearJoint</body>
</methods>


<methods>
<class-id>StCAD.CADGraphicObject class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	^nil</body>
</methods>


<methods>
<class-id>StCAD.CADGraphicObject</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	graphicObjects := OrderedCollection new.
	showVisibleArea := false.
	visibleAreaLineColor := self class defaultLineColor</body>

<body package="xCAD" selector="release">release
	| interface |
	graphicObjects notNil ifTrue: [self graphicObjectsDo: [:each | each release]].
	interface := self interface.
	interface unbindGEO: self metaObject fromCAD: self.
	container isGFDrawing
		ifTrue: [interface quietlyRemoveGO: self]
		ifFalse: [container remove: self].
	interface removeAllActionsWithReceiver: self.
	container removeAllActionsWithReceiver: self.
	super release</body>
</methods>

<methods>
<class-id>StCAD.CADGraphicObject</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="aTreeViewPopupMenu">aTreeViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addItemLabel: 'Rename'
		value: [interface treeView controller inplaceEdit].
	answerMenu addLine.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	drawingMenu addItemLabel: 'Cu&amp;t' value: [interface cut].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="defaultPositionHandle">defaultPositionHandle
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose 
						timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF.
			self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle1">defaultPositionHandle1
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose 
						timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="defaultPositionHandle3">defaultPositionHandle3
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: #center.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose 
						timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="dimension">dimension
	^self subclassResponsibility</body>

<body package="xCAD" selector="geoObject1:">geoObject1: geoObject 
	"Trigger #release to remove old cadGO from geoObject."

	| holder continue holderGO |
	geoObject triggerEvent: #release.
	self visibleArea: (Rectangle origin: 0 @ 0 corner: 0 @ 0).
	geoObject interface bindGEO: geoObject toCAD: self.
	holder := geoObject container.
	continue := true.
	[continue]
		whileTrue: [holder isInterface
				ifTrue: 
					[holder quietlyAddGO: self.
					continue := false]
				ifFalse: 
					[holderGO := holder cadObject.
					holderGO == nil
						ifTrue: [holder := holder container]
						ifFalse: 
							[holderGO add: self.
							self when: #resetVisibleArea do: [self container visibleAreaMergeWith: self displayBox].
							continue := false]]].	"	self disableInteraction"
	self hideVisibleAreaIndicator</body>

<body package="xCAD" selector="geoObject2:">geoObject2: geoObject 
	"Trigger #release to remove old cadGO from geoObject."

	| holder continue holderGO |
	geoObject triggerEvent: #release.
	self visibleArea: (Rectangle origin: 0 @ 0 corner: 0 @ 0).
	geoObject interface bindGEO: geoObject toCAD: self.
	holder := geoObject container.
	continue := true.
	[continue]
		whileTrue: [holder isInterface
				ifTrue: 
					[holder quietlyAddGO: self.
					continue := false]
				ifFalse: 
					[holderGO := holder cadObject.
					holderGO == nil
						ifTrue: [holder := holder container]
						ifFalse: 
							[holderGO add: self.
							self when: #resetVisibleArea do: [self container visibleAreaMergeWith: self displayBox].
							continue := false]]].	"	self disableInteraction"
	self hideVisibleAreaIndicator</body>

<body package="xCAD" selector="geoObject:">geoObject: geoObject 
	"Trigger #release to remove old cadGO from geoObject."

	| rDfD holder continue holderGO |
	geoObject triggerEvent: #release.
	rDfD := geoObject rDfD.
	self visibleArea: (Rectangle origin: rDfD corner: rDfD copy).
	geoObject interface bindGEO: geoObject toCAD: self.
	holder := geoObject container.
	continue := true.
	[continue] whileTrue: 
			[holder isInterface 
				ifTrue: 
					[holder quietlyAddGO: self.
					continue := false]
				ifFalse: 
					[holderGO := holder cadObject.
					holderGO == nil 
						ifTrue: [holder := holder container]
						ifFalse: 
							[holderGO add: self.
							self when: #resetVisibleArea
								do: [self container visibleAreaMergeWith: self displayBox].
							continue := false]]].	"	self disableInteraction"
	self hideVisibleAreaIndicator</body>

<body package="xCAD" selector="isSolidModel">isSolidModel
	^false</body>

<body package="xCAD" selector="metrePerPixel">metrePerPixel
	^self interface metrePerPixel</body>

<body package="xCAD" selector="positionHandleAt:">positionHandleAt: symbol 
	"Translate movingFrame relative to its refFrame in the xy plane of the inPlaneFrame."

	| posHandle |
	posHandle := CADSelectionTrackHandle on: self at: symbol.
	posHandle hotSpot: [:handle | handle origin].
	posHandle setSense: nil
		change: 
			[:cadGO :frozenCadGO :rDoriginD :rDfirstD :rDoldD :rDnewD :selection | 
			| interface geo movingFrame inPlaneFrame riPoldiP riPnewiP roldnewF |
			interface := selection interface.
			geo := selection metaObject.
			movingFrame := geo movingFrame.
			inPlaneFrame := geo inPlaneFrame.
			riPoldiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDoldD).
			riPnewiP := inPlaneFrame 
						xyPlaneIntersectLine: (interface projectorAt: rDnewD).
			roldnewF := movingFrame aAOF transpose 
						timesFullColumn: (inPlaneFrame aAOf timesFullColumn: riPnewiP - riPoldiP).
			movingFrame translateSelfBy: roldnewF.
			self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	posHandle mementoType: #positionMemento.
	posHandle description: 'move start position'.
	^posHandle</body>

<body package="xCAD" selector="standardMenu">standardMenu
	^self class standardMenu</body>
</methods>

<methods>
<class-id>StCAD.CADGraphicObject</class-id> <category>calc</category>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	(self displayBox containsPoint: rDpD)
		ifTrue: [graphicObjects do: [:aGO | aGO graphicsIntersecting: rDpD collectIn: set]]</body>

<body package="xCAD" selector="quietlyResetVisibleArea">quietlyResetVisibleArea
	| newVisibleArea |
	self firstGO notNil
		ifTrue: 
			[newVisibleArea := self injectFigures: self firstGO displayBox deepCopy into: [:rect :each | rect mergeWith: each displayBox].
			self visibleArea: newVisibleArea]</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	graphicObjects do: [:cadGO | cadGO quietlyUpdateProjection: projectionFrame].
	self quietlyResetVisibleArea</body>

<body package="xCAD" selector="resetVisibleArea">resetVisibleArea
	| block aGO aRect |
	block := self firstGO ifNil: 
					[aGO := container graphicObjects detect: [:aaGO | aaGO ~= self]
								ifNone: [container].
					aRect := aGO displayBox center extent: 0 @ 0.
					[self visibleArea: aRect]]
				ifNotNil: 
					[
					[self visibleArea: (self injectFigures: self firstGO displayBox deepCopy
								into: [:rect :each | rect mergeWith: each displayBox])]].
	self damageDuring: block.
	self triggerEvent: #resetVisibleArea</body>

<body package="xCAD" selector="resetVisibleArea1">resetVisibleArea1
	self firstGO == nil ifTrue: [^self].
	self damageDuring: [self visibleArea: (self injectFigures: self firstGO displayBox deepCopy into: [:rect :each | rect mergeWith: each displayBox])].
	self triggerEvent: #resetVisibleArea</body>

<body package="xCAD" selector="updateFromGEO">updateFromGEO
	self damageDuring: [self updateProjection: self interface projectionFrame]</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	graphicObjects do: [:cadGO | cadGO updateProjection: projectionFrame].
	self resetVisibleArea</body>

<body package="xCAD" selector="visibleAreaMergeWith:">visibleAreaMergeWith: rect 
	(visibleArea contains: rect) not
		ifTrue: 
			[self damageDuring: [self visibleArea: (visibleArea extent isZero
						ifTrue: [rect copy]
						ifFalse: [visibleArea mergeWith: rect])].
			self triggerEvent: #resetVisibleArea]</body>
</methods>

<methods>
<class-id>StCAD.CADGraphicObject</class-id> <category>copying</category>

<body package="xCAD" selector="frozenCopy">frozenCopy
	"Used in handle tracking."

	^self copy</body>
</methods>

<methods>
<class-id>StCAD.CADGraphicObject</class-id> <category>display</category>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	graphicObjects do: [:each | each projectOn: projectionFrame animateWith: aPen]</body>
</methods>


<methods>
<class-id>StCAD.CADLightingGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Edit' 
				#value: #popupMenuEdit ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADLightingGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="aTreeViewPopupMenu">aTreeViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="popupMenuEdit">popupMenuEdit
	| aLighting dialogResponse |
	aLighting := self metaObject.
	dialogResponse := aLighting aDialog.
	dialogResponse ifTrue: [self interface cadApp cadView invalidate]</body>
</methods>

<methods>
<class-id>StCAD.CADLightingGO</class-id> <category>calc</category>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	| geoLighting |
	geoLighting := self metaObject.
	self visibleArea: (geoLighting rDfD extent: 0 @ 0)</body>
</methods>


<methods>
<class-id>StCAD.CADFaceGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Position' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Direction' 
							#value: #positionDialog ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Angle' 
							#value: #posAngDialog ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Velocity' 
				#value: #velocityDialog ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Color' 
				#value: #aColorDialog ) ) #(3 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADFaceGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aCADPartGO">aCADPartGO
	^container aCADPartGO</body>

<body package="xCAD" selector="aColor">aColor
	^container aColor</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	^Array with: self tiltPartHandle with: self rotatePartHandle</body>

<body package="xCAD" selector="defaultPositionHandle">defaultPositionHandle
	| posHandle |
	posHandle := super defaultPositionHandle.
	posHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	^posHandle</body>

<body package="xCAD" selector="dimension">dimension
	^2</body>

<body package="xCAD" selector="geoObject:">geoObject: geoFace 
	| cadPolyline interface |
	super geoObject: geoFace.
	interface := geoFace interface.
	cadPolyline := interface createGOfor: geoFace polyline.
	cadPolyline color: self aColor.
	self when: #select
		do: 
			["There is a bug is in moveToLast. Do moveToFirst to 
			make moveToLast reliable."

			container moveToFirst.
			container moveToLast.
			self moveToFirst.
			self moveToLast.
			cadPolyline color: Color magenta.
			self solidModel ifNotNil: [:aSolidModel | aSolidModel removeDisplayList].
			cadPolyline damaged].
	self when: #deselect
		do: 
			["Transcript cr; show: 'face deselect.'."

			cadPolyline color: self aColor.
			self solidModel ifNotNil: [:aSolidModel | aSolidModel removeDisplayList].
			cadPolyline damaged].
	self hideVisibleAreaIndicator.
	self enableDefaultInteraction</body>

<body package="xCAD" selector="polyline">polyline
	^graphicObjects at: 1</body>

<body package="xCAD" selector="positionMemento">positionMemento
	"	Transcript cr; show: 'CADFaceGO&gt;positionMemento.'."
	| geoFace partRefFrame aMemento |
	geoFace := self metaObject.
	partRefFrame := geoFace part refFrame.
	aMemento := GFMemento originator: self.
	aMemento
		addActionReceiver: partRefFrame
		selector: #rFfF:aAFf:
		arguments: (Array with: partRefFrame rFfF copy with: partRefFrame aAFf copy).
	aMemento addActionReceiver: container selector: #updateFromGEO.
	^aMemento</body>

<body package="xCAD" selector="rDoriginPx">rDoriginPx
	^self metaObject polyline refFrame rDoriginPx</body>

<body package="xCAD" selector="rDvertex1Px">rDvertex1Px
	| geoPolyline rOvertex1O |
	geoPolyline := self metaObject polyline.
	rOvertex1O := geoPolyline refFrame rOpOfromrfpf: (geoPolyline rfpointsf at: 1).
	^self interface projectionFrame rDpPxfromrOpO: rOvertex1O</body>

<body package="xCAD" selector="rotatePartHandle">rotatePartHandle
	"
	Show rotate handle at 100@0 from part center. 
	Draw line from center to right as reference. 
	Track mouse, use angle from center to cursor and reference for rotation. 
	The F frame is the frame supporting the part refFrame. 
	It is either an assembly refFrame or the world frame. 
	"

	| aPartFrame projectionFrame aAOP rotateHandle lines block compositeGO |
	aPartFrame := self metaObject part refFrame.
	projectionFrame := aPartFrame interface projectionFrame.
	aAOP := projectionFrame aAOf.
	rotateHandle := CADTrackHandle on: aPartFrame at: #rDbodycenterPx.
	rotateHandle hotSpot: [:handle | handle origin + (100 @ 0)].
	rotateHandle setSense: nil
		change: 
			[:partFrame :frozenPartFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector zP aAFP axiszPF thetaF newFrame rfcenterf rFcenterF |
			radialVector := 100 @ 0 + rDnewPx - rDfirstPx.
			radialVector isZero 
				ifFalse: 
					[zP := StMFullColumn 
								with: 0.0d
								with: 0.0d
								with: 1.0d.
					aAFP := frozenPartFrame aAOF transpose timesFullMatrix: aAOP.
					axiszPF := aAFP timesFullColumn: zP.
					thetaF := radialVector theta asDouble.
					newFrame := frozenPartFrame copy.
					rfcenterf := frozenPartFrame body center.
					rFcenterF := frozenPartFrame rFpFfromrfpf: rfcenterf.
					newFrame 
						rotateAt: rFcenterF
						axisF: axiszPF
						theta: thetaF.
					partFrame copyrFfFandAFfFrom: newFrame.
					self interface shiftDown 
						ifTrue: [self interface followPart: self metaObject part]]].
	rotateHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'rotate world'.
	lines := OrderedCollection new.
	block := 
			[:deg | 
			| radius theta tip lineGO |
			radius := 100.
			theta := deg negated asDouble degreesToRadians.
			tip := (Point r: radius theta: theta) rounded.
			lineGO := CADLineGO start: 0 @ 0 stop: tip.
			lines addLast: lineGO].
	block value: 0.
	compositeGO := GFCompositeGO graphicObjects: lines.
	compositeGO hideVisibleAreaIndicator.
	compositeGO disableInteraction.
	rotateHandle displayImage: compositeGO.
	^rotateHandle</body>

<body package="xCAD" selector="solidModel">solidModel
	^self metaObject solidModel</body>

<body package="xCAD" selector="tiltPartHandle">tiltPartHandle
	"
	Show tilt handle at center of part. 
	Draw circles for 90deg and 180deg tilt away from screen normal. 
	Track mouse, use vector from center to cursor for tilt direction and magnitude. 
	The F frame is the frame supporting the part refFrame. 
	It is either an assembly refFrame or the world frame. 
	"

	| aPartFrame projectionFrame aAOP tiltHandle pixelPerDegree |
	aPartFrame := self metaObject part refFrame.
	projectionFrame := aPartFrame interface projectionFrame.
	aAOP := projectionFrame aAOf.
	tiltHandle := CADTrackHandle on: aPartFrame at: #rDbodycenterPx.
	tiltHandle hotSpot: [:handle | handle origin].
	pixelPerDegree := 1.0d.
	tiltHandle setSense: nil
		change: 
			[:partFrame :frozenPartFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector tiltVector aAFP axisPF thetaF newFrame rfcenterf rFcenterF |
			radialVector := rDnewPx - rDfirstPx.
			radialVector isZero 
				ifFalse: 
					[tiltVector := radialVector y negated @ radialVector x.
					aAFP := frozenPartFrame aAOF transpose timesFullMatrix: aAOP.
					axisPF := aAFP 
								timesFullColumn: (projectionFrame rPpPfromrDpPx: tiltVector).
					thetaF := (radialVector r / pixelPerDegree) degreesToRadians.
					newFrame := frozenPartFrame shallowCopy.
					rfcenterf := frozenPartFrame body center.
					rFcenterF := frozenPartFrame rFpFfromrfpf: rfcenterf.
					newFrame 
						rotateAt: rFcenterF
						axisF: axisPF
						theta: thetaF negated.
					partFrame copyrFfFandAFfFrom: newFrame.
					self interface shiftDown 
						ifTrue: [self interface followPart: self metaObject part]]].
	tiltHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	tiltHandle mementoType: #positionMemento.
	tiltHandle description: 'tilt world'.	"	circles := OrderedCollection new. 
	block := 
	[:deg | 
	| radius rect ellipse string text | 
	radius := (deg * pixelPerDegree) rounded. 
	rect := radius negated @ radius negated corner: radius @ radius. 
	ellipse := GFEllipseGO ellipse: rect. 
	ellipse fillColor: nil. 
	ellipse disableInteraction. 
	circles addLast: ellipse. 
	string := deg asString , 'deg'. 
	text := GFTextGO text: string. 
	text translateBy: 0 @ radius. 
	text disableInteraction. 
	circles addLast: text]. 
	block value: 90. 
	block value: 180. 
	compositeGO := GFCompositeGO graphicObjects: circles. 
	compositeGO hideVisibleAreaIndicator. 
	compositeGO disableInteraction. 
	tiltHandle displayImage: compositeGO. 
	"
	^tiltHandle</body>

<body package="xCAD" selector="tiltPartHandle1">tiltPartHandle1
	"
	Show tilt handle at center of part. 
	Draw circles for 90deg and 180deg tilt away from screen normal. 
	Track mouse, use vector from center to cursor for tilt direction and magnitude. 
	The F frame is the frame supporting the part refFrame. 
	It is either an assembly refFrame or the world frame. 
	"

	| aPartFrame projectionFrame aAOP tiltHandle pixelPerDegree |
	aPartFrame := self metaObject part refFrame.
	projectionFrame := aPartFrame interface projectionFrame.
	aAOP := projectionFrame aAOf.
	tiltHandle := CADTrackHandle on: aPartFrame at: #rDbodycenterPx.
	tiltHandle hotSpot: [:handle | handle origin].
	pixelPerDegree := 1.0d.
	tiltHandle setSense: nil
		change: 
			[:partFrame :frozenPartFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector tiltVector aAFP axisPF thetaF newFrame rfcenterf rFcenterF |
			radialVector := rDnewPx - rDfirstPx.
			radialVector isZero
				ifFalse: 
					[tiltVector := radialVector y negated @ radialVector x.
					aAFP := frozenPartFrame aAOF transpose timesFullMatrix: aAOP.
					axisPF := aAFP timesFullColumn: (projectionFrame rPpPfromrDpPx: tiltVector).
					thetaF := (radialVector r / pixelPerDegree) degreesToRadians.
					newFrame := frozenPartFrame shallowCopy.
					rfcenterf := frozenPartFrame body center.
					rFcenterF := frozenPartFrame rFpFfromrfpf: rfcenterf.
					newFrame
						rotateAt: rFcenterF
						axisF: axisPF
						theta: thetaF negated.
					partFrame copyrFfFandAFfFrom: newFrame]].
	tiltHandle mementoType: #positionMemento.
	tiltHandle description: 'tilt world'.	"	circles := OrderedCollection new. 
	block := 
	[:deg | 
	| radius rect ellipse string text | 
	radius := (deg * pixelPerDegree) rounded. 
	rect := radius negated @ radius negated corner: radius @ radius. 
	ellipse := GFEllipseGO ellipse: rect. 
	ellipse fillColor: nil. 
	ellipse disableInteraction. 
	circles addLast: ellipse. 
	string := deg asString , 'deg'. 
	text := GFTextGO text: string. 
	text translateBy: 0 @ radius. 
	text disableInteraction. 
	circles addLast: text]. 
	block value: 90. 
	block value: 180. 
	compositeGO := GFCompositeGO graphicObjects: circles. 
	compositeGO hideVisibleAreaIndicator. 
	compositeGO disableInteraction. 
	tiltHandle displayImage: compositeGO. 
	"
	^tiltHandle</body>
</methods>

<methods>
<class-id>StCAD.CADFaceGO</class-id> <category>calc</category>

<body package="xCAD" selector="aColorDialog">aColorDialog
	self aCADPartGO aColorDialog</body>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	"Select me if polyline is selected. Remove polyline selection."

	super graphicsIntersecting: rDpD collectIn: set.
	(set remove: self metaObject polyline cadObject ifAbsent: nil) notNil ifTrue: [set add: self]</body>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADPartBryantAnglesDialog openOn: self metaObject part</body>

<body package="xCAD" selector="positionDialog">positionDialog
	CADPartDirectionDialog openOn: self metaObject part</body>

<body package="xCAD" selector="velocityDialog">velocityDialog
	CADPartVelocityDialog openOn: self metaObject part</body>
</methods>


<methods>
<class-id>StCAD.CADFrameGO class</class-id> <category>accessing</category>

<body package="xCAD" selector="AxisLength">AxisLength
	^AxisLength</body>

<body package="xCAD" selector="AxisLength:">AxisLength: double 
	AxisLength := double</body>
</methods>


<methods>
<class-id>StCAD.CADFrameGO</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	self axisLength: AxisLength.
	lineWidth := 2</body>
</methods>

<methods>
<class-id>StCAD.CADFrameGO</class-id> <category>accessing</category>

<body package="xCAD" selector="axisLength">axisLength
	^axisLength</body>

<body package="xCAD" selector="axisLength:">axisLength: double 
	axisLength := double</body>

<body package="xCAD" selector="dimension">dimension
	"1D lines in three directions."

	^1.5</body>

<body package="xCAD" selector="geoObject:">geoObject: geoMarker 
	"RGB is xyz axes."

	| block |
	super geoObject: geoMarker.
	block := 
			[:color | 
			| lineGO |
			lineGO := CADLineGO start: 0 @ 0 stop: 0 @ 0.
			lineGO width: lineWidth.
			lineGO color: color.
			lineGO disableInteraction.
			lineGO].
	self add: (block value: Color red).
	self add: (block value: Color green).
	self add: (block value: Color blue).
	self hideVisibleAreaIndicator.
	self enableDefaultInteraction</body>

<body package="xCAD" selector="geoRefFrame">geoRefFrame
	^self metaObject refFrame</body>

<body package="xCAD" selector="rDoriginPx">rDoriginPx
	| geo |
	geo := self metaObject.
	^geo refFrame rDoriginPx</body>
</methods>

<methods>
<class-id>StCAD.CADFrameGO</class-id> <category>calc</category>

<body package="xCAD" selector="basicUpdateProjection:">basicUpdateProjection: projectionFrame 
	| geoFrame rDfD rDxD rDyD rDzD axis xaxis yaxis zaxis |
	geoFrame := self geoRefFrame.
	rDfD := projectionFrame rDpPxfromrOpO: geoFrame rOfO.
	axis := (StMFullColumn zero: 3).
	xaxis := axis copy.
	xaxis at: 1 put: axisLength.
	yaxis := axis copy.
	yaxis at: 2 put: axisLength.
	zaxis := axis copy.
	zaxis at: 3 put: axisLength.
	rDxD := projectionFrame rDpPxfromrOpO: (geoFrame rOpOfromrfpf: xaxis).
	rDyD := projectionFrame rDpPxfromrOpO: (geoFrame rOpOfromrfpf: yaxis).
	rDzD := projectionFrame rDpPxfromrOpO: (geoFrame rOpOfromrfpf: zaxis).
	(graphicObjects at: 1)
		start: rDfD stop: rDxD.
	(graphicObjects at: 2)
		start: rDfD stop: rDyD.
	(graphicObjects at: 3)
		start: rDfD stop: rDzD</body>

<body package="xCAD" selector="cadPlot">cadPlot
	self interface cadApp openPlotOn: self metaObject withSpec: #windowSpec</body>

<body package="xCAD" selector="dataAxesIntersect:">dataAxesIntersect: rDpD 
	| interface geoFrame |
	interface := self interface.
	geoFrame := self geoRefFrame.
	^geoFrame
		dataAxesIntersectLine: (interface projectorAt: rDpD)
		axisLength: axisLength
		tolerance: self metrePerPixel * 4</body>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	| data depth |
	(self displayBox containsPoint: rDpD)
		ifTrue: 
			[data := self dataAxesIntersect: rDpD.
			(data at: 1)
				ifTrue: 
					[depth := data at: 4.
					set add: self -&gt; depth]]</body>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	self basicUpdateProjection: projectionFrame.
	graphicObjects do: [:each | each displayWith: aPen]</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	self basicUpdateProjection: projectionFrame.
	self quietlyResetVisibleArea</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	self basicUpdateProjection: projectionFrame.
	self resetVisibleArea</body>
</methods>


<methods>
<class-id>StCAD.CADWorldFrameGO</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	lineWidth := 1</body>
</methods>

<methods>
<class-id>StCAD.CADWorldFrameGO</class-id> <category>accessing</category>

<body package="xCAD" selector="axisLength:">axisLength: double 
	axisLength := 5 * double</body>

<body package="xCAD" selector="geoObject:">geoObject: geoFrame 
	super geoObject: geoFrame.
	self disableInteraction</body>

<body package="xCAD" selector="geoRefFrame">geoRefFrame
	^self metaObject</body>
</methods>

<methods>
<class-id>StCAD.CADWorldFrameGO</class-id> <category>calc</category>

<body package="xCAD" selector="graphicsIntersecting:collectIn:">graphicsIntersecting: rDpD collectIn: set 
	"Do nothing."
</body>
</methods>


<methods>
<class-id>StCAD.CADAssemblyGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Size' 
				#value: #aSizeDialog ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADAssemblyGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aSizeDialog">aSizeDialog
	| magnification interface |
	magnification := Dialog prompt: 'Magnify Assembly by'
				defaultExpression: 1.0d printString.
	magnification isNil ifTrue: [^self].
	(magnification isReal and: [magnification positive]) 
		ifTrue: 
			[magnification ~= 1 
				ifTrue: 
					[interface := self interface.
					(interface geoRootItem)
						magnifySelf: magnification asDouble;
						changed.
					interface projectWorld.
					interface cadApp menuViewRegen]]
		ifFalse: [Dialog warn: 'Magnification must be a positive number.']</body>

<body package="xCAD" selector="dimension">dimension
	^3</body>

<body package="xCAD" selector="geoObject:">geoObject: geoAssembly 
	| interface block |
	super geoObject: geoAssembly.
	interface := geoAssembly interface.
	block := [:item | interface createGOfor: item].
	geoAssembly cLighting do: block.
	geoAssembly markers do: block.
	geoAssembly anyParts do: block.
	geoAssembly constraintSets do: block.
	geoAssembly forcesTorques do: block.
	interface createGOfor: geoAssembly gravity.
	geoAssembly aDXFBLOCK ifNotNil: block.
	geoAssembly aNMT ifNotNil: block</body>
</methods>


<methods>
<class-id>StCAD.CADSketchGO</class-id> <category>accessing</category>

<body package="xCAD" selector="dimension">dimension
	^2</body>

<body package="xCAD" selector="geoObject:">geoObject: geoSketch 
	| interface |
	super geoObject: geoSketch.
	interface := geoSketch interface.
	geoSketch graphics do: [:graphic | interface createGOfor: graphic].
	interface
		when: #noActiveSketch
		ask: self
		perform: #release</body>
</methods>


<methods>
<class-id>StCAD.CADNMTGO</class-id> <category>As yet unclassified</category>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	| aModel aModelRefFrame rOMO aAOM cCorner block rDcP aRectangle |
	aModel := self metaObject.
	aModelRefFrame := aModel aRefFrame.
	rOMO := aModelRefFrame rOfO.
	aAOM := aModelRefFrame aAOf.
	cCorner := aModel aBoundingBox cCorner.
	block := 
			[:aCorner | 
			| rOcO |
			rOcO := rOMO + (aAOM timesFullColumn: aCorner).
			projectionFrame rDpPxfromrOpO: rOcO].
	rDcP := block value: cCorner first.
	aRectangle := Rectangle origin: rDcP copy corner: rDcP copy.
	2 to: cCorner size
		do: [:i | aRectangle expandToBound: (block value: (cCorner at: i))].
	self visibleArea: aRectangle</body>
</methods>


<methods>
<class-id>StCAD.CADSolidModelGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aCADPartGO">aCADPartGO
	^container aCADPartGO</body>

<body package="xCAD" selector="aColor">aColor
	^container aColor</body>

<body package="xCAD" selector="geoObject:">geoObject: geoSolidModel 
	| interface |
	super geoObject: geoSolidModel.
	interface := geoSolidModel interface.
	geoSolidModel faces asOrderedCollection do: [:face | interface createGOfor: face]</body>

<body package="xCAD" selector="isSolidModel">isSolidModel
	^true</body>
</methods>


<methods>
<class-id>StCAD.CADCurveMarkerGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Trace' 
				#enabled: false 
				#hidden: true 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Position' 
							#nameKey: #tracePositonID 
							#value: #tracePositon 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Velocity' 
							#nameKey: #traceVelocityID 
							#value: #traceVelocity 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Acceleration' 
							#nameKey: #traceAccelerationID 
							#value: #traceAcceleration 
							#indication: false ) ) #(3 ) nil ) ) ) #(2 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADCurveMarkerGO</class-id> <category>accessing</category>

<body package="xCAD" selector="geoObject:">geoObject: geoMarker 
	| cadCurve |
	super geoObject: geoMarker.
	cadCurve := geoMarker interface createGOfor: geoMarker rFfFCurve.
	cadCurve color: Color cyan copy.
	self disableHandles.
	self disablePositionHandle</body>
</methods>

<methods>
<class-id>StCAD.CADCurveMarkerGO</class-id> <category>calc</category>

<body package="xCAD" selector="projectOn:animateWith:">projectOn: projectionFrame animateWith: aPen 
	super basicUpdateProjection: projectionFrame.
	(graphicObjects at: 4)
		basicUpdateProjection: projectionFrame.
	graphicObjects do: [:each | each displayWith: aPen]</body>

<body package="xCAD" selector="quietlyUpdateProjection:">quietlyUpdateProjection: projectionFrame 
	super basicUpdateProjection: projectionFrame.
	(graphicObjects at: 4)
		quietlyUpdateProjection: projectionFrame.
	self quietlyResetVisibleArea</body>

<body package="xCAD" selector="updateProjection:">updateProjection: projectionFrame 
	super basicUpdateProjection: projectionFrame.
	(graphicObjects at: 4)
		updateProjection: projectionFrame.
	self resetVisibleArea</body>
</methods>


<methods>
<class-id>StCAD.CADPartGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Position' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Direction' 
							#value: #positionDialog ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Angle' 
							#value: #posAngDialog ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Velocity' 
				#value: #velocityDialog ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Color' 
				#value: #aColorDialog ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Size' 
				#value: #aSizeDialog ) ) #(4 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADPartGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aCADPartGO">aCADPartGO
	^self</body>

<body package="xCAD" selector="aColor">aColor
	^self metaObject aColor</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| answer |
	answer := OrderedCollection new: 10.
	answer add: (self positionHandleAt: #topLeft).
	answer add: (self positionHandleAt: #topRight).
	answer add: (self positionHandleAt: #bottomLeft).
	answer add: (self positionHandleAt: #bottomRight).
	answer add: self tiltPartHandle.
	answer add: self rotatePartHandle.
	^answer</body>

<body package="xCAD" selector="defaultHandles1">defaultHandles1
	^(super defaultHandles) add: self defaultPositionHandle; yourself</body>

<body package="xCAD" selector="dimension">dimension
	^3</body>

<body package="xCAD" selector="geoObject:">geoObject: geoPart 
	| interface block |
	super geoObject: geoPart.
	interface := geoPart interface.
	block := [:item | interface createGOfor: item].
	geoPart solidModel ifNotNil: block.
	geoPart massMarker ifNotNil: block.
	geoPart markers do: block.
	geoPart aDXFBLOCK ifNotNil: block.
	geoPart aNMT ifNotNil: block</body>

<body package="xCAD" selector="positionHandleAt:">positionHandleAt: symbol 
	| posHandle |
	posHandle := super positionHandleAt: symbol.
	posHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	^posHandle</body>

<body package="xCAD" selector="positionMemento">positionMemento
	"	Transcript cr; show: 'CADPartGO&gt;positionMemento.'."

	| partRefFrame aMemento |
	partRefFrame := self metaObject refFrame.
	aMemento := GFMemento originator: self.
	aMemento
		addActionReceiver: partRefFrame
		selector: #rFfF:aAFf:
		arguments: (Array with: partRefFrame rFfF copy with: partRefFrame aAFf copy).
	aMemento addActionReceiver: container selector: #updateFromGEO.
	^aMemento</body>

<body package="xCAD" selector="releaseSolidModel">releaseSolidModel
	| cadSolidModel |
	cadSolidModel := graphicObjects detect: [:cad | cad isSolidModel]
				ifNone: nil.
	cadSolidModel notNil ifTrue: [cadSolidModel release]</body>

<body package="xCAD" selector="rotatePartHandle">rotatePartHandle
	"
	Show rotate handle at 100@0 from part center. 
	Draw line from center to right as reference. 
	Track mouse, use angle from center to cursor and reference for rotation. 
	The F frame is the frame supporting the part refFrame. 
	It is either an assembly refFrame or the world frame. 
	"

	| aPartFrame projectionFrame aAOP rotateHandle lines block compositeGO |
	aPartFrame := self metaObject part refFrame.
	projectionFrame := aPartFrame interface projectionFrame.
	aAOP := projectionFrame aAOf.
	rotateHandle := CADTrackHandle on: aPartFrame at: #rDbodycenterPx.
	rotateHandle hotSpot: [:handle | handle origin + (100 @ 0)].
	rotateHandle setSense: nil
		change: 
			[:partFrame :frozenPartFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector zP aAFP axiszPF thetaF newFrame rfcenterf rFcenterF |
			radialVector := 100 @ 0 + rDnewPx - rDfirstPx.
			radialVector isZero 
				ifFalse: 
					[zP := StMFullColumn 
								with: 0.0d
								with: 0.0d
								with: 1.0d.
					aAFP := frozenPartFrame aAOF transpose timesFullMatrix: aAOP.
					axiszPF := aAFP timesFullColumn: zP.
					thetaF := radialVector theta asDouble.
					newFrame := frozenPartFrame copy.
					rfcenterf := frozenPartFrame body center.
					rFcenterF := frozenPartFrame rFpFfromrfpf: rfcenterf.
					newFrame 
						rotateAt: rFcenterF
						axisF: axiszPF
						theta: thetaF.
					partFrame copyrFfFandAFfFrom: newFrame.
					self interface shiftDown 
						ifTrue: [self interface followPart: self metaObject part]]].
	rotateHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'rotate world'.
	lines := OrderedCollection new.
	block := 
			[:deg | 
			| radius theta tip lineGO |
			radius := 100.
			theta := deg negated asDouble degreesToRadians.
			tip := (Point r: radius theta: theta) rounded.
			lineGO := CADLineGO start: 0 @ 0 stop: tip.
			lines addLast: lineGO].
	block value: 0.
	compositeGO := GFCompositeGO graphicObjects: lines.
	compositeGO hideVisibleAreaIndicator.
	compositeGO disableInteraction.
	rotateHandle displayImage: compositeGO.
	^rotateHandle</body>

<body package="xCAD" selector="tiltPartHandle">tiltPartHandle
	"
	Show tilt handle at center of part. 
	Draw circles for 90deg and 180deg tilt away from screen normal. 
	Track mouse, use vector from center to cursor for tilt direction and magnitude. 
	The F frame is the frame supporting the part refFrame. 
	It is either an assembly refFrame or the world frame. 
	"

	| aPartFrame projectionFrame aAOP tiltHandle pixelPerDegree |
	aPartFrame := self metaObject part refFrame.
	projectionFrame := aPartFrame interface projectionFrame.
	aAOP := projectionFrame aAOf.
	tiltHandle := CADTrackHandle on: aPartFrame at: #rDbodycenterPx.
	tiltHandle hotSpot: [:handle | handle origin].
	pixelPerDegree := 1.0d.
	tiltHandle setSense: nil
		change: 
			[:partFrame :frozenPartFrame :rDoriginPx :rDfirstPx :rDoldPx :rDnewPx | 
			| radialVector tiltVector aAFP axisPF thetaF newFrame rfcenterf rFcenterF |
			radialVector := rDnewPx - rDfirstPx.
			radialVector isZero 
				ifFalse: 
					[tiltVector := radialVector y negated @ radialVector x.
					aAFP := frozenPartFrame aAOF transpose timesFullMatrix: aAOP.
					axisPF := aAFP 
								timesFullColumn: (projectionFrame rPpPfromrDpPx: tiltVector).
					thetaF := (radialVector r / pixelPerDegree) degreesToRadians.
					newFrame := frozenPartFrame shallowCopy.
					rfcenterf := frozenPartFrame body center.
					rFcenterF := frozenPartFrame rFpFfromrfpf: rfcenterf.
					newFrame 
						rotateAt: rFcenterF
						axisF: axisPF
						theta: thetaF negated.
					partFrame copyrFfFandAFfFrom: newFrame.
					self interface shiftDown 
						ifTrue: [self interface followPart: self metaObject part]]].
	tiltHandle releaseAction: 
			[self interface shiftDown 
				ifTrue: [self interface followPart: self metaObject part]].
	tiltHandle mementoType: #positionMemento.
	tiltHandle description: 'tilt world'.	"	circles := OrderedCollection new. 
	block := 
	[:deg | 
	| radius rect ellipse string text | 
	radius := (deg * pixelPerDegree) rounded. 
	rect := radius negated @ radius negated corner: radius @ radius. 
	ellipse := GFEllipseGO ellipse: rect. 
	ellipse fillColor: nil. 
	ellipse disableInteraction. 
	circles addLast: ellipse. 
	string := deg asString , 'deg'. 
	text := GFTextGO text: string. 
	text translateBy: 0 @ radius. 
	text disableInteraction. 
	circles addLast: text]. 
	block value: 90. 
	block value: 180. 
	compositeGO := GFCompositeGO graphicObjects: circles. 
	compositeGO hideVisibleAreaIndicator. 
	compositeGO disableInteraction. 
	tiltHandle displayImage: compositeGO. 
	"
	^tiltHandle</body>
</methods>

<methods>
<class-id>StCAD.CADPartGO</class-id> <category>calc</category>

<body package="xCAD" selector="aColorDialog">aColorDialog
	| geoObject aColor dialogResponse |
	geoObject := self metaObject.
	aColor := geoObject aColor.
	dialogResponse := CADColorDialog openOn: aColor.
	dialogResponse 
		ifTrue: 
			[geoObject removeDisplayList.
			self damaged]</body>

<body package="xCAD" selector="aSizeDialog">aSizeDialog
	| magnification geoObject |
	magnification := Dialog prompt: 'Magnify Part by'
				defaultExpression: 1.0d printString.
	magnification isNil ifTrue: [^self].
	(magnification isReal and: [magnification positive]) 
		ifTrue: 
			[magnification ~= 1 
				ifTrue: 
					[geoObject := self metaObject.
					geoObject magnifySelf: magnification asDouble.
					self damaged.
					self interface cadApp menuViewRegen]]
		ifFalse: [Dialog warn: 'Magnification must be a positive number.']</body>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADPartBryantAnglesDialog openOn: self metaObject</body>

<body package="xCAD" selector="positionDialog">positionDialog
	CADPartDirectionDialog openOn: self metaObject</body>

<body package="xCAD" selector="velocityDialog">velocityDialog
	CADPartVelocityDialog openOn: self metaObject</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"Tools.MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Position' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Direction' 
							#value: #positionDialog ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Angle' 
							#value: #posAngDialog ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Rotate' 
							#value: #rotateDialog ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'PositionPart' 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Direction' 
							#value: #positionPartDialog ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Angle' 
							#value: #posAnglePartDialog ) ) #(2 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Velocity' 
				#value: #velocityDialog ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Trace' 
				#enabled: false 
				#hidden: true 
				#submenu: #(#{UI.Menu} #(
						#(#{UI.MenuItem} 
							#rawLabel: 'Position' 
							#nameKey: #tracePositonID 
							#value: #tracePositon 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Velocity' 
							#nameKey: #traceVelocityID 
							#value: #traceVelocity 
							#indication: false ) 
						#(#{UI.MenuItem} 
							#rawLabel: 'Acceleration' 
							#nameKey: #traceAccelerationID 
							#value: #traceAcceleration 
							#indication: false ) ) #(3 ) nil ) ) 
			#(#{UI.MenuItem} 
				#rawLabel: 'Size' 
				#value: #aSizeDialog ) ) #(6 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADMarkerGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aSizeDialog">aSizeDialog
	self interface editMarkerSize</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	^Array with: self defaultPositionHandle</body>

<body package="xCAD" selector="defaultHandles1">defaultHandles1
	^Array with: self rotateAboutZHandle</body>

<body package="xCAD" selector="positionMemento">positionMemento
	"	Transcript cr; show: 'CADFaceGO&gt;positionMemento.'."

	| geoMarker markerRefFrame aMemento |
	geoMarker := self metaObject.
	markerRefFrame := geoMarker refFrame.
	aMemento := GFMemento originator: self.
	aMemento
		addActionReceiver: markerRefFrame
		selector: #rFfF:aAFf:
		arguments: (Array with: markerRefFrame rFfF copy with: markerRefFrame aAFf copy).
	aMemento addActionReceiver: container selector: #updateFromGEO.
	^aMemento</body>

<body package="xCAD" selector="rDoriginPx1">rDoriginPx1
	| geo rOoriginO |
	geo := self metaObject.
	rOoriginO := geo refFrame rOfO.
	^self interface projectionFrame rDpPxfromrOpO: rOoriginO</body>

<body package="xCAD" selector="rotateAboutZHandle">rotateAboutZHandle
	"Rotate marker about its z axis depending on screen x displacement."

	| aMarkerFrame rotateHandle degreePerPixel unitz |
	aMarkerFrame := self metaObject refFrame.
	unitz := (StMFullColumn zero: 3).
	unitz at: 3 put: axisLength.
	rotateHandle := CADTrackHandle
				on: aMarkerFrame
				at: #rDpPxfromrfpf:
				with: unitz.
	rotateHandle hotSpot: [:handle | handle origin].
	degreePerPixel := 1.0d.
	rotateHandle setSense: nil
		change: 
			[:bMarkerFrame :frozenMarkerFrame :rDoriginD :rDfirstD :rDoldD :rDnewD | 
			| radialVector axiszfF theta newFrame |
			radialVector := rDnewD - rDfirstD.
			radialVector isZero
				ifFalse: 
					[axiszfF := frozenMarkerFrame aAFf column: 3.
					theta := radialVector x * degreePerPixel degreesToRadians.
					newFrame := frozenMarkerFrame copy.
					newFrame
						rotateAt: frozenMarkerFrame rFfF
						axisF: axiszfF
						theta: theta.
					bMarkerFrame copyrFfFandAFfFrom: newFrame]].
	rotateHandle mementoType: #positionMemento.
	rotateHandle description: 'rotate about z'.
	^rotateHandle</body>
</methods>

<methods>
<class-id>StCAD.CADMarkerGO</class-id> <category>calc</category>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADMarkerBryantAnglesDialog openOn: self metaObject</body>

<body package="xCAD" selector="posAnglePartDialog">posAnglePartDialog
	CADPartViaMarkerBryantAnglesDialog openOn: self metaObject</body>

<body package="xCAD" selector="positionDialog">positionDialog
	CADMarkerDirectionDialog openOn: self metaObject</body>

<body package="xCAD" selector="positionPartDialog">positionPartDialog
	CADPartViaMarkerDirectionDialog openOn: self metaObject</body>

<body package="xCAD" selector="rotateDialog">rotateDialog
	| array axisf theta markerRefFrame |
	axisf := 3.
	theta := 90.0d.
	array := Array with: axisf with: theta.
	(CADRotateMarkerDialog openOn: array)
		ifTrue: 
			[axisf := array at: 1.
			theta := (array at: 2) degreesToRadians.
			markerRefFrame := self geoRefFrame.
			markerRefFrame rotateAxisf: axisf theta: theta.
			self updateFromGEO]</body>

<body package="xCAD" selector="velocityDialog">velocityDialog
	CADMarkerVelocityDialog openOn: self metaObject</body>
</methods>


<methods>
<class-id>StCAD.MOSES.FrameGO</class-id> <category>accessing</category>

<body package="xCAD" selector="axisLength">axisLength
	^2 * AxisLength</body>

<body package="xCAD" selector="axisLength:">axisLength: double 
	axisLength := 2 * double</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| handle |
	handle := self defaultPositionHandle.
	handle displayImage: (GFTextGO text: '  M').
	^Array with: handle</body>
</methods>


<methods>
<class-id>StCAD.CADGravityGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addItemLabel: 'Edit' value: [interface insertGravity].
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="aTreeViewPopupMenu">aTreeViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addItemLabel: 'Edit' value: [interface insertGravity].
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>
</methods>


<methods>
<class-id>StCAD.PDMS.FrameGO</class-id> <category>accessing</category>

<body package="xCAD" selector="axisLength:">axisLength: double 
	axisLength := 2 * double</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| handle |
	handle := self defaultPositionHandle.
	handle displayImage: (GFTextGO text: '  R').
	^Array with: handle</body>
</methods>


<methods>
<class-id>StCAD.POVRay.FrameGO</class-id> <category>accessing</category>

<body package="xCAD" selector="axisLength:">axisLength: double 
	axisLength := 2 * double</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	| handle |
	handle := self defaultPositionHandle.
	handle displayImage: (GFTextGO text: '  P').
	^Array with: handle</body>
</methods>


<methods>
<class-id>StCAD.CADPlaneGO</class-id> <category>accessing</category>

<body package="xCAD" selector="dimension">dimension
	^2</body>
</methods>


<methods>
<class-id>StCAD.CADDXFBLOCKGO</class-id> <category>accessing</category>

<body package="xCAD" selector="dimension">dimension
	^3</body>

<body package="xCAD" selector="geoObject:">geoObject: geoSketch 
	| interface |
	super geoObject: geoSketch.
	interface := geoSketch interface.
	geoSketch graphics do: [:graphic | interface createGOfor: graphic]</body>
</methods>


<methods>
<class-id>Core.Point</class-id> <category>CAD</category>

<body package="xCAD" selector="fitSelfInRect:">fitSelfInRect: aBoundingRect 
	aBoundingRect isDefined 
		ifTrue: 
			[aBoundingRect origin: (self min: aBoundingRect origin)
				corner: (self max: aBoundingRect corner)]
		ifFalse: [aBoundingRect origin: self copy corner: self copy]</body>
</methods>


<methods>
<class-id>StCAD.CADParallelLightingDialog class</class-id> <category>resources</category>

<body package="xCAD" selector="menuBar">menuBar
	"Tools.MenuEditor new openOnClass: self andSelector: #menuBar"

	&lt;resource: #menu&gt;
	^#(#{UI.Menu} #(
			#(#{UI.MenuItem} 
				#rawLabel: 'Explain' 
				#nameKey: #menuExplainLightingID 
				#value: #menuExplainLighting ) ) #(1 ) nil ) decodeAsLiteralArray</body>
</methods>

<methods>
<class-id>StCAD.CADParallelLightingDialog class</class-id> <category>interface specs</category>

<body package="xCAD" selector="windowSpec">windowSpec
	"Tools.UIPainter new openOnClass: self andSelector: #windowSpec"

	&lt;resource: #canvas&gt;
	^#(#{UI.FullSpec} 
		#window: 
		#(#{UI.WindowSpec} 
			#label: 'Parallel Lighting Dialog' 
			#min: #(#{Core.Point} 627 309 ) 
			#max: #(#{Core.Point} 627 309 ) 
			#bounds: #(#{Graphics.Rectangle} 403 404 1030 713 ) 
			#flags: 4 
			#menu: #menuBar 
			#isEventDriven: true ) 
		#component: 
		#(#{UI.SpecCollection} 
			#collection: #(
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.LayoutFrame} 0 0 -54 1 0 1.0 -22 1 ) 
					#name: #adButtonID 
					#flags: 0 
					#majorKey: #{StCAD.StDoc.AdButton} 
					#minorKey: #centeredWindowSpec 
					#clientKey: #adButton ) 
				#(#{UI.SubCanvasSpec} 
					#layout: #(#{Graphics.Rectangle} 103 21 338 156 ) 
					#name: #aJunColorChoiceHSBID 
					#flags: 0 
					#majorKey: #{Jun.JunColorChoiceHSB} 
					#minorKey: #windowSpec 
					#clientKey: #aJunColorChoiceHSB ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 0 0 71 25 ) 
							#model: #accept 
							#label: 'OK' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 108 0 179 25 ) 
							#model: #reset 
							#label: 'Reset' 
							#style: #default 
							#defaultable: true ) 
						#(#{UI.ActionButtonSpec} 
							#layout: #(#{Graphics.Rectangle} 216 0 287 25 ) 
							#model: #cancel 
							#label: 'Cancel' 
							#style: #default 
							#defaultable: true ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 171 179 458 204 ) 
						#name: #Composite2 ) ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 409 55 590 87 ) 
					#model: #zDirX 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 409 86 590 118 ) 
					#model: #zDirY 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.InputFieldSpec} 
					#layout: #(#{Graphics.Rectangle} 409 117 590 149 ) 
					#model: #zDirZ 
					#callbacksSpec: 
					#(#{UI.UIEventCallbackSubSpec} 
						#requestFocusOutSelector: 
						#validateDouble: 
						#requestValueChangeSelector: 
						#validateDouble: ) 
					#alignment: #right 
					#style: #default 
					#type: #number ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 443 18 ) 
					#label: 'Direction of Light' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 374 59 ) 
					#label: 'X' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 373 90 ) 
					#label: 'Y' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 374 121 ) 
					#label: 'Z' 
					#style: #default ) 
				#(#{UI.LabelSpec} 
					#layout: #(#{Core.Point} 358 33 ) 
					#label: 'World' 
					#style: #default ) 
				#(#{UI.CompositeSpecCollection} 
					#collection: #(
						#(#{UI.RadioButtonSpec} 
							#layout: #(#{Core.Point} 0 0 ) 
							#name: #RadioButton1 
							#model: #isOn 
							#label: 'On' 
							#select: true ) 
						#(#{UI.RadioButtonSpec} 
							#layout: #(#{Core.Point} 0 42 ) 
							#name: #RadioButton2 
							#model: #isOn 
							#label: 'Off' 
							#select: false ) ) 
					#compositeSpec: 
					#(#{UI.CompositeSpec} 
						#layout: #(#{Graphics.Rectangle} 36 57 81 120 ) 
						#name: #Composite1 ) ) ) ) )</body>
</methods>


<methods>
<class-id>StCAD.CADParallelLightingDialog</class-id> <category>accessing</category>

<body package="xCAD" selector="adaptorzDirat:">adaptorzDirat: i 
	| plugAdap lighting zDir |
	plugAdap := PluggableAdaptor on: aLighting.
	plugAdap 
		getBlock: 
			[:model | 
			lighting := model value.
			zDir := lighting aRefFrame aAOf column: 3.
			zDir at: i]
		putBlock: [:model :value | ]
		updateBlock: [:model :aspect :parameter | false].
	^BufferedValueHolder subject: plugAdap triggerChannel: bufferTrigger</body>

<body package="xCAD" selector="zDirX">zDirX
	^zDirX</body>

<body package="xCAD" selector="zDirY">zDirY
	^zDirY</body>

<body package="xCAD" selector="zDirZ">zDirZ
	^zDirZ</body>
</methods>

<methods>
<class-id>StCAD.CADParallelLightingDialog</class-id> <category>initialize-release</category>

<body package="xCAD" selector="initialize">initialize
	super initialize.
	zDirX := self adaptorzDirat: 1.
	zDirY := self adaptorzDirat: 2.
	zDirZ := self adaptorzDirat: 3</body>
</methods>

<methods>
<class-id>StCAD.CADParallelLightingDialog</class-id> <category>private</category>

<body package="xCAD" selector="hasInputValid">hasInputValid
	| zDir |
	zDirX myDependents notNil 
		ifTrue: 
			[zDir := StMFullColumn new: 3.
			zDir at: 1 put: zDirX value.
			zDir at: 2 put: zDirY value.
			zDir at: 3 put: zDirZ value.
			zDir length &lt; 1.0d-6 
				ifTrue: 
					[Dialog warn: 'Direction vector must be greater than 1.0d-6.'.
					^false]].
	^true</body>

<body package="xCAD" selector="updateDomainObjects">updateDomainObjects
	| aLightingRefFrame zDir xDir newAFf yDir |
	super updateDomainObjects.
	aLightingRefFrame := aLighting value aRefFrame.
	zDir := StMFullColumn 
				with: zDirX value
				with: zDirY value
				with: zDirZ value.
	zDir normalizeSelf.
	xDir := aLightingRefFrame aAFf column: 1.
	(xDir dot: zDir) abs &lt; 0.9d 
		ifTrue: [newAFf := StMFullMatrix rotationMatrixFromzDir: zDir xDir: xDir]
		ifFalse: 
			[yDir := aLightingRefFrame aAFf column: 2.
			newAFf := StMFullMatrix rotationMatrixFromzDir: zDir yDir: yDir].
	aLightingRefFrame aAFf: newAFf</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerGO class</class-id> <category>resources</category>

<body package="xCAD" selector="standardMenu">standardMenu
	"MenuEditor new openOnClass: self andSelector: #standardMenu"

	&lt;resource: #menu&gt;
	^#(#Menu #(
			#(#MenuItem 
				#rawLabel: 'Position' 
				#submenu: #(#Menu #(
						#(#MenuItem 
							#rawLabel: 'Direction' 
							#value: #positionDialog ) 
						#(#MenuItem 
							#rawLabel: 'Angle' 
							#value: #posAngDialog ) ) #(2 ) nil ) ) 
			#(#MenuItem 
				#rawLabel: 'PositionPart' 
				#submenu: #(#Menu #(
						#(#MenuItem 
							#rawLabel: 'Direction' 
							#value: #positionPartDialog ) 
						#(#MenuItem 
							#rawLabel: 'Angle' 
							#value: #posAnglePartDialog ) ) #(2 ) nil ) ) 
			#(#MenuItem 
				#rawLabel: 'Velocity' 
				#value: #velocityDialog ) 
			#(#MenuItem 
				#rawLabel: 'Plot' 
				#value: #cadPlot ) ) #(4 ) nil ) decodeAsLiteralArray</body>
</methods>


<methods>
<class-id>StCAD.CADMassMarkerGO</class-id> <category>accessing</category>

<body package="xCAD" selector="aGraphicViewPopupMenu">aGraphicViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="aTreeViewPopupMenu">aTreeViewPopupMenu
	| interface answerMenu drawingMenu |
	interface := self interface.
	answerMenu := Menu new.
	answerMenu addPart: self menu.
	drawingMenu := Menu new.
	drawingMenu addItemLabel: '&amp;Undo' value: [interface undo].
	answerMenu addItemGroup: (Array 
				with: ((MenuItem labeled: interface menuLabel) submenu: drawingMenu)).
	^answerMenu</body>

<body package="xCAD" selector="defaultHandles">defaultHandles
	"Answer the default handles of the receiver"

	^GFSelectionTrackHandle allCornersOf: self</body>

<body package="xCAD" selector="geoObject:">geoObject: geoMarker 
	super geoObject: geoMarker.
"	self disableHandles."
	self disablePositionHandle</body>
</methods>

<methods>
<class-id>StCAD.CADMassMarkerGO</class-id> <category>calc</category>

<body package="xCAD" selector="posAngDialog">posAngDialog
	CADMassMarkerBryantAnglesDialog openOn: self metaObject withSpec: #massMarkerWindowSpec</body>

<body package="xCAD" selector="positionDialog">positionDialog
	CADMassMarkerDirectionDialog openOn: self metaObject withSpec: #massMarkerWindowSpec</body>
</methods>


<methods>
<class-id>StCAD.CADCircleGO class</class-id> <category>instance creation</category>

<body package="xCAD" selector="creationTool">creationTool
	^CADCreationTool
		icon: (GFTool stockIconFor: 'Ellipse')
		cursor: self gfCursorClass crossHair
		class: self
		name: 'Circle'</body>

<body package="xCAD" selector="geoClass">geoClass
	^StCAD.StGeo.GEOCircle</body>
</methods>


<initialize>
<variable-id>StCAD.CADFourierPlot.YLabels</variable-id>
</initialize>

<initialize>
<variable-id>StCAD.CADFrameGO.AxisLength</variable-id>
</initialize>

<initialize>
<class-id>UI.ChartViewSpec</class-id>
</initialize>

<initialize>
<class-id>StCAD.CADFourierPlot</class-id>
</initialize>

<initialize>
<class-id>StCAD.CADDrawingInterface</class-id>
</initialize>


</st-source>
