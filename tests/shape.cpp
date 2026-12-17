#include "Canvas.h"
#include "Document.h"
#include "tools/ShapeTool.h"
#include "tools/PaintTools.h"

#include <QApplication>
#include <QPainter>

static bool checkEdge(const QImage &image, QPoint start, QPoint step, int width)
{
    int black = 0;
    for (int i = 0; i < 10; ++i) {
        const QRgb pixel = image.pixel(start + step * i);
        if (pixel == qRgb(0, 0, 0))
            ++black;
        else if (pixel != qRgb(255, 255, 255)) {
            qCritical() << "Partial pixel at" << start + step * i << QColor(pixel);
            return false;
        }
    }
    return black == width;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    Document doc;
    Canvas canvas(&doc);
    ShapeTool tool(&canvas);
    PencilTool pencil(&canvas);
    doc.newImage({100, 100});
    pencil.press({12.25, 16.25}, Qt::LeftButton, Qt::ShiftModifier);
    pencil.move({40.25, 17.25}, Qt::ShiftModifier);
    pencil.move({41.25, 20.25}, Qt::ShiftModifier);
    pencil.move({80.25, 20.25}, Qt::ShiftModifier);
    pencil.release({80.25, 20.25}, Qt::LeftButton, Qt::ShiftModifier);
    if (!checkEdge(doc.image(), {30, 12}, {0, 1}, 3)
        || doc.image().pixel(65, 16) != qRgb(0, 0, 0))
        return 2;

    for (auto type : {ShapeType::Rectangle, ShapeType::RightTriangle, ShapeType::RightArrow,
                      ShapeType::Line}) {
        for (int width : {3, 1, 2, 4}) {
            doc.newImage({100, 100});
            canvas.setShape(type);
            canvas.setStrokeSize(width);
            const QPointF a(12.25, 16.25);
            const QPointF b(84.75, type == ShapeType::Line ? a.y() : 77.75);
            tool.press(a, Qt::LeftButton, Qt::NoModifier);
            tool.move(b, Qt::NoModifier);
            QImage preview = doc.image().copy();
            QPainter painter(&preview);
            tool.paintOverlay(painter);
            painter.end();
            tool.release(b, Qt::LeftButton, Qt::NoModifier);
            tool.commit();
            if (type == ShapeType::Rectangle) {
                for (int y = 0; y < doc.height(); ++y) {
                    for (int x = 0; x < doc.width(); ++x) {
                        const QRgb pixel = doc.image().pixel(x, y);
                        if (pixel != qRgb(0, 0, 0) && pixel != qRgb(255, 255, 255)) {
                            qCritical() << "Gray rectangle pixel" << x << y << width;
                            return 3;
                        }
                    }
                }
            }
            const int bottom = type == ShapeType::RightArrow ? 59 : int(b.y());
            if (!checkEdge(doc.image(), {32, bottom - 4}, {0, 1}, width)
                || (type != ShapeType::Line && !checkEdge(doc.image(), {8, 46}, {1, 0}, width))
                || preview != doc.image()) {
                qCritical() << "Shape" << int(type) << "width" << width;
                return 1;
            }
        }
    }

    doc.newImage({100, 100});
    canvas.setShape(ShapeType::Polygon);
    canvas.setStrokeSize(3);
    for (QPointF point : {QPointF(12.25, 16.25), QPointF(80.25, 72.25), QPointF(12.25, 72.25)}) {
        tool.press(point, Qt::LeftButton, Qt::NoModifier);
        tool.release(point, Qt::LeftButton, Qt::NoModifier);
    }
    tool.move({95, 10}, Qt::NoModifier);
    tool.commit();
    if (!checkEdge(doc.image(), {8, 40}, {1, 0}, 3)
        || doc.image().pixel(95, 10) != qRgb(255, 255, 255))
        return 4;
}
