# Conceptual CAD/MbD/FEM Design Notes

These sketches are design notes, not a representation of the current C++
inheritance declarations. Parenthesized fields describe proposed relationships.

```text
CADMbDFEM
CMFNode(sup subs extCADItem)
    CADItem()
        CADAssembly
        CADPart
    MbDItem(extMbDItem cadItem)
        MbDAssembly
        MbDPart
        MbDMarker
        MbDIJ(mkrI mkrJ)
            MbDJoint
            MbDForceTorque
    FEMItem(extFEMItem cadItem mbdItem)
        FEMAssembly
        FEMPart
        FEMMeshElement
        FEMMeshNode
        FEMCLoad
        FEMDLoad
        FEMConstraint
```


```text
App::Part(Group InList OutList Placement)
    CADItem()			not needed. Same as App::Part
        CADAssembly		not needed. Same as App::Part
        CADPart			not needed. Same as App::Part
    MbDItem(extMbDItem cadItem)		cadItem has App::Part
        MbDAssembly
        MbDPart
        MbDMarker
        MbDIJ(mkrI mkrJ)
            MbDJoint
            MbDForceTorque
    FEMItem(extFEMItem cadItem mbdItem) cadItem has App::Part
        FEMAssembly
        FEMPart
        FEMMeshElement
        FEMMeshNode
        FEMCLoad
        FEMDLoad
        FEMConstraint
```

For the source inheritance tree, see [ClassHierarchies.md](ClassHierarchies.md).
