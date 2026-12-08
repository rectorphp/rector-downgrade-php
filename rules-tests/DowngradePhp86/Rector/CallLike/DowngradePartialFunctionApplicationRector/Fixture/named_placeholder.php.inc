<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = str_replace(subject: ?, search: ?, replace: 'b');

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$replace = (fn($subject, $search) => str_replace(subject: $subject, search: $search, replace: 'b'));

?>
