#include "ProjectItem.h"

#include <QApplication>

#include <QDateTime>
#include <QDebug>
#include <QIcon>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include "Common.h"

ProjectItemDelegate::ProjectItemDelegate(QWidget* parent) : QStyledItemDelegate(parent) {}

namespace {
// 2140000 -> "2.14M", 12300 -> "12.3K"
QString compactNumber(qint64 n)
{
    if (n >= 1000000) {
        return QString::number(n / 1000000.0, 'f', n >= 10000000 ? 1 : 2) + "M";
    }
    if (n >= 1000) {
        return QString::number(n / 1000.0, 'f', n >= 100000 ? 0 : 1) + "K";
    }
    return QString::number(n);
}

QString relativeDate(const QString& iso)
{
    auto date = QDateTime::fromString(iso, Qt::ISODateWithMs);
    if (!date.isValid()) {
        date = QDateTime::fromString(iso, Qt::ISODate);
    }
    if (!date.isValid()) {
        return {};
    }
    const auto days = date.daysTo(QDateTime::currentDateTimeUtc());
    if (days < 1) {
        return QObject::tr("Updated today");
    }
    if (days < 30) {
        return QObject::tr("Updated %n day(s) ago", "", static_cast<int>(days));
    }
    if (days < 365) {
        return QObject::tr("Updated %n month(s) ago", "", static_cast<int>(days / 30));
    }
    return QObject::tr("Updated %n year(s) ago", "", static_cast<int>(days / 365));
}

// Wraps text into at most maxLines lines, eliding the last one.
QStringList wrapLines(const QString& text, const QFontMetrics& fm, int width, int maxLines)
{
    QStringList lines;
    const auto words = text.split(' ', Qt::SkipEmptyParts);
    QString line;
    for (int i = 0; i < words.size(); i++) {
        const QString candidate = line.isEmpty() ? words[i] : line + ' ' + words[i];
        if (fm.horizontalAdvance(candidate) <= width || line.isEmpty()) {
            line = candidate;
            continue;
        }
        if (lines.size() == maxLines - 1) {
            QStringList rest = words.mid(i);
            line += ' ' + rest.join(' ');
            break;
        }
        lines.append(line);
        line = words[i];
    }
    if (!line.isEmpty()) {
        lines.append(fm.elidedText(line, Qt::ElideRight, width));
    }
    return lines;
}
}  // namespace

