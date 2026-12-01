#pragma once

#include <memory>
#include <QSqlDatabase>

#include "Services/ServiceRegistry.h"
#include "Services/AuthService.h"
#include "Services/GradeService.h"
#include "Services/AttendanceService.h"
#include "Services/HomeworkService.h"
#include "Services/ScheduleService.h"
#include "Services/CatalogService.h"

// Composition root: единственное место, где создаются конкретные сервисы
inline ServiceRegistry createSqliteServices(const QSqlDatabase& database)
{
    ServiceRegistry services;

    services.auth       = std::make_shared<AuthService>(database);
    services.grades     = std::make_shared<GradeService>(database);
    services.attendance = std::make_shared<AttendanceService>(database);
    services.homework   = std::make_shared<HomeworkService>(database);
    services.schedule   = std::make_shared<ScheduleService>(database);
    services.catalog    = std::make_shared<CatalogService>(database);

    return services;
}
