#include <QtTest>

#include <objectregistry.h>

class RegistryNode : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QObject *next READ next WRITE setNext NOTIFY nextChanged)
    Q_PROPERTY(QObject *other READ other WRITE setOther NOTIFY otherChanged)
    Q_PROPERTY(QVariantList items READ items WRITE setItems NOTIFY itemsChanged)

public:
    QObject *next() const { return _next; }
    void setNext(QObject *next)
    {
        _next = next;
        emit nextChanged();
    }

    QObject *other() const { return _other; }
    void setOther(QObject *other)
    {
        _other = other;
        emit otherChanged();
    }

    QVariantList items() const { return _items; }
    void setItems(const QVariantList &items)
    {
        _items = items;
        emit itemsChanged();
    }

signals:
    void nextChanged();
    void otherChanged();
    void itemsChanged();

private:
    QObject *_next = nullptr;
    QObject *_other = nullptr;
    QVariantList _items;
};

class ObjectRegistryTest : public QObject
{
    Q_OBJECT

private slots:
    void cyclesAndSharedBranches()
    {
        ObjectRegistry registry;
        RegistryNode root;
        RegistryNode shared;
        shared.setObjectName("shared");
        root.setNext(&root);
        root.setOther(&shared);
        root.setItems({QVariant::fromValue(static_cast<QObject *>(&root)),
                       QVariant::fromValue(static_cast<QObject *>(&shared)),
                       QVariant::fromValue(static_cast<QObject *>(&shared))});

        QVERIFY(registry.registerValue("root", &root));
        QCOMPARE(registry.get("root.next").value<QObject *>(), &root);
        QVERIFY(!registry.get("root.next.objectName").isValid());
        QVERIFY(!registry.get("root.items.0.objectName").isValid());
        QCOMPARE(registry.get("root.other.objectName").toString(), "shared");
        QCOMPARE(registry.get("root.items.1.objectName").toString(), "shared");
        QCOMPARE(registry.get("root.items.2.objectName").toString(), "shared");
    }

    void propertyReregistrationUsesExistingAncestors()
    {
        ObjectRegistry registry;
        RegistryNode root;
        RegistryNode child;
        root.setNext(&child);
        QVERIFY(registry.registerValue("root", &root));

        child.setNext(&root);
        QCOMPARE(registry.get("root.next.next").value<QObject *>(), &root);
        QVERIFY(!registry.get("root.next.next.objectName").isValid());

        const auto extra = registry.registerValue("root.extra", &root);
        QVERIFY(extra);
        QVERIFY(extra->children.isEmpty());
    }
};

QTEST_GUILESS_MAIN(ObjectRegistryTest)
#include "objectregistry-test.moc"