// Modrinth-app style card: rounded panel, large rounded icon, title + "by author",
// description, category pills, and stats (downloads, followers, last update) on the right.
void ProjectItemDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);

    const bool isInstalled = index.data(UserDataTypes::INSTALLED).toBool();
    const bool isChecked = opt.checkState == Qt::Checked;
    const bool isSelected = option.state & QStyle::State_Selected;
    const bool isHovered = option.state & QStyle::State_MouseOver;
    const QStyle* style = opt.widget == nullptr ? QApplication::style() : opt.widget->style();
    const QPalette& pal = opt.palette;

    const QColor accent = pal.color(QPalette::Highlight);
    QColor textColor = pal.color(QPalette::Text);
    QColor muted = textColor;
    muted.setAlphaF(0.6f);

    // Card background
    const QRectF card = QRectF(opt.rect).adjusted(3, 3, -3, -3);
    QColor cardColor = pal.color(QPalette::Base);
    if (isHovered || isSelected) {
        cardColor = pal.color(QPalette::AlternateBase).lighter(125);
    }
    painter->setPen(isSelected || isChecked ? QPen(accent, 2) : QPen(pal.color(QPalette::Mid), 1));
    painter->setBrush(cardColor);
    painter->drawRoundedRect(card, 12, 12);

    QRect rect = card.toRect().adjusted(12, 10, -12, -10);
    const bool compact = rect.height() < 70;  // other launchers' pages still use small rows

    if (opt.features & QStyleOptionViewItem::HasCheckIndicator) {
        QStyleOptionViewItem checkboxOpt = makeCheckboxStyleOption(opt, style);
        style->drawPrimitive(QStyle::PE_IndicatorItemViewItemCheck, &checkboxOpt, painter, opt.widget);
        rect.setLeft(checkboxOpt.rect.right() + 8);
    }

    if (!isSelected && !isChecked && isInstalled) {
        painter->setOpacity(0.55);
    }

    // Icon, rounded like Modrinth
    const int iconSize = std::min(rect.height(), compact ? 42 : 72);
    const QRect iconRect(rect.x(), rect.y() + (rect.height() - iconSize) / 2, iconSize, iconSize);
    if (!opt.icon.isNull() && iconSize > 0) {
        painter->save();
        QPainterPath clip;
        clip.addRoundedRect(QRectF(iconRect), iconSize * 0.2, iconSize * 0.2);
        painter->setClipPath(clip);
        painter->fillRect(iconRect, pal.color(QPalette::AlternateBase));
        opt.icon.paint(painter, iconRect);
        painter->restore();
    }
    rect.setLeft(iconRect.right() + 14);

    // Stats column on the right
    const qint64 downloads = index.data(UserDataTypes::DOWNLOADS).toLongLong();
    const qint64 follows = index.data(UserDataTypes::FOLLOWS).toLongLong();
    const QString updated = relativeDate(index.data(UserDataTypes::UPDATED).toString());
    QStringList stats;
    if (index.data(UserDataTypes::DOWNLOADS).isValid() && downloads >= 0) {
        stats << tr("%1 downloads").arg(compactNumber(downloads));
    }
    if (index.data(UserDataTypes::FOLLOWS).isValid() && follows >= 0) {
        stats << tr("%1 followers").arg(compactNumber(follows));
    }
    if (!updated.isEmpty() && !compact) {
        stats << updated;
    }

    QFont statFont = opt.font;
    const QFontMetrics statFm(statFont);
    int statsWidth = 0;
    for (const auto& st : stats) {
        statsWidth = std::max(statsWidth, statFm.horizontalAdvance(st));
    }
    if (statsWidth > 0) {
        statsWidth = std::min(statsWidth, rect.width() / 3);
        const QRect statsRect(rect.right() - statsWidth, rect.y(), statsWidth, rect.height());
        painter->setFont(statFont);
        int y = statsRect.y() + (compact ? 0 : 2);
        for (int i = 0; i < stats.size(); i++) {
            // downloads in full text color, the rest muted (like Modrinth)
            painter->setPen(i == 0 ? textColor : muted);
            painter->drawText(QRect(statsRect.x(), y, statsWidth, statFm.height()), Qt::AlignRight | Qt::AlignVCenter,
                              statFm.elidedText(stats[i], Qt::ElideLeft, statsWidth));
            y += statFm.height() + 3;
        }
        rect.setRight(statsRect.left() - 16);
    }

    // Title + author
    QFont titleFont = opt.font;
    titleFont.setBold(true);
    titleFont.setPointSizeF(opt.font.pointSizeF() + (compact ? 1 : 2.5));
    const QFontMetrics titleFm(titleFont);
    QString title = index.data(UserDataTypes::TITLE).toString();
    const QString author = index.data(UserDataTypes::AUTHOR).toString();

    int y = rect.y();
    painter->setFont(titleFont);
    painter->setPen(textColor);
    const QString elTitle = titleFm.elidedText(title, Qt::ElideRight, rect.width());
    painter->drawText(QRect(rect.x(), y, rect.width(), titleFm.height()), Qt::AlignLeft | Qt::AlignVCenter, elTitle);
    int x = rect.x() + titleFm.horizontalAdvance(elTitle) + 8;

    if (!author.isEmpty() && x < rect.right()) {
        painter->setFont(opt.font);
        painter->setPen(muted);
        const auto by = opt.fontMetrics.elidedText(tr("by %1").arg(author), Qt::ElideRight, rect.right() - x);
        painter->drawText(QRect(x, y, rect.right() - x, titleFm.height()), Qt::AlignLeft | Qt::AlignVCenter, by);
        x += opt.fontMetrics.horizontalAdvance(by) + 8;
    }

    if (isInstalled) {
        // "Installed" badge in accent color
        QFont badgeFont = opt.font;
        badgeFont.setPointSizeF(opt.font.pointSizeF() - 1);
        badgeFont.setBold(true);
        const QFontMetrics badgeFm(badgeFont);
        const QString label = tr("Installed");
        const QRect badge(x, y + (titleFm.height() - badgeFm.height() - 4) / 2, badgeFm.horizontalAdvance(label) + 14,
                          badgeFm.height() + 4);
        if (badge.right() < rect.right()) {
            painter->setOpacity(1.0);
            painter->setPen(Qt::NoPen);
            painter->setBrush(accent);
            painter->drawRoundedRect(badge, badge.height() / 2.0, badge.height() / 2.0);
            painter->setFont(badgeFont);
            painter->setPen(pal.color(QPalette::HighlightedText));
            painter->drawText(badge, Qt::AlignCenter, label);
            if (!isSelected && !isChecked) {
                painter->setOpacity(0.55);
            }
        }
    }
    y += titleFm.height() + 3;

    // Description (2 lines, 1 when compact)
    painter->setFont(opt.font);
    painter->setPen(muted);
    const auto description = index.data(UserDataTypes::DESCRIPTION).toString().simplified();
    const auto lines = wrapLines(description, opt.fontMetrics, rect.width(), compact ? 1 : 2);
    for (const auto& line : lines) {
        painter->drawText(QRect(rect.x(), y, rect.width(), opt.fontMetrics.height()), Qt::AlignLeft | Qt::AlignVCenter, line);
        y += opt.fontMetrics.height();
    }

    // Category pills
    const auto categories = index.data(UserDataTypes::CATEGORIES).toStringList();
    if (!compact && !categories.isEmpty()) {
        QFont pillFont = opt.font;
        pillFont.setPointSizeF(opt.font.pointSizeF() - 1);
        const QFontMetrics pillFm(pillFont);
        painter->setFont(pillFont);
        int px = rect.x();
        const int py = std::min(y + 5, rect.bottom() - pillFm.height() - 3);
        QColor pillColor = pal.color(QPalette::Mid);
        for (const auto& cat : categories) {
            const int w = pillFm.horizontalAdvance(cat) + 16;
            if (px + w > rect.right()) {
                break;
            }
            const QRect pill(px, py, w, pillFm.height() + 4);
            painter->setPen(Qt::NoPen);
            painter->setBrush(pillColor);
            painter->drawRoundedRect(pill, pill.height() / 2.0, pill.height() / 2.0);
            painter->setPen(muted);
            painter->drawText(pill, Qt::AlignCenter, cat);
            px += w + 6;
        }
    }

    painter->restore();
}

