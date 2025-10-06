// MediaListModel.cpp
#include "medialistmodel.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonValue>
#include <QDebug>
#include <QDate>

MediaListModel::MediaListModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // popolamento
    m_media.append(new Film("Suspiria", 1977, "Horror", "Dario Argento", 232,
                            "Un americana appena arrivata in una prestigiosa accademia di balletto tedesca scopre che la scuola è in realtà una copertura per qualcosa di sinistro, nel bel mezzo di una serie di efferati omicidi.",
                            ":/film/img/suspiria"));
    m_media.append(new Film("Inception", 2010, "Sci-Fi", "Cristopher Nolan", 228,
                            "Un ladro che ruba segreti aziendali grazie a una tecnologia di condivisione dei sogni riceve l’incarico opposto di piantare un’idea nella mente di un CEO, ma il suo passato tragico potrebbe condannare il progetto e il suo team al disastro.",
                            ":/film/img/inception"));
    m_media.append(new Film("Schindler's List", 1993, "Drama", "Steven Spielberg", 315,
                            "Nella Polonia occupata dai tedeschi durante la Seconda Guerra Mondiale, l’industriale Oskar Schindler diventa progressivamente preoccupato per la sua forza lavoro ebrea dopo aver assistito alla loro persecuzione da parte dei nazisti.",
                            ":/film/img/schindler_list"));
    m_media.append(new Film("Kung Fu Panda", 2008, "Comedy", "Mark Osborne, John Stevenson", 132,
                            "Con la sorpresa di tutti, compreso lui stesso, Po, un panda sovrappeso e impacciato, viene scelto come protettore della Valle della Pace. Presto la sua idoneità sarà messa alla prova dall’arrivo dell’arcinemico della valle.",
                            ":/film/img/kung_fu_panda"));
    m_media.append(new Film("Fight Club", 1999, "Thriller", "David Fincher", 219,
                            "Un impiegato insonne e un fabbricante di sapone dal fare spensierato danno vita a un club di combattimenti clandestini che presto si trasforma in molto di più.",
                            ":/film/img/fight_club.png"));

    m_media.append(new Musica("Il mio canto libero", 1972, "Pop", "Lucio Battisti", 500,
                              "Brano musicale scritto nel 1972 da Lucio Battisti e Mogol. È stato pubblicato come ultima traccia dell'omonimo album. ",
                              ":/musica/img/il_mio_canto_libero"));
    m_media.append(new Musica("Violent Crimes", 2018, "Rap", "Kanye West", 336,
                              "«Violent Crimes» racconta il cambiamento di prospettiva di Kanye nei confronti delle donne con la nascita dei suoi figli, in particolare delle sue figlie North e Chicago.",
                              ":/musica/img/violent_crimes"));
    m_media.append(new Musica("Linger (Sirius MX)", 2024, "Pop", "Royal Otis", 306,
                              "Durante la settimana di rilevamento conclusasi il 10 agosto 2024, la canzone ha debuttato al numero 94 della Hot 100. Segna la loro prima apparizione in classifica Hot 100.",
                              ":/musica/img/linger"));
    m_media.append(new Musica("Yebba's Heartbreak", 2021, "R&B", "Drake", 214,
                              "In “Yebba’s Heartbreak,” Drake recluta la vincitrice del Grammy YEBBA, cantante e autrice, per un interludio romantico.",
                              ":/musica/img/yebba.png"));

    m_media.append(new Podcast(
        "La Zanzara",
        2025,
        QDate(2025, 4, 14),
        QStringList{"Giuseppe Cruciani", "David Parenzo"},
        3600,
        42,
        "descrizione",
        ":/podcast/img/la_zanzara"
        ));
    m_media.append(new Podcast(
        "The Joe Rogan Experience",
        2019,
        QDate(2019, 4, 14),
        QStringList{"Joe Rogan", "ft. Elon Musk"},
        9420,
        1169,
        "Joe Rogan e Elon Musk si confrontano su intelligenza artificiale, colonie spaziali e le sfide del futuro tecnologico.",
        ":/podcast/img/The_Joe_Rogan_Experience"
        ));
    m_media.append(new Podcast(
        "That's America",
        2025,
        QDate(2025, 4, 14),
        QStringList{"Il Sole 24Ore"},
        3600,
        42,
        "Gli americani hanno deciso: Donald Trump è il 47esimo Presidente degli Stati Uniti d’America. Ma qual è l’America che Trump erediterà dall’amministrazione Biden?",
        ":/podcast/img/thats_america"
        ));
    m_media.append(new Scientifico(
        "ImageNet Classification with Deep Convolutional Neural Networks",
        2012,
        "Journal of AI Research",
        "Krizhevsky, A., Sutskever, I. & Hinton, G. E.",
        "Advances in Neural Information Processing Systems (NIPS)",
        ":/articoli/img/deep"
        ));
    m_media.append(new Scientifico(
        "The Hallmarks of Cancer",
        2000,
        "National Institutes of Health",
        "Hanahan, D. & Weinberg, R. A.",
        "Hanahan e Weinberg individuano e descrivono sei caratteristiche essenziali che le cellule tumorali acquisiscono per innescare, sostenere e diffondere il cancro, offrendo un modello unificato della biologia tumorale.",
        ":/articoli/img/The_hallmarks_of_cancer"
        ));
    m_media.append(new Politico(
        "Ukraine’s Unlikely Hero: From Comedian to Commander-in-Chief",
        2023,
        "New York Times",
        "A. Smith",
        "Il caso Zelensky",
        ":/articoli/img/zelensky_nyt"
        ));
    m_media.append(new Politico(
        "The Rise of Illiberal Democracy",
        1997,
        "Washington Post",
        "Fareed Zakaria",
        "Zakaria analizza il fenomeno delle “democrazie illiberali”, in cui governi eletti, pur mantenendo le apparenze democratiche, restringono progressivamente libertà civili e pluralismo, minacciando l’ordine liberale.",
        ":/articoli/img/rise_of_illiberal_democracy"
        ));
    m_media.append(new Politico(
        "China’s Political Turn: A New Era of Authoritarian Modernization",
        2018,
        "Foreign Policy",
        "June Teufel Dreyer",
        "Esplora come l’era Xi Jinping abbia inaugurato una “modernizzazione autoritaria”, combinando riforme economiche, sorveglianza tecnologica e disciplina ideologica per rafforzare il controllo del Partito.",
        ":/articoli/img/china_political_turn"
        ));

}

