<?php

declare(strict_types=1);

use Rector\Config\RectorConfig;
use Rector\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector;

return static function (RectorConfig $rectorConfig): void {
    $rectorConfig->rule(DowngradePartialFunctionApplicationRector::class);
};