bool ProjectItemDelegate::editorEvent(QEvent* event,
                                      QAbstractItemModel* model,
                                      const QStyleOptionViewItem& option,
                                      const QModelIndex& index)
{
    if (!(event->type() == QEvent::MouseButtonRelease || event->type() == QEvent::MouseButtonPress ||
          event->type() == QEvent::MouseButtonDblClick))
        return false;

    auto mouseEvent = (QMouseEvent*)event;

    if (mouseEvent->button() != Qt::LeftButton)
        return false;

    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);

    const QStyle* style = opt.widget == nullptr ? QApplication::style() : opt.widget->style();

    const QStyleOptionViewItem checkboxOpt = makeCheckboxStyleOption(opt, style);

    if (!checkboxOpt.rect.contains(mouseEvent->pos().x(), mouseEvent->pos().y()))
        return false;

    // swallow other events
    // (prevents item being selected or double click action triggering)
    if (event->type() != QEvent::MouseButtonRelease)
        return true;

    emit checkboxClicked(index);
    return true;
}

QStyleOptionViewItem ProjectItemDelegate::makeCheckboxStyleOption(const QStyleOptionViewItem& opt, const QStyle* style) const
{
    QStyleOptionViewItem checkboxOpt = opt;

    checkboxOpt.state &= ~QStyle::State_HasFocus;

    if (checkboxOpt.checkState == Qt::Checked)
        checkboxOpt.state |= QStyle::State_On;
    else
        checkboxOpt.state |= QStyle::State_Off;

    QRect checkboxRect = style->subElementRect(QStyle::SE_ItemViewItemCheckIndicator, &checkboxOpt, opt.widget);
    // 5px is the typical top margin for image
    // we don't want the checkboxes to be all over the place :)
    checkboxOpt.rect = QRect(opt.rect.x() + 5, opt.rect.y() + (opt.rect.height() / 2 - checkboxRect.height() / 2), checkboxRect.width(),
                             checkboxRect.height());

    return checkboxOpt;
}