MediaListModel::~MediaListModel()
{
    qDeleteAll(m_media);
    m_media.clear();
}

int MediaListModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_media.size();
}

QVariant MediaListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() ||
        index.row() < 0 ||
        index.row() >= m_media.size())
    {
        return QVariant();
    }

    Media* item = m_media.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
        return item->getTitle();

    case Qt::DecorationRole:
        if (dynamic_cast<Film*>(item))
            return QIcon(":/logo/img/film_logo");
        else if (dynamic_cast<Musica*>(item))
            return QIcon(":/logo/img/music_logo");
        else if (dynamic_cast<Podcast*>(item))
            return QIcon(":/logo/img/podcast_logo");
        else
            return QIcon(":/logo/img/book_logo");

    case MediaTypeRole:
        if (dynamic_cast<Film*>(item))    return QString("Film");
        if (dynamic_cast<Musica*>(item))  return QString("Musica");
        if (dynamic_cast<Podcast*>(item)) return QString("Podcast");
        if (dynamic_cast<Scientifico*>(item))
            return QString("ArticoloScientifico");
        if (dynamic_cast<Politico*>(item))
            return QString("ArticoloPolitico");
        return QString("Unknown");

    case DescriptionRole:
        return item->getDescription();

    case PhotoRole:
        return item->getPhotoPath();

    default:
        return QVariant();
    }
}

void MediaListModel::addMedia(Media *media)
{
    beginInsertRows(QModelIndex(), m_media.size(), m_media.size());
    m_media.append(media);
    endInsertRows();
}

