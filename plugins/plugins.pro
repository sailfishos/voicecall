TEMPLATE = subdirs
SUBDIRS = declarative providers playback-manager mce

# commhistory-qt is optional
packagesExist(commhistory-qt$${QT_MAJOR_VERSION}) {
    SUBDIRS += commhistory filter
}

enable-ngf {
    SUBDIRS += ngf
}