Media* MediaListModel::mediaAt(int row) const
{
    if (row < 0 || row >= m_media.size()) return nullptr;
    return m_media.at(row);
}

void MediaListModel::removeMediaAt(int row)
{
    if (row < 0 || row >= m_media.size()) return;

    beginRemoveRows(QModelIndex(), row, row);
    delete m_media.takeAt(row);
    endRemoveRows();
}

//////------JSON PERSISTENCE -----------
// ——— Persistenza JSON ————————————————————————————————————————————

bool MediaListModel::saveToJson(const QString &filePath, QString *errorMsg) const
{
    QJsonArray array;
    for (Media* m : m_media) {
        array.append(m->toJson());
    }

    QJsonDocument doc(array);
    QByteArray bytes = doc.toJson(QJsonDocument::Indented);

    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly)) {
        if (errorMsg) *errorMsg = tr("Impossibile aprire in scrittura:\n%1").arg(filePath);
        return false;
    }
    qint64 written = f.write(bytes);
    f.close();
    if (written != bytes.size()) {
        if (errorMsg) *errorMsg = tr("Errore durante la scrittura del file.");
        return false;
    }
    return true;
}

bool MediaListModel::loadFromFile(const QString &filePath, QString *errorMsg)
{
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) {
        if (errorMsg) *errorMsg = tr("Impossibile aprire in lettura:\n%1").arg(filePath);
        return false;
    }
    QByteArray data = f.readAll();
    f.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (errorMsg) *errorMsg = tr("JSON malformato:\n%1 (offset %2)")
                            .arg(parseError.errorString())
                            .arg(parseError.offset);
        return false;
    }
    if (!doc.isArray()) {
        if (errorMsg) *errorMsg = tr("Formato JSON inatteso: non è un array.");
        return false;
    }

    QJsonArray array = doc.array();

    beginResetModel();
    qDeleteAll(m_media);
    m_media.clear();

    for (const QJsonValue &v : array) {
        if (!v.isObject()) continue;
        QJsonObject obj = v.toObject();
        QString type = obj.value("type").toString();
        Media *m = nullptr;

        if (type == "Film") {
            m = new Film(
                obj.value("title").toString(),
                obj.value("annoPubblicazione").toInt(),
                obj.value("genere").toString(),
                obj.value("regista").toString(),
                obj.value("durata").toInt(),
                obj.value("description").toString(),
                obj.value("photoPath").toString()
                );
        }
        else if (type == "Musica") {
            m = new Musica(
                obj.value("title").toString(),
                obj.value("annoPubblicazione").toInt(),
                obj.value("genere").toString(),
                obj.value("cantante").toString(),
                obj.value("durata").toInt(),
                obj.value("description").toString(),
                obj.value("photoPath").toString()
                );
        }
        else if (type == "Podcast") {
            QStringList hosts;
            for (auto v2 : obj.value("autori").toArray())
                hosts << v2.toString();
            m = new Podcast(
                obj.value("title").toString(),
                obj.value("annoPubblicazione").toInt(),
                QDate::fromString(obj.value("giornoPubblicazione").toString(), Qt::ISODate),
                hosts,
                obj.value("durata").toInt(),
                obj.value("puntata").toInt(),
                obj.value("description").toString(),
                obj.value("photoPath").toString()
                );
        }
        else if (type == "ArticoloScientifico") {
            m = new Scientifico(
                obj.value("title").toString(),
                obj.value("annoPubblicazione").toInt(),
                obj.value("nomeRivista").toString(),
                obj.value("autore").toString(),
                obj.value("description").toString(),
                obj.value("photoPath").toString()
                );
        }
        else if (type == "ArticoloPolitico") {
            m = new Politico(
                obj.value("title").toString(),
                obj.value("annoPubblicazione").toInt(),
                obj.value("nomeRivista").toString(),
                obj.value("autore").toString(),
                obj.value("description").toString(),
                obj.value("photoPath").toString()
                );
        }

        if (m) m_media.append(m);
    }

    endResetModel();
    return true;
}
